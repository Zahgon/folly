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
#include <unordered_map>

#include <folly/Optional.h>
#include <folly/lang/Assume.h>

#include <folly/container/detail/F14Table.h>
#include <folly/container/detail/Util.h>

/**
 * This file is intended to be included only by F14Map.h. It contains fallback
 * implementations of F14Map types for platforms that do not support the
 * required SIMD instructions, based on std::unordered_map.
 */

#if !FOLLY_F14_VECTOR_INTRINSICS_AVAILABLE

namespace folly {

namespace f14 {
namespace detail {
template <typename K, typename M, typename H, typename E, typename A>
class F14BasicMap : public std::unordered_map<K, M, H, E, A> {
  using Super = std::unordered_map<K, M, H, E, A>;

  template <typename K2, typename T>
  using EnableHeterogeneousFind = std::enable_if_t<
      ::folly::detail::EligibleForHeterogeneousFind<K, H, E, K2>::value,
      T>;

  template <typename K2, typename T>
  using EnableHeterogeneousInsert = std::enable_if_t<
      ::folly::detail::EligibleForHeterogeneousInsert<K, H, E, K2>::value,
      T>;

  template <typename K2>
  using IsIter = Disjunction<
      std::is_same<typename Super::iterator, remove_cvref_t<K2>>,
      std::is_same<typename Super::const_iterator, remove_cvref_t<K2>>>;

  template <typename K2, typename T>
  using EnableHeterogeneousErase = std::enable_if_t<
      ::folly::detail::EligibleForHeterogeneousFind<
          K,
          H,
          E,
          std::conditional_t<IsIter<K2>::value, K, K2>>::value &&
          !IsIter<K2>::value,
      T>;

 public:
  using typename Super::const_iterator;
  using typename Super::hasher;
  using typename Super::iterator;
  using typename Super::key_equal;
  using typename Super::key_type;
  using typename Super::mapped_type;
  using typename Super::pointer;
  using typename Super::size_type;
  using typename Super::value_type;

  F14BasicMap() = default;

  using Super::Super;

  //// PUBLIC - Modifiers

  std::pair<iterator, bool> insert(value_type const& value) { __builtin_trap() /* STUB: not implemented */; }

  template <typename P>
  std::enable_if_t<
      std::is_constructible<value_type, P&&>::value,
      std::pair<iterator, bool>>
  insert(P&& value) { __builtin_trap() /* STUB: not implemented */; }

  // TODO(T31574848): Work around libstdc++ versions (e.g., GCC < 6) with no
  // implementation of N4387 ("perfect initialization" for pairs and tuples).
  template <typename U1, typename U2>
  std::enable_if_t<
      std::is_constructible<key_type, U1 const&>::value &&
          std::is_constructible<mapped_type, U2 const&>::value,
      std::pair<iterator, bool>>
  insert(std::pair<U1, U2> const& value) { __builtin_trap() /* STUB: not implemented */; }

  // TODO(T31574848)
  template <typename U1, typename U2>
  std::enable_if_t<
      std::is_constructible<key_type, U1&&>::value &&
          std::is_constructible<mapped_type, U2&&>::value,
      std::pair<iterator, bool>>
  insert(std::pair<U1, U2>&& value) { __builtin_trap() /* STUB: not implemented */; }

  std::pair<iterator, bool> insert(value_type&& value) { __builtin_trap() /* STUB: not implemented */; }

  iterator insert(const_iterator /*hint*/, value_type const& value) { __builtin_trap() /* STUB: not implemented */; }

  template <typename P>
  std::enable_if_t<std::is_constructible<value_type, P&&>::value, iterator>
  insert(const_iterator /*hint*/, P&& value) { __builtin_trap() /* STUB: not implemented */; }

  iterator insert(const_iterator /*hint*/, value_type&& value) { __builtin_trap() /* STUB: not implemented */; }

