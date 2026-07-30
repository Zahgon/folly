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

#include <new>
#include <type_traits>
#include <folly/container/EvictingCacheMap.h>

namespace folly {

/**
 * A variant of EvictingCacheMap that assigns weights to entries and
 * evicts entries in LRU order to ensure the total weight of all entries
 * stays below some set maximum. ImplicitlyWeighted means this variant
 * derives the weights from the key-values using a chosen function. TWeightFn
 * must be a type implementing `size_t operator()(const TKey&, const Tvalue&)`
 *
 * Example usage: if TKey and TValue are std::string, the weight could be the
 * sum of the string sizes (already stored in the key and value) so that the
 * total weight approximates the total memory usage.
 *
 * Also consider WeightedEvictingCacheMap below, which tracks weights
 * explicitly, along with keys and values.
 *
 * TValue must be either movable or copyable. TKey must be copyable.
 *
 * IMPORTANT NOTES:
 * * Returned references, pointers, or iterators are potentially invalid
 * after any pruning operation (set, insert, etc. that might increase total
 * weight), or any set/insert on the same key (which are allowed to create a
 * new entry or modify an existing entry becoming obsolete).
 * * Operations are more restrictive than EvictingCacheMap to reduce the
 * risk of modifying a value in a way that changes its weight without proper
 * tracking. TValue can be a const type if appropriate.
 * * This is NOT a thread-safe structure.
 * * For simplicity, functions taking a key implicitly inherit type
 * constraints from EvictingCacheMap. (Must either match TKey or
 * EligibleForHeterogeneousFind/Insert.)
 *
 * This implementation has not been highly optimized and is a wrapper around
 * EvictingCacheMap.
 */
template <
    class TKey,
    class TValue,
    class TWeightFn,
    class THash = HeterogeneousAccessHash<TKey>,
    class TKeyEqual = HeterogeneousAccessEqualTo<TKey>>
class ImplicitlyWeightedEvictingCacheMap {
 private: // typedefs
  using ECM = EvictingCacheMap<TKey, TValue, THash, TKeyEqual>;

 public:
  using PruneHookCall = std::function<void(TKey, TValue&&)>;

  explicit ImplicitlyWeightedEvictingCacheMap(
      std::size_t maxTotalWeight,
      const TWeightFn& weightFn = TWeightFn(),
      const THash& keyHash = THash(),
      const TKeyEqual& keyEqual = TKeyEqual())
      : ecm_(/* no max size*/ 0, 1, keyHash, keyEqual),
        weightFn_(weightFn),
        maxTotalWeight_(maxTotalWeight),
        currentTotalWeight_(0) { __builtin_trap() /* STUB: not implemented */; }

  // Like EvictingCacheMap
  ImplicitlyWeightedEvictingCacheMap(
      const ImplicitlyWeightedEvictingCacheMap&) = delete;
  ImplicitlyWeightedEvictingCacheMap& operator=(
      const ImplicitlyWeightedEvictingCacheMap&) = delete;
  ImplicitlyWeightedEvictingCacheMap& operator=(
      ImplicitlyWeightedEvictingCacheMap&& that) { __builtin_trap() /* STUB: not implemented */; }
  ImplicitlyWeightedEvictingCacheMap(ImplicitlyWeightedEvictingCacheMap&& that)
      : ecm_(/* no max size*/ 0) { __builtin_trap() /* STUB: not implemented */; }

  ~ImplicitlyWeightedEvictingCacheMap() { __builtin_trap() /* STUB: not implemented */; }

  static constexpr std::size_t kApproximateEntryMemUsage =
      ECM::kApproximateEntryMemUsage;

  // iterators. NOTE: mutable iterators not included because of challenges and
  // confusion over writes affecting the implicit weights and whether entries
  // are promoted or potentially invalidated due to pruning.
  using const_iterator = typename ECM::const_iterator;
  using const_reverse_iterator = typename ECM::const_reverse_iterator;

  const_iterator begin() const { __builtin_trap() /* STUB: not implemented */; }
  const_iterator end() const { __builtin_trap() /* STUB: not implemented */; }

