/*
 * Copyright (c) Meta Platforms, Inc. and affiliates.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#pragma once

#include <atomic>
#include <chrono>
#include <memory>

#include <glog/logging.h>

#include <folly/ConstexprMath.h>
#include <folly/Optional.h>
#include <folly/Traits.h>
#include <folly/concurrency/CacheLocality.h>
#include <folly/lang/Align.h>
#include <folly/synchronization/Hazptr.h>
#include <folly/synchronization/SaturatingSemaphore.h>
#include <folly/synchronization/WaitOptions.h>
#include <folly/synchronization/detail/Spin.h>

namespace folly {

/// UnboundedQueue supports a variety of options for unbounded
/// dynamically expanding an shrinking queues, including variations of:
/// - Single vs. multiple producers
/// - Single vs. multiple consumers
/// - Blocking vs. spin-waiting
/// - Non-waiting, timed, and waiting consumer operations.
/// Producer operations never wait or fail (unless out-of-memory).
///
/// Template parameters:
/// - T: element type
/// - SingleProducer: true if there can be only one producer at a
///   time.
/// - SingleConsumer: true if there can be only one consumer at a
///   time.
/// - MayBlock: true if consumers may block, false if they only
///   spin. A performance tuning parameter.
/// - LgSegmentSize (default 8): Log base 2 of number of elements per
///   segment. A performance tuning parameter. See below.
/// - LgAlign (default 7): Log base 2 of alignment directive; can be
///   used to balance scalability (avoidance of false sharing) with
///   memory efficiency.
///
/// When to use UnboundedQueue:
/// - If a small bound may lead to deadlock or performance degradation
///   under bursty patterns.
/// - If there is no risk of the queue growing too much.
///
/// When not to use UnboundedQueue:
/// - If there is risk of the queue growing too much and a large bound
///   is acceptable, then use DynamicBoundedQueue.
/// - If the queue must not allocate on enqueue or it must have a
///   small bound, then use fixed-size MPMCQueue or (if non-blocking
///   SPSC) ProducerConsumerQueue.
///
/// Template Aliases:
///   USPSCQueue<T, MayBlock, LgSegmentSize, LgAlign>
///   UMPSCQueue<T, MayBlock, LgSegmentSize, LgAlign>
///   USPMCQueue<T, MayBlock, LgSegmentSize, LgAlign>
///   UMPMCQueue<T, MayBlock, LgSegmentSize, LgAlign>
///
/// Functions:
///   Producer operations never wait or fail (unless OOM)
///     void enqueue(const T&);
///     void enqueue(T&&);
///         Adds an element to the end of the queue.
///
///   Consumer operations:
///     void dequeue(T&);
///     T dequeue();
///         Extracts an element from the front of the queue. Waits
///         until an element is available if needed.
///     bool try_dequeue(T&);
///     folly::Optional<T> try_dequeue();
///         Tries to extract an element from the front of the queue
///         if available.
///     bool try_dequeue_until(T&, time_point& deadline);
///     folly::Optional<T> try_dequeue_until(time_point& deadline);
///         Tries to extract an element from the front of the queue
///         if available until the specified deadline.
///     bool try_dequeue_for(T&, duration&);
///     folly::Optional<T> try_dequeue_for(duration&);
///         Tries to extract an element from the front of the queue if
///         available until the expiration of the specified duration.
///     const T* try_peek();
///         Returns pointer to the element at the front of the queue
///         if available, or nullptr if the queue is empty. Only for
///         SPSC and MPSC.
///
///   Secondary functions:
///     size_t size();
///         Returns an estimate of the size of the queue.
///     bool empty();
///         Returns true only if the queue was empty during the call.
///     Note: size() and empty() are guaranteed to be accurate only if
///     the queue is not changed concurrently.
///
/// Usage examples:
/// @code
///   /* UMPSC, doesn't block, 1024 int elements per segment */
///   UMPSCQueue<int, false, 10> q;
///   q.enqueue(1);
///   q.enqueue(2);
///   q.enqueue(3);
///   ASSERT_FALSE(q.empty());
///   ASSERT_EQ(q.size(), 3);
///   int v;
///   q.dequeue(v);
///   ASSERT_EQ(v, 1);
///   ASSERT_TRUE(try_dequeue(v));
///   ASSERT_EQ(v, 2);
///   ASSERT_TRUE(try_dequeue_until(v, now() + seconds(1)));
///   ASSERT_EQ(v, 3);
///   ASSERT_TRUE(q.empty());
///   ASSERT_EQ(q.size(), 0);
///   ASSERT_FALSE(try_dequeue(v));
///   ASSERT_FALSE(try_dequeue_for(v, microseconds(100)));
/// @endcode
///
/// Design:
/// - The queue is composed of one or more segments. Each segment has
///   a fixed size of 2^LgSegmentSize entries. Each segment is used
///   exactly once.
/// - Each entry is composed of a futex and a single element.
/// - Each segment's array of entries is strided to avoid false sharing.
///   I.e., to reduce any cacheline contention that might be induced by
///   concurrent mutations to the queue that might happen to affect
///   otherwise-adjacent locations that might happen to share cacheline.
/// - The queue contains two 64-bit ticket variables. The producer
///   ticket counts the number of producer tickets issued so far, and
///   the same for the consumer ticket. Each ticket number corresponds
///   to a specific entry in a specific segment.
/// - The queue maintains two pointers, head and tail. Head points to
///   the segment that corresponds to the current consumer
///   ticket. Similarly, tail pointer points to the segment that
///   corresponds to the producer ticket.
/// - Segments are organized as a singly linked list.
/// - The producer with the first ticket in the current producer
///   segment has primary responsibility for allocating and linking
///   the next segment. Other producers and connsumers may help do so
///   when needed if that thread is delayed.
/// - The producer with the last ticket in the current producer
///   segment is primarily responsible for advancing the tail pointer
///   to the next segment. Other producers and consumers may help do
///   so when needed if that thread is delayed.
/// - Similarly, the consumer with the last ticket in the current
///   consumer segment is primarily responsible for advancing the head
///   pointer to the next segment. Other consumers may help do so when
///   needed if that thread is delayed.
/// - The tail pointer must not lag behind the head pointer.
///   Otherwise, the algorithm cannot be certain about the removal of
///   segment and would have to incur higher costs to ensure safe
///   reclamation.  Consumers must ensure that head never overtakes
///   tail.
///
/// Memory Usage:
/// - An empty queue contains one segment. A nonempty queue contains
///   one or two more segment than fits its contents.
/// - Removed segments are not reclaimed until there are no threads,
///   producers or consumers, with references to them or their
///   predecessors. That is, a lagging thread may delay the reclamation
///   of a chain of removed segments.
/// - The template parameter LgAlign can be used to reduce memory usage
///   at the cost of increased chance of false sharing.
///
/// Performance considerations:
/// - All operations take constant time, excluding the costs of
///   allocation, reclamation, interference from other threads, and
///   waiting for actions by other threads.
/// - In general, using the single producer and or single consumer
///   variants yield better performance than the MP and MC
///   alternatives.
/// - SPSC without blocking is the fastest configuration. It doesn't
///   include any read-modify-write atomic operations, full fences, or
///   system calls in the critical path.
/// - MP adds a fetch_add to the critical path of each producer operation.
/// - MC adds a fetch_add or compare_exchange to the critical path of
///   each consumer operation.
/// - The possibility of consumers blocking, even if they never do,
///   adds a compare_exchange to the critical path of each producer
///   operation.
/// - MPMC, SPMC, MPSC require the use of a deferred reclamation
///   mechanism to guarantee that segments removed from the linked
///   list, i.e., unreachable from the head pointer, are reclaimed
///   only after they are no longer needed by any lagging producers or
///   consumers.
/// - The overheads of segment allocation and reclamation are intended
///   to be mostly out of the critical path of the queue's throughput.
/// - If the template parameter LgSegmentSize is changed, it should be
///   set adequately high to keep the amortized cost of allocation and
///   reclamation low.
/// - It is recommended to measure performance with different variants
///   when applicable, e.g., UMPMC vs UMPSC. Depending on the use
///   case, sometimes the variant with the higher sequential overhead
///   may yield better results due to, for example, more favorable
///   producer-consumer balance or favorable timing for avoiding
///   costly blocking.
///
/// Guarantees:
/// - The queues are linearizable:
///   - For two enqueue operations q(A) and q(B), if q(A) < q(B) in
///     the happens-before relation, then A precedes B in the queue.
///   - For two dequeue operations d(A) and d(B), if d(A) < d(B) in
///     the happens-before relation, then A preceded B in the queue.

