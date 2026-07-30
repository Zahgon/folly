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

#include <folly/Function.h>
#include <folly/IndexedMemPool.h>
#include <folly/Portability.h>
#include <folly/concurrency/CacheLocality.h>
#include <folly/synchronization/SaturatingSemaphore.h>
#include <folly/system/ThreadName.h>

#include <atomic>
#include <cassert>
#include <mutex>
#include <thread>

namespace folly {

/// Flat combining (FC) was introduced in the SPAA 2010 paper Flat
/// Combining and the Synchronization-Parallelism Tradeoff, by Danny
/// Hendler, Itai Incze, Nir Shavit, and Moran Tzafrir.
/// http://mcg.cs.tau.ac.il/projects/projects/flat-combining
///
/// FC is an alternative to coarse-grained locking for making
/// sequential data structures thread-safe while minimizing the
/// synchronization overheads and cache coherence traffic associated
/// with locking.
///
/// Under FC, when a thread finds the lock contended, it can
/// request (using a request record) that the lock holder execute its
/// operation on the shared data structure. There can be a designated
/// combiner thread or any thread can act as the combiner when it
/// holds the lock.
///
/// Potential advantages of FC include:
/// - Reduced cache coherence traffic
/// - Reduced synchronization overheads, as the overheads of releasing
///   and acquiring the lock are eliminated from the critical path of
///   operating on the data structure.
/// - Opportunities for smart combining, where executing multiple
///   operations together may take less time than executing the
///   operations separately, e.g., K delete_min operations on a
///   priority queue may be combined to take O(K + log N) time instead
///   of O(K * log N).
///
/// This implementation of flat combining supports:

/// - A simple interface that requires minimal extra code by the
///   user. To use this interface efficiently the user-provided
///   functions must be copyable to folly::Function without dynamic
///   allocation. If this is impossible or inconvenient, the user is
///   encouraged to use the custom interface described below.
/// - A custom interface that supports custom combining and custom
///   request structure, either for the sake of smart combining or for
///   efficiently supporting operations that are not be copyable to
///   folly::Function without dynamic allocation.
/// - Both synchronous and asynchronous operations.
/// - Request records with and without thread-caching.
/// - Combining with and without a dedicated combiner thread.
///
/// This implementation differs from the algorithm in the SPAA 2010 paper:
/// - It does not require thread caching of request records
/// - It supports a dedicated combiner
/// - It supports asynchronous operations
///
/// The generic FC class template supports generic data structures and
/// utilities with arbitrary operations. The template supports static
/// polymorphism for the combining function to enable custom smart
/// combining.
///
/// A simple example of using the FC template:
///   class ConcurrentFoo : public FlatCombining<ConcurrentFoo> {
///     Foo foo_; // sequential data structure
///    public:
///     T bar(V& v) { // thread-safe execution of foo_.bar(v)
///       T result;
///       // Note: fn must be copyable to folly::Function without dynamic
///       // allocation. Otherwise, it is recommended to use the custom
///       // interface and manage the function arguments and results
///       // explicitly in a custom request structure.
///       auto fn = [&] { result = foo_.bar(v); };
///       this->requestFC(fn);
///       return result;
///     }
///   };
///
/// See test/FlatCombiningExamples.h for more examples. See the
/// comments for requestFC() below for a list of simple and custom
/// variants of that function.

template <
    typename T, // concurrent data structure using FC interface
    typename Mutex = std::mutex,
    template <typename> class Atom = std::atomic,
    typename Req = /* default dummy type */ bool>
class FlatCombining {
  using SavedFn = folly::Function<void()>;

 public:
  /// Combining request record.
  class Rec {
    alignas(hardware_destructive_interference_size)
        folly::SaturatingSemaphore<false, Atom> valid_;
    folly::SaturatingSemaphore<false, Atom> done_;
    folly::SaturatingSemaphore<false, Atom> disconnected_;
    size_t index_;
    size_t next_;
    uint64_t last_;
    Req req_;
    SavedFn fn_;

   public:
    Rec() { __builtin_trap() /* STUB: not implemented */; }

    void setValid() { __builtin_trap() /* STUB: not implemented */; }

    void clearValid() { __builtin_trap() /* STUB: not implemented */; }

    bool isValid() const { __builtin_trap() /* STUB: not implemented */; }

    void setDone() { __builtin_trap() /* STUB: not implemented */; }

    void clearDone() { __builtin_trap() /* STUB: not implemented */; }

    bool isDone() const { __builtin_trap() /* STUB: not implemented */; }

    void awaitDone() { __builtin_trap() /* STUB: not implemented */; }