  const_reverse_iterator rbegin() const { __builtin_trap() /* STUB: not implemented */; }
  const_reverse_iterator rend() const { __builtin_trap() /* STUB: not implemented */; }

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
   * Returns total weight of all entries currently in the cache.
   */
  std::size_t getCurrentTotalWeight() const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Returns the maximum allowed total weight of all entries in
   * the cache.
   */
  std::size_t getMaxTotalWeight() const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Sets the maximum allowed total weight of all entries in
   * the cache, evicting entries as needed for the new limit.
   */
  void setMaxTotalWeight(std::size_t newMaxTotalWeight) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Check for existence of a specific key in the map.  This operation has
   *     no effect on LRU order.
   * @param key key to search for
   * @return true if exists, false otherwise
   */
  template <typename K>
  bool exists(const K& key) const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get the value associated with a specific key.  This function always
   * promotes a found value to the head of the LRU. The returned reference
   * is const and might be inavlidated by many subsequent operations. See
   * IMPORTANT NOTES above. See also replace().
   *
   * @param key key to search for
   * @return the value if it exists
   * @throw std::out_of_range exception of the key does not exist
   */
  template <typename K>
  const TValue& get(const K& key) { __builtin_trap() /* STUB: not implemented */; }

  // Same but without LRU promotion
  template <typename K>
  const TValue& getWithoutPromotion(const K& key) const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Set a key-value pair in the dictionary with a given weight. If its weight
   * is more than maxTotalWeight, the entry is inserted anyway and all other
   * entries are evicted, so that get() after set() always succeeds. The
   * structure can be temporarily over max weight until the next modification.
   * The new or modified entry is always inserted at or promoted to the head
   * of the LRU.
   *
   * @param key key to associate with value
   * @param value value to associate with the key
   */
  template <typename K>
  void set(const K& key, TValue&& value) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  void set(const K& key, const TValue& value) { __builtin_trap() /* STUB: not implemented */; }

  // TODO: insert() functions, which would refuse insert if new entry weight
  // exceeds max (or existing entry for key)
  // template <typename K>
  // std::pair<const_iterator, bool> insert(const K& key, TValue&& value) {}

  /**
   * Erases any entry with given key or iterator.
   *
   * @param key_or_it key to search for or iterator
   */
  template <typename KI>
  void erase(const KI& key_or_it) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get the iterator associated with a specific key.  This function always
   * promotes a found value to the head of the LRU. See IMPORTANT NOTES above
   * for why this only returns a const_iterator. See also replace().
   * @param key key to associate with value
   * @return the const_iterator of the object (a std::pair of const TKey,
   *     TValue) or end() if it does not exist
   */
  template <typename K>
  const_iterator find(const K& key) { __builtin_trap() /* STUB: not implemented */; }

  // Same but without LRU promotion
  template <typename K>
  const_iterator findWithoutPromotion(const K& key) const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Replace the value associated with an entry from a const_iterator, in a
   * safe way that tracks any modification to the weight. Entries are evicted
   * so that max total weight it not exceeded, except this function protects
   * the entry at the head of the LRU list from eviction. Thus, for find()
   * immediately followed by replace(), the modified entry is protected
   * against eviction even if exceeding max total weight (like set(), iterator
   * remains valid). The iterator also remains valid if the weight does not
   * increase. Otherwise, the iterator is potentially invalidated by eviction
   * during this operation.
   *
   * If TValue is a const type, this function is invalid.
   * @param it const_iterator for the entry to modify, which must come from
   * this cache map
   * @param value replacement value
   */
  void replace(const_iterator it, TValue&& value) { __builtin_trap() /* STUB: not implemented */; }

  void replace(const_iterator it, const TValue& value) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Clear the cache to an empty state.
   */
  void clear() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Set the prune hook, which is the function invoked on the key and value
   *     on each eviction. An operation will throw if the pruneHook throws.
   *     Note that this prune hook is not automatically called on entries
   *     explicitly erase()ed nor on remaining entries at destruction time.
   * @param pruneHook eviction callback to set as default, or nullptr to clear
   */
  void setPruneHook(PruneHookCall pruneHook) { __builtin_trap() /* STUB: not implemented */; }

 private: // fns
  void setupPruneHook() { __builtin_trap() /* STUB: not implemented */; }

  void entryWeightUpdated(
      std::size_t old_weight,
      std::size_t new_weight,
      bool protect_one = false) { __builtin_trap() /* STUB: not implemented */; }

  void pruneToMaxTotalWeight(bool protect_one = false) { __builtin_trap() /* STUB: not implemented */; }

  template <class _TKey, class _TValue, class _THash, class _TKeyEqual>
  friend class WeightedEvictingCacheMap;