template <
    typename T,
    bool SingleProducer,
    bool SingleConsumer,
    bool MayBlock,
    size_t LgSegmentSize = 8,
    size_t LgAlign = constexpr_log2(hardware_destructive_interference_size),
    template <typename> class Atom = std::atomic>
class UnboundedQueue {
  using Ticket = uint64_t;
  class Entry;
  class Segment;

  static constexpr bool SPSC = SingleProducer && SingleConsumer;
  static constexpr size_t Stride = SPSC || (LgSegmentSize <= 1) ? 1 : 27;
  static constexpr size_t SegmentSize = 1u << LgSegmentSize;
  static constexpr size_t Align = 1u << LgAlign;

  static_assert(
      std::is_nothrow_destructible<T>::value, "T must be nothrow_destructible");
  static_assert((Stride & 1) == 1, "Stride must be odd");
  static_assert(LgSegmentSize < 32, "LgSegmentSize must be < 32");
  static_assert(LgAlign < 16, "LgAlign must be < 16");

  using Sem = folly::SaturatingSemaphore<MayBlock, Atom>;

  struct Consumer {
    Atom<Segment*> head;
    Atom<Ticket> ticket;
    hazptr_obj_cohort<Atom> cohort;
    explicit Consumer(Segment* s) : head(s), ticket(0) { __builtin_trap() /* STUB: not implemented */; }
  };
  struct Producer {
    Atom<Segment*> tail;
    Atom<Ticket> ticket;
    explicit Producer(Segment* s) : tail(s), ticket(0) { __builtin_trap() /* STUB: not implemented */; }
  };