    void setDisconnected() { __builtin_trap() /* STUB: not implemented */; }

    void clearDisconnected() { __builtin_trap() /* STUB: not implemented */; }

    bool isDisconnected() const { __builtin_trap() /* STUB: not implemented */; }

    void setIndex(const size_t index) { __builtin_trap() /* STUB: not implemented */; }

    size_t getIndex() const { __builtin_trap() /* STUB: not implemented */; }

    void setNext(const size_t next) { __builtin_trap() /* STUB: not implemented */; }

    size_t getNext() const { __builtin_trap() /* STUB: not implemented */; }

    void setLast(const uint64_t pass) { __builtin_trap() /* STUB: not implemented */; }

    uint64_t getLast() const { __builtin_trap() /* STUB: not implemented */; }

    Req& getReq() { __builtin_trap() /* STUB: not implemented */; }

    template <typename Func>
    void setFn(Func&& fn) { __builtin_trap() /* STUB: not implemented */; }

    void clearFn() { __builtin_trap() /* STUB: not implemented */; }

    SavedFn& getFn() { __builtin_trap() /* STUB: not implemented */; }

    void complete() { __builtin_trap() /* STUB: not implemented */; }
  };

  using Pool = folly::
      IndexedMemPool<Rec, 32, 4, Atom, IndexedMemPoolTraitsLazyRecycle<Rec>>;

 public:
  /// The constructor takes three optional arguments:
  /// - Optional dedicated combiner thread (default true)
  /// - Number of records (if 0, then kDefaultNumRecs)
  /// - A hint for the max. number of combined operations per
  ///   combining session that is checked at the beginning of each pass
  ///   on the request records (if 0, then kDefaultMaxops)
  explicit FlatCombining(
      const bool dedicated = true,
      const uint32_t numRecs = 0, // number of combining records
      const uint32_t maxOps = 0, // hint of max ops per combining session
      std::optional<std::string> dedicatedCombinerThreadName = std::nullopt)
      : numRecs_(numRecs == 0 ? kDefaultNumRecs : numRecs),
        maxOps_(maxOps == 0 ? kDefaultMaxOps : maxOps),
        recs_(NULL_INDEX),
        dedicated_(dedicated),
        recsPool_(numRecs_) { __builtin_trap() /* STUB: not implemented */; }

  /// Destructor: If there is a dedicated combiner, the destructor
  /// flags it to shutdown. Otherwise, the destructor waits for all
  /// pending asynchronous requests to be completed.
  ~FlatCombining() { __builtin_trap() /* STUB: not implemented */; }

  FlatCombining(const FlatCombining&) = delete;
  FlatCombining& operator=(const FlatCombining&) = delete;
  FlatCombining(FlatCombining&&) = delete;
  FlatCombining& operator=(FlatCombining&&) = delete;

  // Wait for all pending operations to complete. Useful primarily
  // when there are asynchronous operations without a dedicated
  // combiner.
  void drainAll() { __builtin_trap() /* STUB: not implemented */; }

  // Give the caller exclusive access.
  void acquireExclusive() { __builtin_trap() /* STUB: not implemented */; }

  // Try to give the caller exclusive access. Returns true iff successful.
  bool tryExclusive() { __builtin_trap() /* STUB: not implemented */; }

  // Release exclusive access. The caller must have exclusive access.
  void releaseExclusive() { __builtin_trap() /* STUB: not implemented */; }

  // Give the lock holder ownership of the mutex and exclusive access.
  // No need for explicit release.
  template <typename LockHolder>
  void holdLock(LockHolder& l) { __builtin_trap() /* STUB: not implemented */; }

  // Give the caller's lock holder ownership of the mutex but without
  // exclusive access. The caller can later use the lock holder to try
  // to acquire exclusive access.
  template <typename LockHolder>
  void holdLock(LockHolder& l, std::defer_lock_t) { __builtin_trap() /* STUB: not implemented */; }

  // Execute an operation without combining
  template <typename OpFunc>
  void requestNoFC(OpFunc& opFn) { __builtin_trap() /* STUB: not implemented */; }

