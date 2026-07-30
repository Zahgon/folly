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
#include <mutex>

#include <folly/Optional.h>
#include <folly/concurrency/detail/ConcurrentHashMap-detail.h>
#include <folly/synchronization/Hazptr.h>

namespace folly {

/**
 * Implementations of high-performance Concurrent Hashmaps that
 * support erase and update.
 *
 * Readers are always wait-free.
 * Writers are sharded, but take a lock that only locks part of the map.
 *
 * Multithreaded performance beats anything except the lock-free
 *      atomic maps (AtomicUnorderedMap, AtomicHashMap), BUT only
 *      if you can perfectly size the atomic maps, and you don't
 *      need erase().  If you don't know the size in advance or
 *      your workload needs erase(), this is the better choice.
 *
 * The interface is as close to std::unordered_map as possible, but there
 * are a handful of changes:
 *
 * * Iterators hold hazard pointers to the returned elements.  Elements can only
 *   be accessed while Iterators are still valid!
 *
 * * Therefore operator[] and at() return copies, since they do not
 *   return an iterator.  The returned value is const, to remind you
 *   that changes do not affect the value in the map.
 *
 * * erase() calls the hash function, and may fail if the hash
 *   function throws an exception.
 *
 * * clear() initializes new segments, and is not noexcept.
 *
 * * The interface adds assign_if_equal, since find() doesn't take a lock.
 *
 * * Only const version of find() is supported, and const iterators.
 *   Mutation must use functions provided, like assign().
 *
 * * iteration iterates over all the buckets in the table, unlike
 *   std::unordered_map which iterates over a linked list of elements.
 *   If the table is sparse, this may be more expensive.
 *
 * * Allocator must be stateless.
 *
 * 1: ConcurrentHashMap, based on Java's ConcurrentHashMap.
 *    Very similar to std::unordered_map in performance.
 *
 * 2: ConcurrentHashMapSIMD, based on F14ValueMap.  If the map is
 *    larger than the cache size, it has superior performance due to
 *    vectorized key lookup.
 *
 *
 *
 * USAGE FAQs
 *
 * Q: Is simultaneous iteration and erase() threadsafe?
 *       Example:
 *
 *       ConcurrentHashMap<int, int> map;
 *
 *       Thread 1: auto it = map.begin();
 *                   while (it != map.end()) {
 *                      // Do something with it
 *                      it++;
 *                   }
 *
 *       Thread 2:    map.insert(2, 2);  map.erase(2);
 *
 * A: Yes, this is safe.  However, the iterating thread is not
 * guaranteed to see (or not see) concurrent insertions and erasures.
 * Inserts may cause a rehash, but the old table is still valid as
 * long as any iterator pointing to it exists.
 *
 * Q: How do I update an existing object atomically?
 *
 * A: assign_if_equal is the recommended way - readers will see the
 * old value until the new value is completely constructed and
 * inserted.
 *
 * Q: Why do map.erase() and clear() not actually destroy elements?
 *
 * A: Hazard Pointers are used to improve the performance of
 * concurrent access.  They can be thought of as a simple Garbage
 * Collector.  To reduce the GC overhead, a GC pass is only run after
 * reaching a certain memory bound.  erase() will remove the element
 * from being accessed via the map, but actual destruction may happen
 * later, after iterators that may point to it have been deleted.
 *
 * The only guarantee is that a GC pass will be run on map destruction
 * - no elements will remain after map destruction.
 *
 * Q: Are pointers to values safe to access *without* holding an
 * iterator?
 *
 * A: The SIMD version guarantees that references to elements are
 * stable across rehashes, the non-SIMD version does *not*.  Note that
 * unless you hold an iterator, you need to ensure there are no
 * concurrent deletes/updates to that key if you are accessing it via
 * reference.
 */

template <
    typename KeyType,
    typename ValueType,
    typename HashFn = std::hash<KeyType>,
    typename KeyEqual = std::equal_to<KeyType>,
    typename Allocator = std::allocator<uint8_t>,
    uint8_t ShardBits = 8,
    template <typename> class Atom = std::atomic,
    class Mutex = std::mutex,
    template <
        typename,
        typename,
        uint8_t,
        typename,
        typename,
        typename,
        template <typename> class,
        class> class Impl = detail::concurrenthashmap::bucket::BucketTable>
class ConcurrentHashMap {
  using SegmentT = detail::ConcurrentHashMapSegment<
      KeyType,
      ValueType,
      ShardBits,
      HashFn,
      KeyEqual,
      Allocator,
      Atom,
      Mutex,
      Impl>;
  using SegmentTAllocator = typename std::allocator_traits<
      Allocator>::template rebind_alloc<SegmentT>;
  template <typename K, typename T>
  using EnableHeterogeneousFind = std::enable_if_t<
      detail::EligibleForHeterogeneousFind<KeyType, HashFn, KeyEqual, K>::value,
      T>;

