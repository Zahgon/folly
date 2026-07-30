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
#include <exception>
#include <functional>
#include <memory>

#include <boost/intrusive/list.hpp>
#include <boost/iterator/iterator_adaptor.hpp>

#include <folly/CppAttributes.h>
#include <folly/container/F14Set.h>
#include <folly/container/HeterogeneousAccess.h>
#include <folly/lang/Exception.h>

namespace folly {

/**
 * A general purpose LRU evicting cache designed to support constant time
 * set/get/insert/erase ops. The only required configuration parameter is the
 * `maxSize`, which is the maximum number of entries held by the cache, which
 * is also dynamically changeable. Insertion will evict (and destroy with ~TKey
 * and ~TValue) existing entries in LRU order as needed to keep number of
 * entries less than maxSize. When automatic eviction is triggered, the
 * minimum number of evictions is `clearSize`, which is configurable with a
 * default of 1. If a callback is specified with setPruneHook, it is invoked
 * for each eviction. However, the prune hook cannot manage object lifetimes
 * because it is not invoked on erase nor cache destruction.
 *
 * This is NOT a thread-safe implementation.
 *
 * Iterators and references are only invalidated when the referenced entry
 * might have been removed (pruned or erased), like std::map.
 *
 * NOTE: maxSize==0 is a special case that disables automatic evictions.
 * prune() can be used for manually trimming down the number of entries.
 *
 * Implementation: Maintains a doubly linked list (`lru_`) of entry nodes in
 * LRU order, which are also connected to hash table index (`index_`). The
 * access order is maintained on the list by moving an element to the front
 * of list on a get, and adding to the front on insert. Assuming quality
 * hashing, set/get are both constant time operations.
 *
 * NOTE: Previous versions of this structure used a hash table size that was
 * fixed at creation time, but that limitation is no longer present.
 */
template <
    class TKey,
    class TValue,
    class THash = HeterogeneousAccessHash<TKey>,
    class TKeyEqual = HeterogeneousAccessEqualTo<TKey>>
class EvictingCacheMap {
 private:
  // typedefs for brevity
  struct Node;
  struct NodeList;
  struct KeyHasher;
  struct KeyValueEqual;
  using NodeMap = F14VectorSet<Node*, KeyHasher, KeyValueEqual>;
  using TPair = std::pair<const TKey, TValue>;

 public:
  using PruneHookCall = std::function<void(TKey, TValue&&)>;

  // iterator base : returns TPair on dereference
  template <typename Value, typename TIterator>
  class iterator_base
      : public boost::iterator_adaptor<
            iterator_base<Value, TIterator>,
            TIterator,
            Value,
            boost::bidirectional_traversal_tag> {
   public:
    iterator_base() { __builtin_trap() /* STUB: not implemented */; }

    explicit iterator_base(TIterator it)
        : iterator_base::iterator_adaptor_(it) { __builtin_trap() /* STUB: not implemented */; }

    template <typename V, typename I>
      requires(
          std::is_same<V const, Value>::value &&
          std::is_convertible<I, TIterator>::value)
    /* implicit */ iterator_base(iterator_base<V, I> const& other)
        : iterator_base::iterator_adaptor_(other.base()) { __builtin_trap() /* STUB: not implemented */; }

    Value& dereference() const { __builtin_trap() /* STUB: not implemented */; }
  };

  // iterators
  using iterator = iterator_base<TPair, typename NodeList::iterator>;
  using const_iterator =
      iterator_base<const TPair, typename NodeList::const_iterator>;
  using reverse_iterator =
      iterator_base<TPair, typename NodeList::reverse_iterator>;
  using const_reverse_iterator =
      iterator_base<const TPair, typename NodeList::const_reverse_iterator>;

  // public type aliases for convenience
  using key_type = TKey;
  using mapped_type = TValue;
  using hasher = THash;

  /*
   * Approximate size of memory used by each entry added to the cache,
   * including the shallow bits (sizeof) of TKey and TValue, but not the deep
   * bits. Using 128 (bytes per chunk) / 10 (avg entries per chunk) as
   * approximate F14 index entry size.
   */
  static constexpr std::size_t kApproximateEntryMemUsage = 13 + sizeof(Node);