  // This function first tries to execute the operation without
  // combining. If unuccessful, it allocates a combining record if
  // needed. If there are no available records, it waits for exclusive
  // access and executes the operation. If a record is available and
  // ready for use, it fills the record and indicates that the request
  // is valid for combining. If the request is synchronous (by default
  // or necessity), it waits for the operation to be completed by a
  // combiner and optionally extracts the result, if any.
  //
  // This function can be called in several forms:
  //   Simple forms that do not require the user to define a Req structure
  //   or to override any request processing member functions:
  //     requestFC(opFn)
  //     requestFC(opFn, rec) // provides its own pre-allocated record
  //     requestFC(opFn, rec, syncop) // asynchronous if syncop == false
  //   Custom forms that require the user to define a Req structure and to
  //   override some request processing member functions:
  //     requestFC(opFn, fillFn)
  //     requestFC(opFn, fillFn, rec)
  //     requestFC(opFn, fillFn, rec, syncop)
  //     requestFC(opFn, fillFn, resFn)
  //     requestFC(opFn, fillFn, resFn, rec)
  template <typename OpFunc>
  void requestFC(OpFunc&& opFn, Rec* rec = nullptr, bool syncop = true) { __builtin_trap() /* STUB: not implemented */; }
  template <typename OpFunc, typename FillFunc>
  void requestFC(
      OpFunc&& opFn,
      const FillFunc& fillFn,
      Rec* rec = nullptr,
      bool syncop = true) { __builtin_trap() /* STUB: not implemented */; }
  template <typename OpFunc, typename FillFunc, typename ResFn>
  void requestFC(
      OpFunc&& opFn,
      const FillFunc& fillFn,
      const ResFn& resFn,
      Rec* rec = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  // Allocate a record.
  Rec* allocRec() { __builtin_trap() /* STUB: not implemented */; }

  // Free a record
  void freeRec(Rec* rec) { __builtin_trap() /* STUB: not implemented */; }

  // Returns the number of uncombined operations so far.
  uint64_t getNumUncombined() const { __builtin_trap() /* STUB: not implemented */; }

  // Returns the number of combined operations so far.
  uint64_t getNumCombined() const { __builtin_trap() /* STUB: not implemented */; }

  // Returns the number of combining passes so far.
  uint64_t getNumPasses() const { __builtin_trap() /* STUB: not implemented */; }

  // Returns the number of combining sessions so far.
  uint64_t getNumSessions() const { __builtin_trap() /* STUB: not implemented */; }

 protected:
  const size_t NULL_INDEX = 0;
  const uint32_t kDefaultMaxOps = 100;
  const uint64_t kDefaultNumRecs = 64;
  const uint64_t kIdleThreshold = 10;

  alignas(hardware_destructive_interference_size) Mutex m_;

  alignas(hardware_destructive_interference_size)
      folly::SaturatingSemaphore<true, Atom> pending_;
  Atom<bool> shutdown_{false};

  alignas(hardware_destructive_interference_size) uint32_t numRecs_;
  uint32_t maxOps_;
  Atom<size_t> recs_;
  bool dedicated_;
  std::thread combiner_;
  Pool recsPool_;

  alignas(hardware_destructive_interference_size) uint64_t uncombined_ = 0;
  uint64_t combined_ = 0;
  uint64_t passes_ = 0;
  uint64_t sessions_ = 0;

  template <typename OpFunc, typename FillFunc, typename ResFn>
  void requestOp(
      OpFunc&& opFn,
      const FillFunc& fillFn,
      const ResFn& resFn,
      Rec* rec,
      bool syncop,
      const bool custom) { __builtin_trap() /* STUB: not implemented */; }

  void pushRec(size_t idx) { __builtin_trap() /* STUB: not implemented */; }

  size_t getRecsHead() { __builtin_trap() /* STUB: not implemented */; }

  size_t nextIndex(size_t idx) { __builtin_trap() /* STUB: not implemented */; }

  void clearPending() { __builtin_trap() /* STUB: not implemented */; }

  void setPending() { __builtin_trap() /* STUB: not implemented */; }

  bool isPending() const { __builtin_trap() /* STUB: not implemented */; }

  void awaitPending() { __builtin_trap() /* STUB: not implemented */; }

  uint64_t combiningSession() { __builtin_trap() /* STUB: not implemented */; }

  void tryCombining() { __builtin_trap() /* STUB: not implemented */; }

  void dedicatedCombining() { __builtin_trap() /* STUB: not implemented */; }

  void awaitDone(Rec& rec) { __builtin_trap() /* STUB: not implemented */; }

  /// Waits for the request to be done and occasionally tries to
  /// acquire the lock and to do combining. Used only in the absence
  /// of a dedicated combiner.
  void awaitDoneTryLock(Rec& rec) { __builtin_trap() /* STUB: not implemented */; }

  void shutdown() { __builtin_trap() /* STUB: not implemented */; }

  /// The following member functions may be overridden for customization

  void combinedOp(Req&) { __builtin_trap() /* STUB: not implemented */; }

  void processReq(Rec& rec) { __builtin_trap() /* STUB: not implemented */; }

  uint64_t combiningPass() { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace folly
