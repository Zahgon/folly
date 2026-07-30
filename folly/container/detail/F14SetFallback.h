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
#include <type_traits>
#include <unordered_set>

#include <folly/container/detail/F14Table.h>
#include <folly/container/detail/Util.h>

/**
 * This file is intended to be included only by F14Set.h. It contains fallback
 * implementations of F14Set types for platforms that do not support the
 * required SIMD instructions, based on std::unordered_set.
 */

#if !FOLLY_F14_VECTOR_INTRINSICS_AVAILABLE

namespace folly {

namespace f14 {
namespace detail {
template <typename KeyType, typename Hasher, typename KeyEqual, typename Alloc>
class F14BasicSet
    : public std::unordered_set<KeyType, Hasher, KeyEqual, Alloc> {
  using Super = std::unordered_set<KeyType, Hasher, KeyEqual, Alloc>;

 public:
  using typename Super::allocator_type;
  using typename Super::const_iterator;
  using typename Super::hasher;
  using typename Super::iterator;
  using typename Super::key_equal;
  using typename Super::key_type;
  using typename Super::pointer;
  using typename Super::size_type;
  using typename Super::value_type;

 private:
  template <typename K, typename T>
  using EnableHeterogeneousFind = std::enable_if_t<
      ::folly::detail::
          EligibleForHeterogeneousFind<key_type, hasher, key_equal, K>::value,
      T>;

  template <typename K, typename T>
  using EnableHeterogeneousInsert = std::enable_if_t<
      ::folly::detail::
          EligibleForHeterogeneousInsert<key_type, hasher, key_equal, K>::value,
      T>;

  template <typename K>
  using IsIter = Disjunction<
      std::is_same<iterator, remove_cvref_t<K>>,
      std::is_same<const_iterator, remove_cvref_t<K>>>;

  template <typename K, typename T>
  using EnableHeterogeneousErase = std::enable_if_t<
      ::folly::detail::EligibleForHeterogeneousFind<
          key_type,
          hasher,
          key_equal,
          std::conditional_t<IsIter<K>::value, key_type, K>>::value &&
          !IsIter<K>::value,
      T>;

 public:
  F14BasicSet() = default;

  using Super::Super;

  //// PUBLIC - Modifiers

  using Super::insert;

  template <typename K>
  EnableHeterogeneousInsert<K, std::pair<iterator, bool>> insert(K&& value) { __builtin_trap() /* STUB: not implemented */; }

  template <class InputIt>
  void insert(InputIt first, InputIt last) { __builtin_trap() /* STUB: not implemented */; }

 private:
  template <typename Arg>
  using UsableAsKey = ::folly::detail::
      EligibleForHeterogeneousFind<key_type, hasher, key_equal, Arg>;

 public:
  template <class... Args>
  std::pair<iterator, bool> emplace(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  template <class... Args>
  iterator emplace_hint(const_iterator /*hint*/, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  using Super::erase;

  template <typename K>
  EnableHeterogeneousErase<K, size_type> erase(K const& key) { __builtin_trap() /* STUB: not implemented */; }

  //// PUBLIC - Lookup

 private:
  // BottomKeyEqual must have same size, alignment, emptiness, and finality as
  // KeyEqual
  struct BottomKeyEqualEmpty {};
  template <size_t S, size_t A>
  struct BottomKeyEqualNonEmpty {
    alignas(A) char data[S];
  };
  using BottomKeyEqualBase = conditional_t<
      std::is_empty<KeyEqual>::value,
      BottomKeyEqualEmpty,
      BottomKeyEqualNonEmpty<sizeof(KeyEqual), alignof(KeyEqual)>>;
  template <bool IsFinal, typename K>
  struct BottomKeyEqualCond : BottomKeyEqualBase {
    [[noreturn]] bool operator()(K const&, K const&) const { __builtin_trap() /* STUB: not implemented */; }
  };
  template <typename K>
  struct BottomKeyEqualCond<true, K> final : BottomKeyEqualCond<false, K> {};
  template <typename K>
  using BottomKeyEqual = BottomKeyEqualCond<
      std::is_final<KeyEqual>::value || std::is_union<KeyEqual>::value,
      K>;
  using BottomTest = BottomKeyEqual<char>;
  static_assert(sizeof(BottomTest) == sizeof(KeyEqual), "mismatch size");
  static_assert(alignof(BottomTest) == alignof(KeyEqual), "mismatch align");
  static_assert(
      std::is_empty<BottomTest>::value == std::is_empty<KeyEqual>::value,
      "mismatch is-empty");
  static_assert(
      (std::is_final<BottomTest>::value || std::is_union<BottomTest>::value) ==
          (std::is_final<KeyEqual>::value || std::is_union<KeyEqual>::value),
      "mismatch is-final");

  template <typename Iter, typename LocalIter>
  static std::
      enable_if_t<std::is_constructible<Iter, LocalIter const&>::value, Iter>
      fromLocal(LocalIter const& src, int = 0) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Iter, typename LocalIter>
  static std::
      enable_if_t<!std::is_constructible<Iter, LocalIter const&>::value, Iter>
      fromLocal(LocalIter const& src) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Iter, typename Self, typename K>
  static Iter findImpl(Self& self, K const& key) { __builtin_trap() /* STUB: not implemented */; }

 public:
  using Super::count;

  template <typename K>
  EnableHeterogeneousFind<K, size_type> count(K const& key) const { __builtin_trap() /* STUB: not implemented */; }

  using Super::find;

  template <typename K>
  EnableHeterogeneousFind<K, iterator> find(K const& key) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  EnableHeterogeneousFind<K, const_iterator> find(K const& key) const { __builtin_trap() /* STUB: not implemented */; }

  bool contains(key_type const& key) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  EnableHeterogeneousFind<K, bool> contains(K const& key) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  template <typename Self, typename K>
  static auto equalRangeImpl(Self& self, K const& key) { __builtin_trap() /* STUB: not implemented */; }

 public:
  using Super::equal_range;

  template <typename K>
  EnableHeterogeneousFind<K, std::pair<iterator, iterator>> equal_range(
      K const& key) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  EnableHeterogeneousFind<K, std::pair<const_iterator, const_iterator>>
  equal_range(K const& key) const { __builtin_trap() /* STUB: not implemented */; }

  //// PUBLIC - F14 Extensions

 private:
  // converts const_iterator to iterator when they are different types
  // such as in libstdc++
  template <typename... Args>
  iterator citerToIter(const_iterator cit, Args&&...) { __builtin_trap() /* STUB: not implemented */; }

  // converts const_iterator to iterator when they are the same type
  // such as in libc++
  iterator citerToIter(iterator it) { __builtin_trap() /* STUB: not implemented */; }

 public:
  template <typename BeforeDestroy>
  iterator eraseInto(const_iterator pos, BeforeDestroy&& beforeDestroy) { __builtin_trap() /* STUB: not implemented */; }

  template <typename BeforeDestroy>
  iterator eraseInto(
      const_iterator first,
      const_iterator last,
      BeforeDestroy&& beforeDestroy) { __builtin_trap() /* STUB: not implemented */; }

 private:
  template <typename K, typename BeforeDestroy>
  size_type eraseIntoImpl(K const& key, BeforeDestroy& beforeDestroy) { __builtin_trap() /* STUB: not implemented */; }

 public:
  template <typename BeforeDestroy>
  size_type eraseInto(key_type const& key, BeforeDestroy&& beforeDestroy) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K, typename BeforeDestroy>
  EnableHeterogeneousErase<K, size_type> eraseInto(
      K const& key, BeforeDestroy&& beforeDestroy) { __builtin_trap() /* STUB: not implemented */; }

  bool containsEqualValue(value_type const& value) const { __builtin_trap() /* STUB: not implemented */; }

  // exact for libstdc++, approximate for others
  std::size_t getAllocatedMemorySize() const { __builtin_trap() /* STUB: not implemented */; }

  // exact for libstdc++, approximate for others
  template <typename V>
  void visitAllocationClasses(V&& visitor) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename V>
  void visitContiguousRanges(V&& visitor) const { __builtin_trap() /* STUB: not implemented */; }

  /// F14HashToken interface
  template <class... Args>
  std::pair<iterator, bool> emplace_token(F14HashToken const&, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  F14HashToken prehash(key_type const& /*key*/) const { __builtin_trap() /* STUB: not implemented */; }
  F14HashToken prehash(key_type const& /*key*/, std::size_t /*hash*/) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  EnableHeterogeneousFind<K, F14HashToken> prehash(K const& /*key*/) const { __builtin_trap() /* STUB: not implemented */; }
  template <typename K>
  EnableHeterogeneousFind<K, F14HashToken> prehash(
      K const& /*key*/, std::size_t /*hash*/) const { __builtin_trap() /* STUB: not implemented */; }

  void prefetch(F14HashToken const& /*token*/) const { __builtin_trap() /* STUB: not implemented */; }

  iterator find(F14HashToken const&, key_type const& key) { __builtin_trap() /* STUB: not implemented */; }

  const_iterator find(F14HashToken const&, key_type const& key) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  EnableHeterogeneousFind<K, iterator> find(F14HashToken const&, K const& key) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  EnableHeterogeneousFind<K, const_iterator> find(
      F14HashToken const&, K const& key) const { __builtin_trap() /* STUB: not implemented */; }

  bool contains(F14HashToken const&, key_type const& key) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename K>
  EnableHeterogeneousFind<K, bool> contains(
      F14HashToken const&, K const& key) const { __builtin_trap() /* STUB: not implemented */; }
};
} // namespace detail
} // namespace f14

template <typename Key, typename Hasher, typename KeyEqual, typename Alloc>
class F14NodeSet
    : public f14::detail::F14BasicSet<Key, Hasher, KeyEqual, Alloc> {
  using Super = f14::detail::F14BasicSet<Key, Hasher, KeyEqual, Alloc>;

 public:
  using typename Super::value_type;

  F14NodeSet() = default;

  using Super::Super;

  F14NodeSet& operator=(std::initializer_list<value_type> ilist) { __builtin_trap() /* STUB: not implemented */; }
};

template <typename Key, typename Hasher, typename KeyEqual, typename Alloc>
class F14ValueSet
    : public f14::detail::F14BasicSet<Key, Hasher, KeyEqual, Alloc> {
  using Super = f14::detail::F14BasicSet<Key, Hasher, KeyEqual, Alloc>;

 public:
  using typename Super::value_type;

  F14ValueSet() : Super() { __builtin_trap() /* STUB: not implemented */; }

  using Super::Super;

  F14ValueSet& operator=(std::initializer_list<value_type> ilist) { __builtin_trap() /* STUB: not implemented */; }
};

template <typename Key, typename Hasher, typename KeyEqual, typename Alloc>
class F14VectorSet
    : public f14::detail::F14BasicSet<Key, Hasher, KeyEqual, Alloc> {
  using Super = f14::detail::F14BasicSet<Key, Hasher, KeyEqual, Alloc>;

 public:
  using typename Super::value_type;

  F14VectorSet() = default;

  using Super::Super;

  F14VectorSet& operator=(std::initializer_list<value_type> ilist) { __builtin_trap() /* STUB: not implemented */; }
};

template <typename Key, typename Hasher, typename KeyEqual, typename Alloc>
class F14FastSet
    : public f14::detail::F14BasicSet<Key, Hasher, KeyEqual, Alloc> {
  using Super = f14::detail::F14BasicSet<Key, Hasher, KeyEqual, Alloc>;

 public:
  using typename Super::value_type;

  F14FastSet() = default;

  using Super::Super;

  F14FastSet& operator=(std::initializer_list<value_type> ilist) { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace folly

#endif // !if FOLLY_F14_VECTOR_INTRINSICS_AVAILABLE