 private:
  template <typename K>
  using IsIter = Disjunction<
      std::is_same<iterator, remove_cvref_t<K>>,
      std::is_same<const_iterator, remove_cvref_t<K>>>;

  template <typename K>
  static constexpr bool kEligibleForHeterogeneousFind =
      detail::EligibleForHeterogeneousFind<TKey, THash, TKeyEqual, K>::value;

  template <typename K>
  static constexpr bool kEligibleForHeterogeneousInsert =
      detail::EligibleForHeterogeneousInsert<TKey, THash, TKeyEqual, K>::value;

  template <typename K>
  static constexpr bool kEligibleForHeterogeneousErase =
      detail::EligibleForHeterogeneousFind<
          TKey,
          THash,
          TKeyEqual,
          std::conditional_t<IsIter<K>::value, TKey, K>>::value &&
      !IsIter<K>::value;

 public:
  /**
   * Construct a EvictingCacheMap
   * @param maxSize maximum size of the cache map.  Once the map size exceeds
   *     maxSize, the map will begin to evict.
   * @param clearSize the number of elements to clear at a time when automatic
   *     eviction on insert is triggered.
   */
  explicit EvictingCacheMap(
      std::size_t maxSize,
      std::size_t clearSize = 1,
      const THash& keyHash = THash(),
      const TKeyEqual& keyEqual = TKeyEqual())
      : keyHash_(keyHash),
        keyEqual_(keyEqual),
        index_(maxSize + /*transient*/ 1, keyHash_, keyEqual_),
        maxSize_(maxSize),
        clearSize_(clampClearSize(clearSize)) { __builtin_trap() /* STUB: not implemented */; }

  EvictingCacheMap(const EvictingCacheMap&) = delete;
  EvictingCacheMap& operator=(const EvictingCacheMap&) = delete;
  EvictingCacheMap(EvictingCacheMap&&) = default;
  EvictingCacheMap& operator=(EvictingCacheMap&&) = default;