  float load_factor_ = SegmentT::kDefaultLoadFactor;

  static constexpr uint64_t NumShards = (1 << ShardBits);

 public:
  class ConstIterator;

  using key_type = KeyType;
  using mapped_type = ValueType;
  using value_type = std::pair<const KeyType, ValueType>;
  using size_type = std::size_t;
  using hasher = HashFn;
  using key_equal = KeyEqual;
  using const_iterator = ConstIterator;

 private:
  template <typename K, typename T>
  using EnableHeterogeneousInsert = std::enable_if_t<
      ::folly::detail::
          EligibleForHeterogeneousInsert<KeyType, HashFn, KeyEqual, K>::value,
      T>;

  template <typename K>
  using IsIter = std::is_same<ConstIterator, remove_cvref_t<K>>;

  template <typename K, typename T>
  using EnableHeterogeneousErase = std::enable_if_t<
      ::folly::detail::EligibleForHeterogeneousFind<
          KeyType,
          HashFn,
          KeyEqual,
          std::conditional_t<IsIter<K>::value, KeyType, K>>::value &&
          !IsIter<K>::value,
      T>;

 public:
  /*
   * Construct a ConcurrentHashMap with 1 << ShardBits shards, size
   * and max_size given.  Both size and max_size will be rounded up to
   * the next power of two, if they are not already a power of two, so
   * that we can index in to Shards efficiently.
   *
   * Insertion functions will throw bad_alloc if max_size is exceeded.
   */
  explicit ConcurrentHashMap(size_t size = 8, size_t max_size = 0) { __builtin_trap() /* STUB: not implemented */; }

  ConcurrentHashMap(ConcurrentHashMap&& o) noexcept
      : size_(o.size_), max_size_(o.max_size_) { __builtin_trap() /* STUB: not implemented */; }

  ConcurrentHashMap& operator=(ConcurrentHashMap&& o) { __builtin_trap() /* STUB: not implemented */; }

  ~ConcurrentHashMap() { __builtin_trap() /* STUB: not implemented */; }