 private: // data
  PruneHookCall pruneHook_;
  ECM ecm_;
  TWeightFn weightFn_;
  std::size_t maxTotalWeight_;
  std::size_t currentTotalWeight_;
};

/**
 * A variant of EvictingCacheMap that tracks weights for entries and
 * evicts entries in LRU order to ensure the total weight of all entries
 * stays below some set maximum. Weights are stored as a size_t with each
 * entry.
 *
 * Example usage: if TKey is std::string and TValue is some large, complex
 * object type, the weight could be the estimated memory size of the key
 * and complex object. Tracking the weight explicitly minimizes costly
 * recomputation of the estimated memory size. Thus, the total weight of all
 * entries approximates the total memory usage.
 *
 * TValue must be either movable or copyable. TKey must be copyable.
 *
 * IMPORTANT NOTES:
 * * Returned references, pointers, or iterators are potentially invalid
 * after any pruning operation (set, insert, etc. that might increase total
 * weight), or any set/insert on the same key (which are allowed to create a
 * new entry or modify an existing entry becoming obsolete).
 * * This is NOT a thread-safe structure.
 * * For simplicity, functions taking a key implicitly inherit type
 * constraints from EvictingCacheMap. (Must either match TKey or
 * EligibleForHeterogeneousFind/Insert.)
 *
 * This implementation has not been highly optimized.
 */
template <
    class TKey,
    class TValue,
    class THash = HeterogeneousAccessHash<TKey>,
    class TKeyEqual = HeterogeneousAccessEqualTo<TKey>>
class WeightedEvictingCacheMap {
 public: // types
  struct ValueAndWeight {
    /*implicit*/ ValueAndWeight(TValue&& _value, std::size_t _weight)
        : value(std::move(_value)), weight(_weight) { __builtin_trap() /* STUB: not implemented */; }
    // Value is mutable through non-const iterator
    TValue value;
    // Weight is not mutable to ensure proper tracking. See updateWeight().
    const std::size_t weight;
  };

 private: // types
  struct WeightFn {
    std::size_t operator()(const TKey& /*key*/, const ValueAndWeight& p) { __builtin_trap() /* STUB: not implemented */; }
  };
  using IWECM = ImplicitlyWeightedEvictingCacheMap<
      TKey,
      ValueAndWeight,
      WeightFn,
      THash,
      TKeyEqual>;

 public:
  using PruneHookCall = std::function<void(TKey, TValue&&, size_t)>;

  explicit WeightedEvictingCacheMap(
      std::size_t maxTotalWeight,
      const THash& keyHash = THash(),
      const TKeyEqual& keyEqual = TKeyEqual())
      : iwecm_(maxTotalWeight, WeightFn(), keyHash, keyEqual) { __builtin_trap() /* STUB: not implemented */; }

  // Like EvictingCacheMap
  WeightedEvictingCacheMap(const WeightedEvictingCacheMap&) = delete;
  WeightedEvictingCacheMap& operator=(const WeightedEvictingCacheMap&) = delete;
  WeightedEvictingCacheMap(WeightedEvictingCacheMap&&) = default;
  WeightedEvictingCacheMap& operator=(WeightedEvictingCacheMap&&) = default;

  static constexpr std::size_t kApproximateEntryMemUsage =
      IWECM::kApproximateEntryMemUsage;

  // iterators that dereference to ValueAndWeight
  using iterator = typename IWECM::ECM::iterator;
  using reverse_iterator = typename IWECM::ECM::reverse_iterator;
  using const_iterator = typename IWECM::const_iterator;
  using const_reverse_iterator = typename IWECM::const_reverse_iterator;

  iterator begin() { __builtin_trap() /* STUB: not implemented */; }
  iterator end() { __builtin_trap() /* STUB: not implemented */; }

  const_iterator begin() const { __builtin_trap() /* STUB: not implemented */; }
  const_iterator end() const { __builtin_trap() /* STUB: not implemented */; }

  const_iterator cbegin() const { __builtin_trap() /* STUB: not implemented */; }
  const_iterator cend() const { __builtin_trap() /* STUB: not implemented */; }

  reverse_iterator rbegin() { __builtin_trap() /* STUB: not implemented */; }
  reverse_iterator rend() { __builtin_trap() /* STUB: not implemented */; }

  const_reverse_iterator rbegin() const { __builtin_trap() /* STUB: not implemented */; }
  const_reverse_iterator rend() const { __builtin_trap() /* STUB: not implemented */; }

