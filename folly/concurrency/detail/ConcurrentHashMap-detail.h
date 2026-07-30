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

#include <algorithm>
#include <atomic>
#include <memory>
#include <mutex>
#include <new>

#include <folly/ScopeGuard.h>
#include <folly/container/HeterogeneousAccess.h>
#include <folly/container/detail/F14Mask.h>
#include <folly/lang/Align.h>
#include <folly/lang/Exception.h>
#include <folly/synchronization/Hazptr.h>

#if FOLLY_AARCH64 && FOLLY_F14_CRC_INTRINSIC_AVAILABLE
#include <arm_acle.h>
#include <arm_neon.h>

#if FOLLY_ARM_FEATURE_NEON_SVE_BRIDGE
#include <arm_sve.h>

#include <arm_neon_sve_bridge.h> // @manual
#endif

#elif FOLLY_SSE_PREREQ(4, 2) && !FOLLY_MOBILE
#include <nmmintrin.h>
#endif

namespace folly {

namespace detail {

namespace concurrenthashmap {

template <typename Class, typename ValueType, typename Allocator>
class alignas(alignof(ValueType)) AlignedStorage {
  struct alignas(alignof(Class)) Dummy {};

  using DummyAllocator =
      typename std::allocator_traits<Allocator>::template rebind_alloc<Dummy>;
  using DummyAllocTraits = std::allocator_traits<DummyAllocator>;

  static size_t calculateNeededDummyCount(size_t count) { __builtin_trap() /* STUB: not implemented */; }

 public:
  ValueType* array() noexcept { __builtin_trap() /* STUB: not implemented */; }

 protected:
  static Class* allocate(size_t count) { __builtin_trap() /* STUB: not implemented */; }

  void deallocate(size_t count) { __builtin_trap() /* STUB: not implemented */; }
};

enum class InsertType {
  DOES_NOT_EXIST, // insert/emplace operations.  If key exists, return false.
  MUST_EXIST, // assign operations.  If key does not exist, return false.
  ANY, // insert_or_assign.
  MATCH, // assign_if_equal (not in std).  For concurrent maps, a
         // way to atomically change a value if equal to some other
         // value.
  MATCH_OR_DOES_NOT_EXIST, // behaves like MATCH if key exists, inserts if key
                           // does not exist.
};

template <
    typename KeyType,
    typename ValueType,
    typename Allocator,
    template <typename> class Atom,
    typename Enabled = void>
class ValueHolder {
 public:
  using value_type = std::pair<const KeyType, ValueType>;

  explicit ValueHolder(const ValueHolder& other) : item_(other.item_) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Arg, typename... Args>
  ValueHolder(std::piecewise_construct_t, Arg&& k, Args&&... args)
      : item_(
            std::piecewise_construct,
            std::forward_as_tuple(std::forward<Arg>(k)),
            std::forward_as_tuple(std::forward<Args>(args)...)) { __builtin_trap() /* STUB: not implemented */; }
  value_type& getItem() { __builtin_trap() /* STUB: not implemented */; }