  alignas(Align) Consumer c_;
  alignas(Align) Producer p_;

 public:
  using value_type = T;
  using size_type = size_t;

  /** constructor */
  UnboundedQueue()
      : c_(new Segment(0)), p_(c_.head.load(std::memory_order_relaxed)) { __builtin_trap() /* STUB: not implemented */; }

  /** destructor */
  ~UnboundedQueue() { __builtin_trap() /* STUB: not implemented */; }

  /** enqueue */
  FOLLY_ALWAYS_INLINE void enqueue(const T& arg) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE void enqueue(T&& arg) { __builtin_trap() /* STUB: not implemented */; }

  /** dequeue */
  FOLLY_ALWAYS_INLINE void dequeue(T& item) noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE T dequeue() noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** try_dequeue */
  FOLLY_ALWAYS_INLINE bool try_dequeue(T& item) noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE folly::Optional<T> try_dequeue() noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** try_dequeue_until */
  template <typename Clock, typename Duration>
  FOLLY_ALWAYS_INLINE bool try_dequeue_until(
      T& item,
      const std::chrono::time_point<Clock, Duration>& deadline) noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename Clock, typename Duration>
  FOLLY_ALWAYS_INLINE folly::Optional<T> try_dequeue_until(
      const std::chrono::time_point<Clock, Duration>& deadline) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** try_dequeue_for */
  template <typename Rep, typename Period>
  FOLLY_ALWAYS_INLINE bool try_dequeue_for(
      T& item, const std::chrono::duration<Rep, Period>& duration) noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename Rep, typename Period>
  FOLLY_ALWAYS_INLINE folly::Optional<T> try_dequeue_for(
      const std::chrono::duration<Rep, Period>& duration) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** try_peek */
  FOLLY_ALWAYS_INLINE const T* try_peek() noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** size */
  size_t size() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** empty */
  bool empty() const noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  /** enqueueImpl */
  template <typename Arg>
  FOLLY_ALWAYS_INLINE void enqueueImpl(Arg&& arg) { __builtin_trap() /* STUB: not implemented */; }