  ~EvictingCacheMap() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Adjust the max size of EvictingCacheMap, evicting as needed to ensure the
   * new max is not exceeded.
   *
   * Calling this function with an argument of 0 removes the limit on the cache
   * size and elements are not evicted unless clients explicitly call prune.
   *
   * @param maxSize new maximum size of the cache map.
   * @param pruneHook eviction callback to use INSTEAD OF the configured one
   */
  void setMaxSize(size_t maxSize, PruneHookCall pruneHook = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  std::size_t getMaxSize() const { __builtin_trap() /* STUB: not implemented */; }

  void setClearSize(std::size_t clearSize) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Check for existence of a specific key in the map.  This operation has
   *     no effect on LRU order.
   * @param key key to search for
   * @return true if exists, false otherwise
   */
  bool exists(const TKey& key) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
    requires kEligibleForHeterogeneousFind<K>
  bool exists(const K& key) const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get the value associated with a specific key.  This function always
   *     promotes a found value to the head of the LRU.
   * @param key key associated with the value
   * @return the value if it exists
   * @throw std::out_of_range exception of the key does not exist
   */
  TValue& get(const TKey& key) [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return getImpl(key);
  }

  template <typename K>
    requires kEligibleForHeterogeneousFind<K>
  TValue& get(const K& key) [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return getImpl(key);
  }

  /**
   * Get the iterator associated with a specific key.  This function always
   *     promotes a found value to the head of the LRU.
   * @param key key to associate with value
   * @return the iterator of the object (a std::pair of const TKey, TValue) or
   *     end() if it does not exist
   */
  iterator find(const TKey& key) [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return findImpl(*this, key);
  }

  template <typename K>
    requires kEligibleForHeterogeneousFind<K>
  iterator find(const K& key) [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return findImpl(*this, key);
  }

  /**
   * Get the value associated with a specific key.  This function never
   *     promotes a found value to the head of the LRU.
   * @param key key associated with the value
   * @return the value if it exists
   * @throw std::out_of_range exception of the key does not exist
   */
  const TValue& getWithoutPromotion(const TKey& key) const
      [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return getWithoutPromotionImpl(*this, key);
  }

  template <typename K>
    requires kEligibleForHeterogeneousFind<K>
  const TValue& getWithoutPromotion(const K& key) const
      [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return getWithoutPromotionImpl(*this, key);
  }

  TValue& getWithoutPromotion(const TKey& key)
      [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return getWithoutPromotionImpl(*this, key);
  }

  template <typename K>
    requires kEligibleForHeterogeneousFind<K>
  TValue& getWithoutPromotion(const K& key) [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return getWithoutPromotionImpl(*this, key);
  }

  /**
   * Get the iterator associated with a specific key.  This function never
   *     promotes a found value to the head of the LRU.
   * @param key key to associate with value
   * @return the iterator of the object (a std::pair of const TKey, TValue) or
   *     end() if it does not exist
   */
  const_iterator findWithoutPromotion(const TKey& key) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
    requires kEligibleForHeterogeneousFind<K>
  const_iterator findWithoutPromotion(const K& key) const { __builtin_trap() /* STUB: not implemented */; }

  iterator findWithoutPromotion(const TKey& key) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
    requires kEligibleForHeterogeneousFind<K>
  iterator findWithoutPromotion(const K& key) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Erase the key-value pair associated with key if it exists. Prune hook
   * is not called unless one passed in here.
   * @param key key associated with the value
   * @param eraseHook callback to use with erased entry (similar to a prune
   * hook)
   * @return true if the key existed and was erased, else false
   */
  bool erase(const TKey& key, PruneHookCall eraseHook = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
    requires kEligibleForHeterogeneousErase<K>
  bool erase(const K& key, PruneHookCall eraseHook = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Erase the key-value pair associated with pos. Prune hook is not called
   * unless one passed in here.
   * @param pos iterator to the element to be erased
   * @param eraseHook callback to use with erased entry (similar to a prune
   * hook)
   * @return iterator to the following element or end() if pos was the last
   *     element
   */
  iterator erase(const_iterator pos, PruneHookCall eraseHook = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Set a key-value pair in the dictionary
   * @param key key to associate with value
   * @param value value to associate with the key
   * @param promote boolean flag indicating whether or not to move something
   *     to the front of an LRU.  This only really matters if you're setting
   *     a value that already exists.
   * @param pruneHook eviction callback to use INSTEAD OF the configured one
   */
  void set(
      const TKey& key,
      TValue&& value,
      bool promote = true,
      PruneHookCall pruneHook = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  void set(
      const TKey& key,
      const TValue& value,
      bool promote = true,
      PruneHookCall pruneHook = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
    requires kEligibleForHeterogeneousInsert<K>
  void set(
      const K& key,
      TValue&& value,
      bool promote = true,
      PruneHookCall pruneHook = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
    requires kEligibleForHeterogeneousInsert<K>
  void set(
      const K& key,
      const TValue& value,
      bool promote = true,
      PruneHookCall pruneHook = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Insert a new key-value pair in the dictionary if no element exists for key
   * @param key key to associate with value
   * @param value value to associate with the key
   * @param pruneHook eviction callback to use INSTEAD OF the configured one
   * @return a pair consisting of an iterator to the inserted element (or to the
   *     element that prevented the insertion) and a bool denoting whether the
   *     insertion took place.
   */
  std::pair<iterator, bool> insert(
      const TKey& key, TValue&& value, PruneHookCall pruneHook = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  std::pair<iterator, bool> insert(
      const TKey& key, const TValue& value, PruneHookCall pruneHook = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
    requires kEligibleForHeterogeneousInsert<K>
  std::pair<iterator, bool> insert(
      const K& key, TValue&& value, PruneHookCall pruneHook = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
    requires kEligibleForHeterogeneousInsert<K>
  std::pair<iterator, bool> insert(
      const K& key, const TValue& value, PruneHookCall pruneHook = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Emplace a new key-value pair in the dictionary if no element exists for
   * key, utilizing the configured prunehook
   * @param key key to associate with value
   * @param args args to construct TValue in place, to associate with the key
   * @return a pair consisting of an iterator to the inserted element (or to the
   *     element that prevented the insertion) and a bool denoting whether the
   *     insertion took place.
   */
  template <typename K, typename... Args>
  std::pair<iterator, bool> try_emplace(const K& key, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Emplace a new key-value pair in the dictionary if no element exists for key
   * @param key key to associate with value
   * @param args args to construct TValue in place, to associate with the key
   * @param pruneHook eviction callback to use INSTEAD OF the configured one
   * @return a pair consisting of an iterator to the inserted element (or to the
   *     element that prevented the insertion) and a bool denoting whether the
   *     insertion took place.
   */
  template <typename K, typename... Args>
  std::pair<iterator, bool> emplaceWithPruneHook(
      const K& key, Args&&... args, PruneHookCall pruneHook) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get the number of elements in the dictionary
   * @return the size of the dictionary
   */
  std::size_t size() const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Typical empty function
   * @return true if empty, false otherwise
   */
  bool empty() const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Remove all entries (as if all evicted)
   * @param pruneHook eviction callback to use INSTEAD OF the configured one
   */
  void clear(PruneHookCall pruneHook = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Set the prune hook, which is the function invoked on the key and value
   *     on each eviction. An operation will throw if the pruneHook throws.
   *     Note that this prune hook is not automatically called on entries
   *     explicitly erase()ed nor on remaining entries at destruction time.
   * @param pruneHook eviction callback to set as default, or nullptr to clear
   */
  void setPruneHook(PruneHookCall pruneHook) { __builtin_trap() /* STUB: not implemented */; }

  PruneHookCall getPruneHook() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Prune the minimum of pruneSize and size() from the back of the LRU.
   * Will throw if pruneHook throws.
   * @param pruneSize minimum number of elements to prune
   * @param pruneHook eviction callback to use INSTEAD OF the configured one
   */
  void prune(std::size_t pruneSize, PruneHookCall pruneHook = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  // Iterators and such
  iterator begin() [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return iterator(lru_.begin());
  }
  iterator end() [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return iterator(lru_.end());
  }
  const_iterator begin() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return const_iterator(lru_.begin());
  }
  const_iterator end() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return const_iterator(lru_.end());
  }

  const_iterator cbegin() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return const_iterator(lru_.cbegin());
  }
  const_iterator cend() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return const_iterator(lru_.cend());
  }

  reverse_iterator rbegin() [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return reverse_iterator(lru_.rbegin());
  }
  reverse_iterator rend() [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return reverse_iterator(lru_.rend());
  }

  const_reverse_iterator rbegin() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return const_reverse_iterator(lru_.rbegin());
  }
  const_reverse_iterator rend() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return const_reverse_iterator(lru_.rend());
  }

  const_reverse_iterator crbegin() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return const_reverse_iterator(lru_.crbegin());
  }
  const_reverse_iterator crend() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return const_reverse_iterator(lru_.crend());
  }

 private:
  struct Node
      : public boost::intrusive::list_base_hook<
            boost::intrusive::link_mode<boost::intrusive::safe_link>> {
    template <typename K>
    Node(const K& key, TValue&& value) : pr(key, std::move(value)) { __builtin_trap() /* STUB: not implemented */; }

    template <typename Key, typename... Args>
    explicit Node(std::piecewise_construct_t, Key&& k, Args&&... args)
        : pr(std::piecewise_construct,
             std::forward_as_tuple(std::forward<Key>(k)),
             std::forward_as_tuple(std::forward<Args>(args)...)) { __builtin_trap() /* STUB: not implemented */; }
    TPair pr;
  };
  using NodePtr = Node*;

  // NOTE: deriving from boost::intrusive::list is likely discouraged. This is
  // simply an alternative to an ugly explicit move operator for
  // EvictingCacheMap. Change to that if this derivation proves problematic.
  struct NodeList : public boost::intrusive::list<Node> {
    NodeList() { __builtin_trap() /* STUB: not implemented */; }
    NodeList& operator=(NodeList&& that) noexcept { __builtin_trap() /* STUB: not implemented */; }
    NodeList(NodeList&& that) noexcept { __builtin_trap() /* STUB: not implemented */; }
    ~NodeList() { __builtin_trap() /* STUB: not implemented */; }

   private:
    void clear_nodes() { __builtin_trap() /* STUB: not implemented */; }
  };

  struct KeyHasher : THash {
    static_assert(std::is_nothrow_copy_constructible_v<THash>);
    template <typename K>
    static inline constexpr bool nx =
        is_nothrow_invocable_v<THash const&, K const&>;

    using is_transparent = void;
    using folly_is_avalanching = IsAvalanchingHasher<THash, TKey>;

    using THash::THash;

    explicit KeyHasher(THash const& that) noexcept : THash(that) { __builtin_trap() /* STUB: not implemented */; }

    template <typename K>
    std::size_t operator()(const K& key) const noexcept(nx<K>) { __builtin_trap() /* STUB: not implemented */; }
    std::size_t operator()(const NodePtr& node) const noexcept(nx<TKey>) { __builtin_trap() /* STUB: not implemented */; }
  };

  struct KeyValueEqual : private TKeyEqual {
    static_assert(std::is_nothrow_copy_constructible_v<TKeyEqual>);
    template <typename L, typename R>
    static inline constexpr bool nx =
        is_nothrow_invocable_v<TKeyEqual const&, L const&, R const&>;

    using is_transparent = void;

    using TKeyEqual::TKeyEqual;

    explicit KeyValueEqual(TKeyEqual const& that) noexcept : TKeyEqual(that) { __builtin_trap() /* STUB: not implemented */; }

    template <typename K>
    bool operator()(const K& lhs, const NodePtr& rhs) const
        noexcept(nx<K, TKey>) { __builtin_trap() /* STUB: not implemented */; }
    template <typename K>
    bool operator()(const NodePtr& lhs, const K& rhs) const
        noexcept(nx<TKey, K>) { __builtin_trap() /* STUB: not implemented */; }
    bool operator()(const NodePtr& lhs, const NodePtr& rhs) const
        noexcept(nx<TKey, TKey>) { __builtin_trap() /* STUB: not implemented */; }
  };

  template <typename K>
  bool existsImpl(const K& key) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  TValue& getImpl(const K& key) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Self>
  using self_iterator_t =
      std::conditional_t<std::is_const<Self>::value, const_iterator, iterator>;

  template <typename Self, typename K>
  static auto findImpl(Self& self, const K& key) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Self, typename K>
  static auto& getWithoutPromotionImpl(Self& self, const K& key) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Self, typename K>
  static auto findWithoutPromotionImpl(Self& self, const K& key) { __builtin_trap() /* STUB: not implemented */; }

  typename NodeList::iterator eraseImpl(
      Node* ptr,
      typename NodeList::const_iterator base_iter,
      PruneHookCall eraseHook) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  bool eraseKeyImpl(const K& key, PruneHookCall eraseHook) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  void setImpl(
      const K& key, TValue&& value, bool promote, PruneHookCall pruneHook) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  auto insertImpl(const K& key, TValue&& value, PruneHookCall pruneHook) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  auto insertImpl(std::unique_ptr<Node> nodeOwner, PruneHookCall pruneHook) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  Node* findInIndex(const K& key) const { __builtin_trap() /* STUB: not implemented */; }

  // A zero clear size doesn't make sense. If you want to disable clearing, set
  // maxSize to 0.
  static std::size_t clampClearSize(std::size_t clearSize) { __builtin_trap() /* STUB: not implemented */; }

  PruneHookCall pruneHook_;
  KeyHasher keyHash_;
  KeyValueEqual keyEqual_;
  NodeMap index_;
  NodeList lru_;
  std::size_t maxSize_;
  std::size_t clearSize_;
};

} // namespace folly