  bool empty() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  ConstIterator find(const KeyType& k) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename K, EnableHeterogeneousFind<K, int> = 0>
  ConstIterator find(const K& k) const { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Intentionally marked as deleted to guard against common misuse.
   *
   * Checking for key existence via contains() is unsafe in concurrent
   * contexts. The key may be erased between contains() and subsequent
   * operations. Use find() and its iterator to ensure safe access and
   * prevent race conditions.
   */
  bool contains(const KeyType& k) const = delete;

  ConstIterator cend() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  ConstIterator cbegin() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  ConstIterator end() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  ConstIterator begin() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  std::pair<ConstIterator, bool> insert(
      std::pair<key_type, mapped_type>&& foo) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Key, EnableHeterogeneousInsert<Key, int> = 0>
  std::pair<ConstIterator, bool> insert(std::pair<Key, mapped_type>&& foo) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Key, typename Value>
  std::pair<ConstIterator, bool> insert(Key&& k, Value&& v) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Key, typename... Args>
  std::pair<ConstIterator, bool> try_emplace(Key&& k, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Args>
  std::pair<ConstIterator, bool> emplace(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  /*
   * The bool component will always be true if the map has been updated via
   * either insertion or assignment. Note that this is different from the
   * std::map::insert_or_assign interface.
   */
  template <typename Key, typename Value>
  std::pair<ConstIterator, bool> insert_or_assign(Key&& k, Value&& v) { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Insert desired if the key doesn't exist, or assign to desired if the
   * predicate returns true for the current value. The bool component will
   * always be true if the map has been updated via either insertion or
   * assignment. Note that this is different from the std::map::insert_or_assign
   * interface.
   */
  template <typename Key, typename Value, typename Predicate>
  std::pair<ConstIterator, bool> insert_or_assign_if(
      Key&& k, Value&& desired, Predicate&& predicate) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Key, typename Value>
  folly::Optional<ConstIterator> assign(Key&& k, Value&& v) { __builtin_trap() /* STUB: not implemented */; }

  // Assign to desired if and only if the predicate returns true
  // for the current value.
  template <typename Key, typename Value, typename Predicate>
  folly::Optional<ConstIterator> assign_if(
      Key&& k, Value&& desired, Predicate&& predicate) { __builtin_trap() /* STUB: not implemented */; }

  // Assign to desired if and only if current value is equal to expected
  template <typename Key, typename Value>
  folly::Optional<ConstIterator> assign_if_equal(
      Key&& k, const ValueType& expected, Value&& desired) { __builtin_trap() /* STUB: not implemented */; }

  // Copying wrappers around insert and find.
  // Only available for copyable types.
  const ValueType operator[](const KeyType& key) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Key, EnableHeterogeneousInsert<Key, int> = 0>
  const ValueType operator[](const Key& key) { __builtin_trap() /* STUB: not implemented */; }

  const ValueType at(const KeyType& key) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename K, EnableHeterogeneousFind<K, int> = 0>
  const ValueType at(const K& key) const { __builtin_trap() /* STUB: not implemented */; }

  // TODO update assign interface, operator[], at

  size_type erase(const key_type& k) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K, EnableHeterogeneousErase<K, int> = 0>
  size_type erase(const K& k) { __builtin_trap() /* STUB: not implemented */; }

  // Calls the hash function, and therefore may throw.
  // This function doesn't necessarily delete the item that pos points to.
  // It simply tries erasing the item associated with the same key.
  // While this behavior can be confusing, erase(iterator) is often found in
  // std data structures so we follow a similar pattern here.
  ConstIterator erase(ConstIterator& pos) { __builtin_trap() /* STUB: not implemented */; }

  // Erase if and only if key k is equal to expected
  size_type erase_if_equal(const key_type& k, const ValueType& expected) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K, EnableHeterogeneousErase<K, int> = 0>
  size_type erase_if_equal(const K& k, const ValueType& expected) { __builtin_trap() /* STUB: not implemented */; }

  // Erase if predicate evaluates to true on the existing value
  template <typename Predicate>
  size_type erase_key_if(const key_type& k, Predicate&& predicate) { __builtin_trap() /* STUB: not implemented */; }

  template <
      typename K,
      typename Predicate,
      EnableHeterogeneousErase<K, int> = 0>
  size_type erase_key_if(const K& k, Predicate&& predicate) { __builtin_trap() /* STUB: not implemented */; }

  // NOT noexcept, initializes new shard segments vs.
  void clear() { __builtin_trap() /* STUB: not implemented */; }

  void reserve(size_t count) { __builtin_trap() /* STUB: not implemented */; }

  // This is a rolling size, and is not exact at any moment in time.
  size_t size() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  float max_load_factor() const { __builtin_trap() /* STUB: not implemented */; }

  void max_load_factor(float factor) { __builtin_trap() /* STUB: not implemented */; }

  class ConstIterator {
   public:
    friend class ConcurrentHashMap;

    const value_type& operator*() const { __builtin_trap() /* STUB: not implemented */; }

    const value_type* operator->() const { __builtin_trap() /* STUB: not implemented */; }

    ConstIterator& operator++() { __builtin_trap() /* STUB: not implemented */; }

    bool operator==(const ConstIterator& o) const { __builtin_trap() /* STUB: not implemented */; }

    bool operator!=(const ConstIterator& o) const { __builtin_trap() /* STUB: not implemented */; }

    ConstIterator& operator=(const ConstIterator& o) = delete;

    ConstIterator& operator=(ConstIterator&& o) noexcept { __builtin_trap() /* STUB: not implemented */; }

    ConstIterator(const ConstIterator& o) = delete;

    ConstIterator(ConstIterator&& o) noexcept
        : it_(std::move(o.it_)),
          segment_(std::exchange(o.segment_, uint64_t(NumShards))),
          parent_(std::exchange(o.parent_, nullptr)) { __builtin_trap() /* STUB: not implemented */; }

    ConstIterator(const ConcurrentHashMap* parent, uint64_t segment)
        : segment_(segment), parent_(parent) { __builtin_trap() /* STUB: not implemented */; }

   private:
    // cbegin iterator
    explicit ConstIterator(const ConcurrentHashMap* parent)
        : it_(nullptr),
          segment_(parent->beginSeg_.load(std::memory_order_acquire)),
          parent_(parent) { __builtin_trap() /* STUB: not implemented */; }

    // cend iterator
    explicit ConstIterator(uint64_t shards) : it_(nullptr), segment_(shards) { __builtin_trap() /* STUB: not implemented */; }

    void advanceIfAtSegmentEnd() { __builtin_trap() /* STUB: not implemented */; }

    FOLLY_ALWAYS_INLINE void advanceToSegmentBegin() { __builtin_trap() /* STUB: not implemented */; }

    typename SegmentT::Iterator it_;
    uint64_t segment_;
    const ConcurrentHashMap* parent_;
  };

 private:
  template <typename K>
  ConstIterator findImpl(const K& k) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  const ValueType atImpl(const K& k) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename Key>
  std::pair<ConstIterator, bool> insertImpl(std::pair<Key, mapped_type>&& foo) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  size_type eraseImpl(const K& k) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K, typename Predicate>
  size_type eraseKeyIfImpl(const K& k, Predicate&& predicate) { __builtin_trap() /* STUB: not implemented */; }

  uint64_t pickSegment(size_t h) const { __builtin_trap() /* STUB: not implemented */; }

  SegmentT* ensureSegment(uint64_t i) const { __builtin_trap() /* STUB: not implemented */; }

  void updateBeginAndEndSegments(uint64_t i) const { __builtin_trap() /* STUB: not implemented */; }

  bool casSeg(Atom<uint64_t>& seg, uint64_t& expval, uint64_t newval) const { __builtin_trap() /* STUB: not implemented */; }

  hazptr_obj_cohort<Atom>* cohort() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  hazptr_obj_cohort<Atom>* ensureCohort() const { __builtin_trap() /* STUB: not implemented */; }

  void cohort_shutdown_cleanup() { __builtin_trap() /* STUB: not implemented */; }

  mutable Atom<SegmentT*> segments_[NumShards];
  size_t size_{0};
  size_t max_size_{0};
  mutable Atom<hazptr_obj_cohort<Atom>*> cohort_{nullptr};
  mutable Atom<uint64_t> beginSeg_{NumShards};
  mutable Atom<uint64_t> endSeg_{0};
};

template <
    typename KeyType,
    typename ValueType,
    typename HashFn = std::hash<KeyType>,
    typename KeyEqual = std::equal_to<KeyType>,
    typename Allocator = std::allocator<uint8_t>,
    uint8_t ShardBits = 8,
    template <typename> class Atom = std::atomic,
    class Mutex = std::mutex>
using ConcurrentHashMapSIMD = ConcurrentHashMap<
    KeyType,
    ValueType,
    HashFn,
    KeyEqual,
    Allocator,
    ShardBits,
    Atom,
    Mutex,
#if (                                                        \
    FOLLY_SSE_PREREQ(4, 2) ||                                \
    (FOLLY_AARCH64 && FOLLY_F14_CRC_INTRINSIC_AVAILABLE)) && \
    FOLLY_F14_VECTOR_INTRINSICS_AVAILABLE
    detail::concurrenthashmap::simd::SIMDTable
#else
    // fallback to regular impl
    detail::concurrenthashmap::bucket::BucketTable
#endif
    >;

} // namespace folly