  /** enqueueCommon */
  template <typename Arg>
  FOLLY_ALWAYS_INLINE void enqueueCommon(Segment* s, Arg&& arg) { __builtin_trap() /* STUB: not implemented */; }

  /** dequeueImpl */
  FOLLY_ALWAYS_INLINE T dequeueImpl() noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** dequeueCommon */
  FOLLY_ALWAYS_INLINE T dequeueCommon(Segment* s) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** tryDequeueUntil */
  template <typename Clock, typename Duration>
  FOLLY_ALWAYS_INLINE folly::Optional<T> tryDequeueUntil(
      const std::chrono::time_point<Clock, Duration>& deadline) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** tryDequeueUntilSC */
  template <typename Clock, typename Duration>
  FOLLY_ALWAYS_INLINE folly::Optional<T> tryDequeueUntilSC(
      Segment* s,
      const std::chrono::time_point<Clock, Duration>& deadline) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** tryDequeueUntilMC */
  template <typename Clock, typename Duration>
  FOLLY_ALWAYS_INLINE folly::Optional<T> tryDequeueUntilMC(
      Segment* s,
      const std::chrono::time_point<Clock, Duration>& deadline) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** tryDequeueWaitElem */
  template <typename Clock, typename Duration>
  FOLLY_ALWAYS_INLINE bool tryDequeueWaitElem(
      Entry& e,
      Ticket t,
      const std::chrono::time_point<Clock, Duration>& deadline) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** tryPeekUntil */
  template <typename Clock, typename Duration>
  FOLLY_ALWAYS_INLINE const T* tryPeekUntil(
      const std::chrono::time_point<Clock, Duration>& deadline) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** findSegment */
  FOLLY_ALWAYS_INLINE
  Segment* findSegment(Segment* s, const Ticket t) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** getAllocNextSegment */
  Segment* getAllocNextSegment(Segment* s, Ticket t) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** allocNextSegment */
  Segment* allocNextSegment(Segment* s) { __builtin_trap() /* STUB: not implemented */; }

  /** advanceTail */
  void advanceTail(Segment* s) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** advanceTailToTicket */
  void advanceTailToTicket(Ticket t) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** advanceHead */
  void advanceHead(Segment* s) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** advanceHeadToTicket */
  void advanceHeadToTicket(Ticket t) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** reclaimSegment */
  void reclaimSegment(Segment* s) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** cleanUpRemainingItems */
  void cleanUpRemainingItems() { __builtin_trap() /* STUB: not implemented */; }