  const_reverse_iterator crbegin() const { __builtin_trap() /* STUB: not implemented */; }
  const_reverse_iterator crend() const { __builtin_trap() /* STUB: not implemented */; }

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
   * Returns total weight of all entries currently in the cache.
   */
  std::size_t getCurrentTotalWeight() const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Returns the maximum allowed total weight of all entries in
   * the cache.
   */
  std::size_t getMaxTotalWeight() const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Sets the maximum allowed total weight of all entries in
   * the cache, evicting entries as needed for the new limit.
   */
  void setMaxTotalWeight(std::size_t newMaxTotalWeight) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Check for existence of a specific key in the map.  This operation has
   *     no effect on LRU order.
   * @param key key to search for
   * @return true if exists, false otherwise
   */
  template <typename K>
  bool exists(const K& key) const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get the value associated with a specific key.  This function always
   * promotes a found value to the head of the LRU. The TValue can be
   * modified in place through the reference, keeping in mind the reference
   * can easily be invalidated (IMPORTANT NOTES above).
   * @param key key to search for
   * @return the value if it exists
   * @throw std::out_of_range exception of the key does not exist
   */
  template <typename K>
  TValue& get(const K& key) { __builtin_trap() /* STUB: not implemented */; }
  // Same but without LRU promotion
  template <typename K>
  TValue& getWithoutPromotion(const K& key) { __builtin_trap() /* STUB: not implemented */; }
  template <typename K>
  const TValue& getWithoutPromotion(const K& key) const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Set a key-value pair in the dictionary with a given weight. If its weight
   * is more than maxTotalWeight, the entry is inserted anyway and all other
   * entries are evicted, so that get() after set() always succeeds. The
   * structure can be temporarily over max weight until the next modification.
   * The new or modified entry is always inserted at or promoted to the head
   * of the LRU.
   *
   * @param key key to associate with value
   * @param value value to associate with the key
   * @param weight weight to associate with the key-value entry
   */
  template <typename K>
  void set(const K& key, TValue&& value, std::size_t weight) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  void set(const K& key, const TValue& value, std::size_t weight) { __builtin_trap() /* STUB: not implemented */; }

  // TODO: insert() functions, which would refuse insert if new entry weight
  // exceeds max (or existing entry for key)
  // template <typename K>
  // std::pair<const_iterator, bool> insert(const K& key, TValue&& value) {}

  /**
   * Erases any entry with given key or iterator.
   *
   * @param key_or_it key to search for or iterator
   */
  template <typename KI>
  void erase(const KI& key_or_it) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get the iterator associated with a specific key. This function always
   * promotes a found value to the head of the LRU. Although values can be
   * modified through iterators, weights are const. See updateWeight().
   * @param key key to associate with value
   * @return the iterator of std::pair<const TKey, ValueAndWeight>, or
   *     end() if it does not exist
   */
  template <typename K>
  iterator find(const K& key) { __builtin_trap() /* STUB: not implemented */; }

  // Same but without LRU promotion
  template <typename K>
  iterator findWithoutPromotion(const K& key) { __builtin_trap() /* STUB: not implemented */; }
  template <typename K>
  const_iterator findWithoutPromotion(const K& key) const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Overwrite the weight associated with a specific entry. As usual, entries
   * are evicted so that max total weight it not exceeded, except this
   * function protects the entry at the head of the LRU list from eviction.
   * Thus, for find() immediately followed by updateWeight(), the modified
   * entry is protected against eviction even if exceeding max total weight
   * (like set(), iterator remains valid). The iterator also remains valid if
   * the weight does not increase. Otherwise, the iterator is potentially
   * invalidated by eviction during this operation.
   *
   * @param it iterator for the entry to modify, which must come from
   * this cache map
   * @param new_weight the updated weight to assign
   */
  void updateWeight(const_iterator it, std::size_t new_weight) { __builtin_trap() /* STUB: not implemented */; }
  void updateWeight(iterator it, std::size_t new_weight) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Clear the cache to an empty state.
   */
  void clear() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Set the prune hook, which is the function invoked on the key and value
   *     on each eviction. An operation will throw if the pruneHook throws.
   *     Note that this prune hook is not automatically called on entries
   *     explicitly erase()ed nor on remaining entries at destruction time.
   * @param pruneHook eviction callback to set as default, or nullptr to clear
   */
  void setPruneHook(PruneHookCall pruneHook) { __builtin_trap() /* STUB: not implemented */; }

 private:
  // Like IWECM::replace
  template <typename It>
  void updateWeightImpl(It it, std::size_t new_weight) { __builtin_trap() /* STUB: not implemented */; }

  PruneHookCall pruneHook_;
  IWECM iwecm_;
};

} // namespace folly