 private:
  value_type item_;
};

// If the ValueType is not copy constructible, we can instead add
// an extra indirection.  Adds more allocations / deallocations and
// pulls in an extra cacheline.
template <
    typename KeyType,
    typename ValueType,
    typename Allocator,
    template <typename> class Atom>
class ValueHolder<
    KeyType,
    ValueType,
    Allocator,
    Atom,
    std::enable_if_t<
        !std::is_nothrow_copy_constructible<ValueType>::value ||
        !std::is_nothrow_copy_constructible<KeyType>::value>> {
  using value_type = std::pair<const KeyType, ValueType>;

  struct CountedItem {
    value_type kv_;
    Atom<uint32_t> numlinks_{1}; // Number of incoming links

    template <typename Arg, typename... Args>
    CountedItem(std::piecewise_construct_t, Arg&& k, Args&&... args)
        : kv_(std::piecewise_construct,
              std::forward_as_tuple(std::forward<Arg>(k)),
              std::forward_as_tuple(std::forward<Args>(args)...)) { __builtin_trap() /* STUB: not implemented */; }

    value_type& getItem() { __builtin_trap() /* STUB: not implemented */; }

    void acquireLink() { __builtin_trap() /* STUB: not implemented */; }

    bool releaseLink() { __builtin_trap() /* STUB: not implemented */; }
  }; // CountedItem
  // Back to ValueHolder specialization

  struct DeallocateFn { // Avoids dependent lambdas in function templates
    ValueHolder& self;
    void operator()() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  };

  CountedItem* item_; // Link to unique key-value item.

 public:
  explicit ValueHolder(const ValueHolder& other) { __builtin_trap() /* STUB: not implemented */; }

  ValueHolder& operator=(const ValueHolder&) = delete;

  template <typename Arg, typename... Args>
  ValueHolder(std::piecewise_construct_t, Arg&& k, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  ~ValueHolder() { __builtin_trap() /* STUB: not implemented */; }

  value_type& getItem() { __builtin_trap() /* STUB: not implemented */; }
}; // ValueHolder specialization

template <typename Node, typename Allocator>
struct AllocNodeGuard : NonCopyableNonMovable {
  struct DeallocateFn { // Avoids dependent lambdas in function templates
    AllocNodeGuard& self;
    void operator()() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  };

  Allocator alloc;
  Node* node{};

  void dismiss() { __builtin_trap() /* STUB: not implemented */; }
  Node* release() { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Arg>
  explicit AllocNodeGuard(Allocator alloc_, Arg&&... arg)
      : alloc{std::move(alloc_)}, node{(Node*)alloc.allocate(sizeof(Node))} { __builtin_trap() /* STUB: not implemented */; }

  ~AllocNodeGuard() { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Arg>
  static Node* make(Allocator alloc_, Arg&&... arg) { __builtin_trap() /* STUB: not implemented */; }
};

// hazptr deleter that can use an allocator.
template <typename Allocator>
class HazptrDeleter {
 public:
  template <typename Node>
  void operator()(Node* node) { __builtin_trap() /* STUB: not implemented */; }
};

class HazptrTableDeleter {
  size_t count_;

 public:
  HazptrTableDeleter(size_t count) : count_(count) { __builtin_trap() /* STUB: not implemented */; }
  HazptrTableDeleter() = default;
  template <typename Table>
  void operator()(Table* table) { __builtin_trap() /* STUB: not implemented */; }
};

namespace bucket {

template <
    typename KeyType,
    typename ValueType,
    typename Allocator,
    template <typename> class Atom = std::atomic>
class NodeT
    : public hazptr_obj_base_linked<
          NodeT<KeyType, ValueType, Allocator, Atom>,
          Atom,
          concurrenthashmap::HazptrDeleter<Allocator>> {
 public:
  using value_type = std::pair<const KeyType, ValueType>;

  explicit NodeT(hazptr_obj_cohort<Atom>* cohort, NodeT* other)
      : item_(other->item_) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Arg, typename... Args>
  NodeT(hazptr_obj_cohort<Atom>* cohort, Arg&& k, Args&&... args)
      : item_(
            std::piecewise_construct,
            std::forward<Arg>(k),
            std::forward<Args>(args)...) { __builtin_trap() /* STUB: not implemented */; }

  void release() { __builtin_trap() /* STUB: not implemented */; }

  value_type& getItem() { __builtin_trap() /* STUB: not implemented */; }

  template <typename S>
  void push_links(bool m, S& s) { __builtin_trap() /* STUB: not implemented */; }

  Atom<NodeT*> next_{nullptr};

 private:
  void init(hazptr_obj_cohort<Atom>* cohort) { __builtin_trap() /* STUB: not implemented */; }

  ValueHolder<KeyType, ValueType, Allocator, Atom> item_;
};

template <
    typename KeyType,
    typename ValueType,
    uint8_t ShardBits = 0,
    typename HashFn = std::hash<KeyType>,
    typename KeyEqual = std::equal_to<KeyType>,
    typename Allocator = std::allocator<uint8_t>,
    template <typename> class Atom = std::atomic,
    class Mutex = std::mutex>
class alignas(64) BucketTable {
 public:
  // Slightly higher than 1.0, in case hashing to shards isn't
  // perfectly balanced, reserve(size) will still work without
  // rehashing.
  static constexpr float kDefaultLoadFactor = 1.05f;
  using value_type = std::pair<const KeyType, ValueType>;

  using Node =
      concurrenthashmap::bucket::NodeT<KeyType, ValueType, Allocator, Atom>;
  using InsertType = concurrenthashmap::InsertType;
  class Iterator;

  BucketTable(
      size_t initial_buckets,
      float load_factor,
      size_t max_size,
      hazptr_obj_cohort<Atom>* cohort)
      : load_factor_(load_factor), max_size_(max_size) { __builtin_trap() /* STUB: not implemented */; }

  ~BucketTable() { __builtin_trap() /* STUB: not implemented */; }

  size_t size() { __builtin_trap() /* STUB: not implemented */; }

  void clearSize() { __builtin_trap() /* STUB: not implemented */; }

  void incSize() { __builtin_trap() /* STUB: not implemented */; }

  void decSize() { __builtin_trap() /* STUB: not implemented */; }

  bool empty() { __builtin_trap() /* STUB: not implemented */; }

  template <typename MatchFunc, typename K, typename... Args>
  bool insert(
      Iterator& it,
      size_t h,
      const K& k,
      InsertType type,
      MatchFunc match,
      hazptr_obj_cohort<Atom>* cohort,
      Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  template <typename MatchFunc, typename K, typename... Args>
  bool insert(
      Iterator& it,
      size_t h,
      const K& k,
      InsertType type,
      MatchFunc match,
      Node* cur,
      hazptr_obj_cohort<Atom>* cohort) { __builtin_trap() /* STUB: not implemented */; }

  // Must hold lock.
  void rehash(size_t bucket_count, hazptr_obj_cohort<Atom>* cohort) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  bool find(Iterator& res, size_t h, const K& k) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K, typename MatchFunc>
  std::size_t erase(size_t h, const K& key, Iterator* iter, MatchFunc match) { __builtin_trap() /* STUB: not implemented */; }

  void clear(hazptr_obj_cohort<Atom>* cohort) { __builtin_trap() /* STUB: not implemented */; }

  void max_load_factor(float factor) { __builtin_trap() /* STUB: not implemented */; }

  Iterator cbegin() { __builtin_trap() /* STUB: not implemented */; }

  Iterator cend() { __builtin_trap() /* STUB: not implemented */; }

 private:
  using BucketRoot = hazptr_root<Node, Atom>;
  class Buckets
      : public hazptr_obj_base<
            Buckets,
            Atom,
            concurrenthashmap::HazptrTableDeleter>,
        public AlignedStorage<Buckets, BucketRoot, Allocator> {
    Buckets() = default;
    ~Buckets() = default;

   public:
    static Buckets* create(size_t count, hazptr_obj_cohort<Atom>* cohort) { __builtin_trap() /* STUB: not implemented */; }

    void destroy(size_t count) { __builtin_trap() /* STUB: not implemented */; }

    void unlink_and_reclaim_nodes(size_t count) { __builtin_trap() /* STUB: not implemented */; }
  };

 public:
  class Iterator {
   public:
    FOLLY_ALWAYS_INLINE Iterator()
        : hazptrs_(make_hazard_pointer_array<3, Atom>()) { __builtin_trap() /* STUB: not implemented */; }
    FOLLY_ALWAYS_INLINE explicit Iterator(std::nullptr_t) : hazptrs_() { __builtin_trap() /* STUB: not implemented */; }
    FOLLY_ALWAYS_INLINE ~Iterator() { __builtin_trap() /* STUB: not implemented */; }

    void setNode(
        Node* node, Buckets* buckets, size_t bucket_count, uint64_t idx) { __builtin_trap() /* STUB: not implemented */; }

    const value_type& operator*() const { __builtin_trap() /* STUB: not implemented */; }

    const value_type* operator->() const { __builtin_trap() /* STUB: not implemented */; }

    const Iterator& operator++() { __builtin_trap() /* STUB: not implemented */; }

    void next() { __builtin_trap() /* STUB: not implemented */; }

    bool operator==(const Iterator& o) const { __builtin_trap() /* STUB: not implemented */; }

    bool operator!=(const Iterator& o) const { __builtin_trap() /* STUB: not implemented */; }

    Iterator& operator=(const Iterator& o) = delete;

    Iterator& operator=(Iterator&& o) noexcept { __builtin_trap() /* STUB: not implemented */; }

    Iterator(const Iterator& o) = delete;

    Iterator(Iterator&& o) noexcept
        : hazptrs_(std::move(o.hazptrs_)),
          node_(std::exchange(o.node_, nullptr)),
          buckets_(std::exchange(o.buckets_, nullptr)),
          bucket_count_(std::exchange(o.bucket_count_, 0)),
          idx_(std::exchange(o.idx_, 0)) { __builtin_trap() /* STUB: not implemented */; }

    // These are accessed directly from the functions above
    hazptr_array<3, Atom> hazptrs_;

   private:
    Node* node_{nullptr};
    Buckets* buckets_{nullptr};
    size_t bucket_count_{0};
    uint64_t idx_{0};
  };

 private:
  // Shards have already used low ShardBits of the hash.
  // Shift it over to use fresh bits.
  uint64_t getIdx(size_t bucket_count, size_t hash) { __builtin_trap() /* STUB: not implemented */; }
  void getBucketsAndCount(
      size_t& bcount, Buckets*& buckets, hazptr_holder<Atom>& hazptr) { __builtin_trap() /* STUB: not implemented */; }

  template <typename MatchFunc, typename K, typename... Args>
  bool doInsert(
      Iterator& it,
      size_t h,
      const K& k,
      InsertType type,
      MatchFunc match,
      Node* cur,
      hazptr_obj_cohort<Atom>* cohort,
      Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  Mutex m_;
  float load_factor_;
  size_t load_factor_nodes_;
  Atom<size_t> size_{0};
  size_t const max_size_;

  // Fields needed for read-only access, on separate cacheline.
  alignas(64) Atom<Buckets*> buckets_{nullptr};
  std::atomic<uint64_t> seqlock_{0};
  Atom<size_t> bucket_count_;
};

} // namespace bucket

#if (                                                        \
    FOLLY_SSE_PREREQ(4, 2) ||                                \
    (FOLLY_AARCH64 && FOLLY_F14_CRC_INTRINSIC_AVAILABLE)) && \
    FOLLY_F14_VECTOR_INTRINSICS_AVAILABLE

namespace simd {

using folly::f14::detail::DenseMaskIter;
using folly::f14::detail::FirstEmptyInMask;
using folly::f14::detail::FullMask;
using folly::f14::detail::MaskType;
using folly::f14::detail::SparseMaskIter;

using folly::hazptr_obj_base;
using folly::hazptr_obj_cohort;

template <
    typename KeyType,
    typename ValueType,
    typename Allocator,
    template <typename> class Atom = std::atomic>
class NodeT
    : public hazptr_obj_base<
          NodeT<KeyType, ValueType, Allocator, Atom>,
          Atom,
          HazptrDeleter<Allocator>> {
 public:
  using value_type = std::pair<const KeyType, ValueType>;

  template <typename Arg, typename... Args>
  NodeT(hazptr_obj_cohort<Atom>* cohort, Arg&& k, Args&&... args)
      : item_(
            std::piecewise_construct,
            std::forward_as_tuple(std::forward<Arg>(k)),
            std::forward_as_tuple(std::forward<Args>(args)...)) { __builtin_trap() /* STUB: not implemented */; }

  value_type& getItem() { __builtin_trap() /* STUB: not implemented */; }

 private:
  void init(hazptr_obj_cohort<Atom>* cohort) { __builtin_trap() /* STUB: not implemented */; }

  value_type item_;
};

constexpr std::size_t kRequiredVectorAlignment =
    constexpr_max(std::size_t{16}, alignof(max_align_t));

template <
    typename KeyType,
    typename ValueType,
    uint8_t ShardBits = 0,
    typename HashFn = std::hash<KeyType>,
    typename KeyEqual = std::equal_to<KeyType>,
    typename Allocator = std::allocator<uint8_t>,
    template <typename> class Atom = std::atomic,
    class Mutex = std::mutex>
class alignas(64) SIMDTable {
 public:
  using Node =
      concurrenthashmap::simd::NodeT<KeyType, ValueType, Allocator, Atom>;

 private:
  using HashPair = std::pair<std::size_t, std::size_t>;
  struct alignas(kRequiredVectorAlignment) Chunk {
    static constexpr unsigned kCapacity = 14;
    static constexpr unsigned kDesiredCapacity = 12;

    static constexpr MaskType kFullMask = FullMask<kCapacity>::value;

   private:
    // Non-empty tags have their top bit set.

    // tags [0,8)
    Atom<uint64_t> tags_low_;

    // tags_hi_ holds tags [8,14), hostedOverflowCount and outboundOverflowCount

    // hostedOverflowCount: the number of values in this chunk that were placed
    // because they overflowed their desired chunk.

    // outboundOverflowCount: num values that would have been placed into this
    // chunk if there had been space, including values that also overflowed
    // previous full chunks.  This value saturates; once it becomes 255 it no
    // longer increases nor decreases.

    // Note: more bits can be used for outboundOverflowCount if this
    // optimization becomes useful
    Atom<uint64_t> tags_hi_;

    std::array<aligned_storage_for_t<Atom<Node*>>, kCapacity> rawItems_;

   public:
    void clear() { __builtin_trap() /* STUB: not implemented */; }

    std::size_t tag(std::size_t index) const { __builtin_trap() /* STUB: not implemented */; }

    void setTag(std::size_t index, std::size_t tag) { __builtin_trap() /* STUB: not implemented */; }

    void setNodeAndTag(std::size_t index, Node* node, std::size_t tag) { __builtin_trap() /* STUB: not implemented */; }

    void clearNodeAndTag(std::size_t index) { __builtin_trap() /* STUB: not implemented */; }

#ifdef __aarch64__

#if FOLLY_ARM_FEATURE_NEON_SVE_BRIDGE

    ////////
    // Tag filtering using SVE intrinsics

    SparseMaskIter tagMatchIter(std::size_t needle, svbool_t& outPred) const { __builtin_trap() /* STUB: not implemented */; }

#else

    ////////
    // Tag filtering using NEON intrinsics

    SparseMaskIter tagMatchIter(std::size_t needle) const { __builtin_trap() /* STUB: not implemented */; }

#endif

    MaskType occupiedMask() const { __builtin_trap() /* STUB: not implemented */; }

#else

    ////////
    // Tag filtering using SSE2 intrinsics

    SparseMaskIter tagMatchIter(std::size_t needle) const { __builtin_trap() /* STUB: not implemented */; }

    MaskType occupiedMask() const { __builtin_trap() /* STUB: not implemented */; }

#endif

    DenseMaskIter occupiedIter() const { __builtin_trap() /* STUB: not implemented */; }

    FirstEmptyInMask firstEmpty() const { __builtin_trap() /* STUB: not implemented */; }

    Atom<Node*>* itemAddr(std::size_t i) const { __builtin_trap() /* STUB: not implemented */; }

    Atom<Node*>& item(size_t i) { __builtin_trap() /* STUB: not implemented */; }

    static constexpr uint64_t kOutboundOverflowIndex = 7 * 8;
    static constexpr uint64_t kSaturatedOutboundOverflowCount = 0xffULL
        << kOutboundOverflowIndex;
    static constexpr uint64_t kOutboundOverflowOperand = 0x1ULL
        << kOutboundOverflowIndex;

    unsigned outboundOverflowCount() const { __builtin_trap() /* STUB: not implemented */; }

    void incrOutboundOverflowCount() { __builtin_trap() /* STUB: not implemented */; }

    void decrOutboundOverflowCount() { __builtin_trap() /* STUB: not implemented */; }

    static constexpr uint64_t kHostedOverflowIndex = 6 * 8;
    static constexpr uint64_t kHostedOverflowOperand = 0x10ULL
        << kHostedOverflowIndex;

    unsigned hostedOverflowCount() const { __builtin_trap() /* STUB: not implemented */; }

    void incrHostedOverflowCount() { __builtin_trap() /* STUB: not implemented */; }

    void decrHostedOverflowCount() { __builtin_trap() /* STUB: not implemented */; }
  };

  class Chunks
      : public hazptr_obj_base<Chunks, Atom, HazptrTableDeleter>,
        public AlignedStorage<Chunks, Chunk, Allocator> {
    Chunks() = default;
    ~Chunks() = default;

   public:
    static Chunks* create(size_t count, hazptr_obj_cohort<Atom>* cohort) { __builtin_trap() /* STUB: not implemented */; }

    void destroy(size_t count) { __builtin_trap() /* STUB: not implemented */; }

    void reclaim_nodes(size_t count) { __builtin_trap() /* STUB: not implemented */; }

    Chunk* getChunk(size_t index, size_t ccount) { __builtin_trap() /* STUB: not implemented */; }
  };

 public:
  static constexpr float kDefaultLoadFactor =
      Chunk::kDesiredCapacity / (float)Chunk::kCapacity;

  using value_type = std::pair<const KeyType, ValueType>;

  using InsertType = concurrenthashmap::InsertType;

  class Iterator {
   public:
    FOLLY_ALWAYS_INLINE Iterator()
        : hazptrs_(make_hazard_pointer_array<2, Atom>()) { __builtin_trap() /* STUB: not implemented */; }
    FOLLY_ALWAYS_INLINE explicit Iterator(std::nullptr_t) : hazptrs_() { __builtin_trap() /* STUB: not implemented */; }
    FOLLY_ALWAYS_INLINE ~Iterator() { __builtin_trap() /* STUB: not implemented */; }

    void setNode(
        Node* node,
        Chunks* chunks,
        size_t chunk_count,
        uint64_t chunk_idx,
        uint64_t tag_idx) { __builtin_trap() /* STUB: not implemented */; }

    const value_type& operator*() const { __builtin_trap() /* STUB: not implemented */; }

    const value_type* operator->() const { __builtin_trap() /* STUB: not implemented */; }

    const Iterator& operator++() { __builtin_trap() /* STUB: not implemented */; }

    void next() { __builtin_trap() /* STUB: not implemented */; }

    bool operator==(const Iterator& o) const { __builtin_trap() /* STUB: not implemented */; }

    bool operator!=(const Iterator& o) const { __builtin_trap() /* STUB: not implemented */; }

    Iterator& operator=(const Iterator& o) = delete;

    Iterator& operator=(Iterator&& o) noexcept { __builtin_trap() /* STUB: not implemented */; }

    Iterator(const Iterator& o) = delete;

    Iterator(Iterator&& o) noexcept
        : hazptrs_(std::move(o.hazptrs_)),
          node_(std::exchange(o.node_, nullptr)),
          chunks_(std::exchange(o.chunks_, nullptr)),
          chunk_count_(std::exchange(o.chunk_count_, 0)),
          chunk_idx_(std::exchange(o.chunk_idx_, 0)),
          tag_idx_(std::exchange(o.tag_idx_, 0)) { __builtin_trap() /* STUB: not implemented */; }

    // These are accessed directly from the functions above
    hazptr_array<2, Atom> hazptrs_;

   private:
    void findNextNode() { __builtin_trap() /* STUB: not implemented */; }

    Node* node_{nullptr};
    Chunks* chunks_{nullptr};
    size_t chunk_count_{0};
    uint64_t chunk_idx_{0};
    uint64_t tag_idx_{0};
  };

  SIMDTable(
      size_t initial_size,
      float load_factor,
      size_t max_size,
      hazptr_obj_cohort<Atom>* cohort)
      : load_factor_(load_factor),
        max_size_(max_size),
        chunks_(nullptr),
        chunk_count_(0) { __builtin_trap() /* STUB: not implemented */; }

  ~SIMDTable() { __builtin_trap() /* STUB: not implemented */; }

  size_t size() { __builtin_trap() /* STUB: not implemented */; }

  void clearSize() { __builtin_trap() /* STUB: not implemented */; }

  void incSize() { __builtin_trap() /* STUB: not implemented */; }

  void decSize() { __builtin_trap() /* STUB: not implemented */; }

  bool empty() { __builtin_trap() /* STUB: not implemented */; }

  template <typename MatchFunc, typename K, typename... Args>
  bool insert(
      Iterator& it,
      size_t h,
      const K& k,
      InsertType type,
      MatchFunc match,
      hazptr_obj_cohort<Atom>* cohort,
      Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  template <typename MatchFunc, typename K, typename... Args>
  bool insert(
      Iterator& it,
      size_t h,
      const K& k,
      InsertType type,
      MatchFunc match,
      Node* cur,
      hazptr_obj_cohort<Atom>* cohort) { __builtin_trap() /* STUB: not implemented */; }

  void rehash(size_t size, hazptr_obj_cohort<Atom>* cohort) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  bool find(Iterator& res, size_t h, const K& k) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K, typename MatchFunc>
  std::size_t erase(size_t h, const K& key, Iterator* iter, MatchFunc match) { __builtin_trap() /* STUB: not implemented */; }

  void clear(hazptr_obj_cohort<Atom>* cohort) { __builtin_trap() /* STUB: not implemented */; }

  void max_load_factor(float factor) { __builtin_trap() /* STUB: not implemented */; }

  Iterator cbegin() { __builtin_trap() /* STUB: not implemented */; }

  Iterator cend() { __builtin_trap() /* STUB: not implemented */; }

 private:
  static HashPair splitHash(std::size_t hash) { __builtin_trap() /* STUB: not implemented */; }

  static size_t probeDelta(HashPair hp) { __builtin_trap() /* STUB: not implemented */; }

  // Must hold lock.
  template <typename K>
  Node* find_internal(
      const K& k,
      const HashPair& hp,
      Chunks* chunks,
      size_t ccount,
      size_t& chunk_idx,
      size_t& tag_idx) { __builtin_trap() /* STUB: not implemented */; }

  template <typename MatchFunc, typename K, typename... Args>
  bool prepare_insert(
      Iterator& it,
      const K& k,
      InsertType type,
      MatchFunc match,
      hazptr_obj_cohort<Atom>* cohort,
      size_t& chunk_idx,
      size_t& tag_idx,
      Node*& node,
      Chunks*& chunks,
      size_t& ccount,
      const HashPair& hp) { __builtin_trap() /* STUB: not implemented */; }

  void rehash_internal(
      size_t new_chunk_count, hazptr_obj_cohort<Atom>* cohort) { __builtin_trap() /* STUB: not implemented */; }

  void getChunksAndCount(
      size_t& ccount, Chunks*& chunks, hazptr_holder<Atom>& hazptr) { __builtin_trap() /* STUB: not implemented */; }

  std::pair<size_t, size_t> findEmptyInsertLocation(
      Chunks* chunks, size_t ccount, const HashPair& hp) { __builtin_trap() /* STUB: not implemented */; }

  Mutex m_;
  float load_factor_; // ceil of 1.0
  size_t grow_threshold_;
  Atom<size_t> size_{0};
  size_t const max_size_;

  // Fields needed for read-only access, on separate cacheline.
  alignas(64) Atom<Chunks*> chunks_{nullptr};
  std::atomic<uint64_t> seqlock_{0};
  Atom<size_t> chunk_count_;
};
} // namespace simd

#endif // FOLLY_SSE_PREREQ(4, 2) && FOLLY_F14_VECTOR_INTRINSICS_AVAILABLE

template <typename ValueType>
struct EqualTo1 {
  const ValueType& rhs;
  bool operator()(const ValueType& lhs) const { __builtin_trap() /* STUB: not implemented */; }
};
template <typename ValueType>
EqualTo1(const ValueType&) -> EqualTo1<ValueType>;

} // namespace concurrenthashmap

/* A Segment is a single shard of the ConcurrentHashMap.
 * All writes take the lock, while readers are all wait-free.
 * Readers always proceed in parallel with the single writer.
 *
 *
 * Possible additional optimizations:
 *
 * * insert / erase could be lock / wait free.  Would need to be
 *   careful that assign and rehash don't conflict (possibly with
 *   reader/writer lock, or microlock per node or per bucket, etc).
 *   Java 8 goes halfway, and does lock per bucket, except for the
 *   first item, that is inserted with a CAS (which is somewhat
 *   specific to java having a lock per object)
 *
 * * I tried using trylock() and find() to warm the cache for insert()
 *   and erase() similar to Java 7, but didn't have much luck.
 *
 * * We could order elements using split ordering, for faster rehash,
 *   and no need to ever copy nodes.  Note that a full split ordering
 *   including dummy nodes increases the memory usage by 2x, but we
 *   could split the difference and still require a lock to set bucket
 *   pointers.
 */
template <
    typename KeyType,
    typename ValueType,
    uint8_t ShardBits = 0,
    typename HashFn = std::hash<KeyType>,
    typename KeyEqual = std::equal_to<KeyType>,
    typename Allocator = std::allocator<uint8_t>,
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
        class> class Impl = concurrenthashmap::bucket::BucketTable>
class alignas(64) ConcurrentHashMapSegment {
  using ImplT = Impl<
      KeyType,
      ValueType,
      ShardBits,
      HashFn,
      KeyEqual,
      Allocator,
      Atom,
      Mutex>;

 public:
  using key_type = KeyType;
  using mapped_type = ValueType;
  using value_type = std::pair<const KeyType, ValueType>;
  using size_type = std::size_t;

  using InsertType = concurrenthashmap::InsertType;
  using Iterator = typename ImplT::Iterator;
  using Node = typename ImplT::Node;
  static constexpr float kDefaultLoadFactor = ImplT::kDefaultLoadFactor;

  ConcurrentHashMapSegment(
      size_t initial_buckets,
      float load_factor,
      size_t max_size,
      hazptr_obj_cohort<Atom>* cohort)
      : impl_(initial_buckets, load_factor, max_size, cohort), cohort_(cohort) { __builtin_trap() /* STUB: not implemented */; }

  ~ConcurrentHashMapSegment() = default;

  size_t size() { __builtin_trap() /* STUB: not implemented */; }

  bool empty() { __builtin_trap() /* STUB: not implemented */; }

  template <typename Key>
  bool insert(Iterator& it, size_t h, std::pair<Key, mapped_type>&& foo) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Key, typename Value>
  bool insert(Iterator& it, size_t h, Key&& k, Value&& v) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Key, typename... Args>
  bool try_emplace(Iterator& it, size_t h, Key&& k, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Args>
  bool emplace(Iterator& it, size_t h, const KeyType& k, Node* node) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Key, typename Value>
  bool insert_or_assign(Iterator& it, size_t h, Key&& k, Value&& v) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Key, typename Value, typename Predicate>
  bool insert_or_assign_if(
      Iterator& it, size_t h, Key&& k, Value&& desired, Predicate&& predicate) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Key, typename Value>
  bool assign(Iterator& it, size_t h, Key&& k, Value&& v) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Key, typename Value, typename Predicate>
  bool assign_if(
      Iterator& it, size_t h, Key&& k, Value&& desired, Predicate&& predicate) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Key, typename Value>
  bool assign_if_equal(
      Iterator& it,
      size_t h,
      Key&& k,
      const ValueType& expected,
      Value&& desired) { __builtin_trap() /* STUB: not implemented */; }

  template <typename MatchFunc, typename K, typename... Args>
  bool insert_internal(
      Iterator& it,
      size_t h,
      const K& k,
      InsertType type,
      MatchFunc match,
      Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  template <typename MatchFunc, typename K, typename... Args>
  bool insert_internal(
      Iterator& it,
      size_t h,
      const K& k,
      InsertType type,
      MatchFunc match,
      Node* cur) { __builtin_trap() /* STUB: not implemented */; }

  // Must hold lock.
  void rehash(size_t bucket_count) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  bool find(Iterator& res, size_t h, const K& k) { __builtin_trap() /* STUB: not implemented */; }

  // Listed separately because we need a prev pointer.
  template <typename K>
  size_type erase(size_t h, const K& key) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K, typename Predicate>
  size_type erase_key_if(size_t h, const K& key, Predicate&& predicate) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K, typename MatchFunc>
  size_type erase_internal(
      size_t h, const K& key, Iterator* iter, MatchFunc match) { __builtin_trap() /* STUB: not implemented */; }

  // Unfortunately because we are reusing nodes on rehash, we can't
  // have prev pointers in the bucket chain.  We have to start the
  // search from the bucket.
  //
  // This is a small departure from standard stl containers: erase may
  // throw if hash or key_eq functions throw.
  void erase(Iterator& res, Iterator& pos, size_t h) { __builtin_trap() /* STUB: not implemented */; }

  void clear() { __builtin_trap() /* STUB: not implemented */; }

  void max_load_factor(float factor) { __builtin_trap() /* STUB: not implemented */; }

  Iterator cbegin() { __builtin_trap() /* STUB: not implemented */; }

  Iterator cend() { __builtin_trap() /* STUB: not implemented */; }

 private:
  ImplT impl_;
  hazptr_obj_cohort<Atom>* cohort_;
};
} // namespace detail
} // namespace folly