  /** reclaimRemainingSegments */
  void reclaimRemainingSegments() { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE size_t index(Ticket t) const noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE bool responsibleForAlloc(Ticket t) const noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE bool responsibleForAdvance(Ticket t) const noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE Segment* head() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE Segment* tail() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE Ticket producerTicket() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE Ticket consumerTicket() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  void setHead(Segment* s) noexcept { __builtin_trap() /* STUB: not implemented */; }

  void setTail(Segment* s) noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool casHead(Segment*& s, Segment* next) noexcept { __builtin_trap() /* STUB: not implemented */; }

  void casTail(Segment*& s, Segment* next) noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE void setProducerTicket(Ticket t) noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE void setConsumerTicket(Ticket t) noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE Ticket fetchIncrementConsumerTicket() noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE Ticket fetchIncrementProducerTicket() noexcept { __builtin_trap() /* STUB: not implemented */; }

  /**
   *  Entry
   */
  class Entry {
    Sem flag_;
    aligned_storage_for_t<T> item_;

   public:
    template <typename Arg>
    FOLLY_ALWAYS_INLINE void putItem(Arg&& arg) { __builtin_trap() /* STUB: not implemented */; }

    FOLLY_ALWAYS_INLINE T takeItem() noexcept { __builtin_trap() /* STUB: not implemented */; }

    FOLLY_ALWAYS_INLINE const T* peekItem() noexcept { __builtin_trap() /* STUB: not implemented */; }

    template <typename Clock, typename Duration>
    FOLLY_EXPORT FOLLY_ALWAYS_INLINE bool tryWaitUntil(
        const std::chrono::time_point<Clock, Duration>& deadline) noexcept { __builtin_trap() /* STUB: not implemented */; }

    FOLLY_ALWAYS_INLINE void destroyItem() noexcept { __builtin_trap() /* STUB: not implemented */; }

   private:
    FOLLY_ALWAYS_INLINE T getItem() noexcept { __builtin_trap() /* STUB: not implemented */; }

    FOLLY_ALWAYS_INLINE T* itemPtr() noexcept { __builtin_trap() /* STUB: not implemented */; }
  }; // Entry

  /**
   *  Segment
   */
  class Segment : public hazptr_obj_base_linked<Segment, Atom> {
    Atom<Segment*> next_{nullptr};
    const Ticket min_;
    alignas(Align) Entry b_[SegmentSize];

   public:
    explicit Segment(const Ticket t) noexcept : min_(t) { __builtin_trap() /* STUB: not implemented */; }

    Segment* nextSegment() const noexcept { __builtin_trap() /* STUB: not implemented */; }

    void setNextSegment(Segment* next) { __builtin_trap() /* STUB: not implemented */; }

    bool casNextSegment(Segment* next) noexcept { __builtin_trap() /* STUB: not implemented */; }

    FOLLY_ALWAYS_INLINE Ticket minTicket() const noexcept { __builtin_trap() /* STUB: not implemented */; }

    FOLLY_ALWAYS_INLINE Entry& entry(size_t index) noexcept { __builtin_trap() /* STUB: not implemented */; }

    template <typename S>
    void push_links(bool m, S& s) { __builtin_trap() /* STUB: not implemented */; }
  }; // Segment

}; // UnboundedQueue

/* Aliases */

template <
    typename T,
    bool MayBlock,
    size_t LgSegmentSize = 8,
    size_t LgAlign = constexpr_log2(hardware_destructive_interference_size),
    template <typename> class Atom = std::atomic>
using USPSCQueue =
    UnboundedQueue<T, true, true, MayBlock, LgSegmentSize, LgAlign, Atom>;

template <
    typename T,
    bool MayBlock,
    size_t LgSegmentSize = 8,
    size_t LgAlign = constexpr_log2(hardware_destructive_interference_size),
    template <typename> class Atom = std::atomic>
using UMPSCQueue =
    UnboundedQueue<T, false, true, MayBlock, LgSegmentSize, LgAlign, Atom>;

template <
    typename T,
    bool MayBlock,
    size_t LgSegmentSize = 8,
    size_t LgAlign = constexpr_log2(hardware_destructive_interference_size),
    template <typename> class Atom = std::atomic>
using USPMCQueue =
    UnboundedQueue<T, true, false, MayBlock, LgSegmentSize, LgAlign, Atom>;

template <
    typename T,
    bool MayBlock,
    size_t LgSegmentSize = 8,
    size_t LgAlign = constexpr_log2(hardware_destructive_interference_size),
    template <typename> class Atom = std::atomic>
using UMPMCQueue =
    UnboundedQueue<T, false, false, MayBlock, LgSegmentSize, LgAlign, Atom>;

} // namespace folly