  template <class... Args>
  iterator emplace_hint(const_iterator /*hint*/, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  template <class InputIt>
  void insert(InputIt first, InputIt last) { __builtin_trap() /* STUB: not implemented */; }

  void insert(std::initializer_list<value_type> ilist) { __builtin_trap() /* STUB: not implemented */; }

  template <typename M2>
  std::pair<iterator, bool> insert_or_assign(key_type const& key, M2&& obj) { __builtin_trap() /* STUB: not implemented */; }

  template <typename M2>
  std::pair<iterator, bool> insert_or_assign(key_type&& key, M2&& obj) { __builtin_trap() /* STUB: not implemented */; }

  template <typename M2>
  iterator insert_or_assign(
      const_iterator /*hint*/, key_type const& key, M2&& obj) { __builtin_trap() /* STUB: not implemented */; }

  template <typename M2>
  iterator insert_or_assign(const_iterator /*hint*/, key_type&& key, M2&& obj) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K2, typename M2>
  EnableHeterogeneousInsert<K2, std::pair<iterator, bool>> insert_or_assign(
      K2&& key, M2&& obj) { __builtin_trap() /* STUB: not implemented */; }

 private:
  template <typename Arg>
  using UsableAsKey = ::folly::detail::
      EligibleForHeterogeneousFind<key_type, hasher, key_equal, Arg>;

 public:
  template <typename... Args>
  std::pair<iterator, bool> emplace(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Args>
  std::pair<iterator, bool> try_emplace(key_type const& key, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Args>
  std::pair<iterator, bool> try_emplace(key_type&& key, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Args>
  iterator try_emplace(
      const_iterator /*hint*/, key_type const& key, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Args>
  iterator try_emplace(
      const_iterator /*hint*/, key_type&& key, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K2, typename... Args>
  EnableHeterogeneousInsert<K2, std::pair<iterator, bool>> try_emplace(
      K2&& key, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  using Super::erase;

  template <typename K2>
  EnableHeterogeneousErase<K2, size_type> erase(K2 const& key) { __builtin_trap() /* STUB: not implemented */; }

  //// PUBLIC - Lookup

 private:
  template <typename K2>
  struct BottomKeyEqual {
    [[noreturn]] bool operator()(K2 const&, K2 const&) const { __builtin_trap() /* STUB: not implemented */; }
  };

  template <typename Self, typename K2>
  static auto findLocal(Self& self, K2 const& key)
      -> folly::Optional<decltype(self.begin(0))> { __builtin_trap() /* STUB: not implemented */; }

  template <typename Self, typename K2>
  static auto& atImpl(Self& self, K2 const& key) { __builtin_trap() /* STUB: not implemented */; }

 public:
  mapped_type& at(key_type const& key) { __builtin_trap() /* STUB: not implemented */; }

  mapped_type const& at(key_type const& key) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename K2>
  EnableHeterogeneousFind<K2, mapped_type&> at(K2 const& key) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K2>
  EnableHeterogeneousFind<K2, mapped_type const&> at(K2 const& key) const { __builtin_trap() /* STUB: not implemented */; }

  using Super::operator[];

  template <typename K2>
  EnableHeterogeneousInsert<K2, mapped_type&> operator[](K2&& key) { __builtin_trap() /* STUB: not implemented */; }

  size_type count(key_type const& key) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename K2>
  EnableHeterogeneousFind<K2, size_type> count(K2 const& key) const { __builtin_trap() /* STUB: not implemented */; }

  bool contains(key_type const& key) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename K2>
  EnableHeterogeneousFind<K2, bool> contains(K2 const& key) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  template <typename Iter, typename LocalIter>
  static std::
      enable_if_t<std::is_constructible<Iter, LocalIter const&>::value, Iter>
      fromLocal(LocalIter const& src, int = 0) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Iter, typename LocalIter>
  static std::
      enable_if_t<!std::is_constructible<Iter, LocalIter const&>::value, Iter>
      fromLocal(LocalIter const& src) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Iter, typename Self, typename K2>
  static Iter findImpl(Self& self, K2 const& key) { __builtin_trap() /* STUB: not implemented */; }

 public:
  iterator find(key_type const& key) { __builtin_trap() /* STUB: not implemented */; }

  const_iterator find(key_type const& key) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename K2>
  EnableHeterogeneousFind<K2, iterator> find(K2 const& key) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K2>
  EnableHeterogeneousFind<K2, const_iterator> find(K2 const& key) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  template <typename Self, typename K2>
  static auto equalRangeImpl(Self& self, K2 const& key) { __builtin_trap() /* STUB: not implemented */; }

 public:
  using Super::equal_range;

  template <typename K2>
  EnableHeterogeneousFind<K2, std::pair<iterator, iterator>> equal_range(
      K2 const& key) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K2>
  EnableHeterogeneousFind<K2, std::pair<const_iterator, const_iterator>>
  equal_range(K2 const& key) const { __builtin_trap() /* STUB: not implemented */; }

  //// PUBLIC - F14 Extensions

  template <typename BeforeDestroy>
  iterator eraseInto(const_iterator pos, BeforeDestroy&& beforeDestroy) { __builtin_trap() /* STUB: not implemented */; }

  template <typename BeforeDestroy>
  iterator eraseInto(iterator pos, BeforeDestroy&& beforeDestroy) { __builtin_trap() /* STUB: not implemented */; }

  template <typename BeforeDestroy>
  iterator eraseInto(
      const_iterator first,
      const_iterator last,
      BeforeDestroy&& beforeDestroy) { __builtin_trap() /* STUB: not implemented */; }

 private:
  template <typename K2, typename BeforeDestroy>
  size_type eraseIntoImpl(K2 const& key, BeforeDestroy& beforeDestroy) { __builtin_trap() /* STUB: not implemented */; }

 public:
  template <typename BeforeDestroy>
  size_type eraseInto(key_type const& key, BeforeDestroy&& beforeDestroy) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K2, typename BeforeDestroy>
  EnableHeterogeneousErase<K2, size_type> eraseInto(
      K2 const& key, BeforeDestroy&& beforeDestroy) { __builtin_trap() /* STUB: not implemented */; }

  bool containsEqualValue(value_type const& value) const { __builtin_trap() /* STUB: not implemented */; }

  // exact for libstdc++, approximate for others
  std::size_t getAllocatedMemorySize() const { __builtin_trap() /* STUB: not implemented */; }

  // exact for libstdc++, approximate for others
  template <typename V>
  void visitAllocationClasses(V&& visitor) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename V>
  void visitContiguousRanges(V&& visitor) const { __builtin_trap() /* STUB: not implemented */; }

  /// F14HashToken interface
  template <typename V>
  std::pair<iterator, bool> insert_or_assign(
      F14HashToken const&, key_type const& key, V&& obj) { __builtin_trap() /* STUB: not implemented */; }

  template <typename V>
  std::pair<iterator, bool> insert_or_assign(
      F14HashToken const&, key_type&& key, V&& obj) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K2, typename V>
  EnableHeterogeneousInsert<K2, std::pair<iterator, bool>> insert_or_assign(
      F14HashToken const&, K2&& key, V&& obj) { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Args>
  std::pair<iterator, bool> try_emplace_token(
      F14HashToken const&, key_type const& key, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Args>
  std::pair<iterator, bool> try_emplace_token(
      F14HashToken const&, key_type&& key, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K2, typename... Args>
  EnableHeterogeneousInsert<K2, std::pair<iterator, bool>> try_emplace_token(
      F14HashToken const&, K2&& key, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  F14HashToken prehash(key_type const&) const { __builtin_trap() /* STUB: not implemented */; }
  F14HashToken prehash(key_type const&, std::size_t) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename K2>
  EnableHeterogeneousFind<K2, F14HashToken> prehash(K2 const&) const { __builtin_trap() /* STUB: not implemented */; }
  template <typename K2>
  EnableHeterogeneousFind<K2, F14HashToken> prehash(
      K2 const&, std::size_t) const { __builtin_trap() /* STUB: not implemented */; }

  void prefetch(F14HashToken const&) const { __builtin_trap() /* STUB: not implemented */; }

  iterator find(F14HashToken const&, key_type const& key) { __builtin_trap() /* STUB: not implemented */; }

  const_iterator find(F14HashToken const&, key_type const& key) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename K2>
  EnableHeterogeneousFind<K2, iterator> find(
      F14HashToken const&, K2 const& key) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K2>
  EnableHeterogeneousFind<K2, const_iterator> find(
      F14HashToken const&, K2 const& key) const { __builtin_trap() /* STUB: not implemented */; }

  bool contains(F14HashToken const&, key_type const& key) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename K2>
  EnableHeterogeneousFind<K2, bool> contains(
      F14HashToken const&, K2 const& key) const { __builtin_trap() /* STUB: not implemented */; }
};
} // namespace detail
} // namespace f14

template <
    typename Key,
    typename Mapped,
    typename Hasher,
    typename KeyEqual,
    typename Alloc>
class F14ValueMap
    : public f14::detail::F14BasicMap<Key, Mapped, Hasher, KeyEqual, Alloc> {
  using Super = f14::detail::F14BasicMap<Key, Mapped, Hasher, KeyEqual, Alloc>;

 public:
  using typename Super::value_type;

  F14ValueMap() = default;

  using Super::Super;

  F14ValueMap& operator=(std::initializer_list<value_type> ilist) { __builtin_trap() /* STUB: not implemented */; }
};

template <
    typename Key,
    typename Mapped,
    typename Hasher,
    typename KeyEqual,
    typename Alloc>
class F14NodeMap
    : public f14::detail::F14BasicMap<Key, Mapped, Hasher, KeyEqual, Alloc> {
  using Super = f14::detail::F14BasicMap<Key, Mapped, Hasher, KeyEqual, Alloc>;

 public:
  using typename Super::value_type;

  F14NodeMap() = default;

  using Super::Super;

  F14NodeMap& operator=(std::initializer_list<value_type> ilist) { __builtin_trap() /* STUB: not implemented */; }
};

template <
    typename Key,
    typename Mapped,
    typename Hasher,
    typename KeyEqual,
    typename Alloc>
class F14VectorMap
    : public f14::detail::F14BasicMap<Key, Mapped, Hasher, KeyEqual, Alloc> {
  using Super = f14::detail::F14BasicMap<Key, Mapped, Hasher, KeyEqual, Alloc>;

 public:
  using typename Super::const_iterator;
  using typename Super::iterator;
  using typename Super::value_type;

  F14VectorMap() = default;

  using Super::Super;

  F14VectorMap& operator=(std::initializer_list<value_type> ilist) { __builtin_trap() /* STUB: not implemented */; }
};

template <
    typename Key,
    typename Mapped,
    typename Hasher,
    typename KeyEqual,
    typename Alloc>
class F14FastMap
    : public f14::detail::F14BasicMap<Key, Mapped, Hasher, KeyEqual, Alloc> {
  using Super = f14::detail::F14BasicMap<Key, Mapped, Hasher, KeyEqual, Alloc>;

 public:
  using typename Super::value_type;

  F14FastMap() = default;

  using Super::Super;

  F14FastMap& operator=(std::initializer_list<value_type> ilist) { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace folly

#endif // !if FOLLY_F14_VECTOR_INTRINSICS_AVAILABLE
