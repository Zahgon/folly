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

/**
 * MapUtil provides convenience functions to get a value from a map.
 *
 * @refcode folly/docs/examples/folly/MapUtil.cpp
 * @file MapUtil.h
 */

#pragma once

#include <tuple>

#include <fmt/format.h>

#include <folly/CppAttributes.h>
#include <folly/Optional.h>
#include <folly/Range.h>
#include <folly/functional/Invoke.h>

namespace folly {

/**
 * Given a map and a key, return the value corresponding to the key in the map,
 * or a given default value if the key doesn't exist in the map.
 */
template <typename Map, typename Key = typename Map::key_type>
typename Map::mapped_type get_default(const Map& map, const Key& key) { __builtin_trap() /* STUB: not implemented */; }
template <
    class Map,
    typename Key = typename Map::key_type,
    typename Value = typename Map::mapped_type,
    typename std::enable_if<!is_invocable_v<Value>>::type* = nullptr>
typename Map::mapped_type get_default(
    const Map& map, const Key& key, Value&& dflt) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Give a map and a key, return the value corresponding to the key in the map,
 * or a given default value if the key doesn't exist in the map.
 */
template <
    class Map,
    typename Key = typename Map::key_type,
    typename Func,
    typename = typename std::enable_if<
        is_invocable_r_v<typename Map::mapped_type, Func>>::type>
typename Map::mapped_type get_default(
    const Map& map, const Key& key, Func&& dflt) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Given a map and a key, return the value corresponding to the key in the map,
 * or throw an exception of the specified type.
 */
template <
    class E = std::out_of_range,
    class Map,
    typename Key = typename Map::key_type>
const typename Map::mapped_type& get_or_throw(
    Map&& map,
    const Key& key,
    const StringPiece& exceptionStrPrefix = StringPiece())
  requires(!std::is_lvalue_reference_v<Map>)
= delete; // disallow on temporary map to prevent dangling reference

template <
    class E = std::out_of_range,
    class Map,
    typename Key = typename Map::key_type>
const typename Map::mapped_type& get_or_throw(
    const Map& map,
    const Key& key,
    const StringPiece& exceptionStrPrefix = StringPiece()) { __builtin_trap() /* STUB: not implemented */; }

template <
    class E = std::out_of_range,
    class Map,
    typename Key = typename Map::key_type>
typename Map::mapped_type& get_or_throw(
    Map& map,
    const Key& key,
    const StringPiece& exceptionStrPrefix = StringPiece()) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Given a map and a key, return a Optional<V> if the key exists and None if the
 * key does not exist in the map.
 */
template <
    template <typename> class Optional = folly::Optional,
    class Map,
    typename Key = typename Map::key_type>
Optional<typename Map::mapped_type> get_optional(
    const Map& map, const Key& key) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Given a map and a key, return a OptionalValue if the key exists and None if
 * the key does not exist in the map.
 */
template <class OptionalValue, class Map, typename Key = typename Map::key_type>
OptionalValue get_optional(const Map& map, const Key& key) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Given a map and a key, return a reference to the value corresponding to the
 * key in the map, or the given default reference if the key doesn't exist in
 * the map.
 */
template <class Map, typename Key = typename Map::key_type>
const typename Map::mapped_type& get_ref_default(
    Map&& map, const Key& key, const typename Map::mapped_type& dflt)
  requires(!std::is_lvalue_reference_v<Map>)
= delete; // disallow on temporary map to prevent dangling reference

template <class Map, typename Key = typename Map::key_type>
const typename Map::mapped_type& get_ref_default(
    const Map& map [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]],
    const Key& key,
    const typename Map::mapped_type& dflt [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]]) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Passing a temporary default value returns a dangling reference when it is
 * returned. Lifetime extension is broken by the indirection.
 * The caller must ensure that the default value outlives the reference returned
 * by get_ref_default().
 */
template <class Map, typename Key = typename Map::key_type>
const typename Map::mapped_type& get_ref_default(
    const Map& map, const Key& key, typename Map::mapped_type&& dflt) = delete;

template <class Map, typename Key = typename Map::key_type>
const typename Map::mapped_type& get_ref_default(
    const Map& map, const Key& key, const typename Map::mapped_type&& dflt) =
    delete;

/**
 * Given a map and a key, return a reference to the value corresponding to the
 * key in the map, or the given default reference if the key doesn't exist in
 * the map.
 */
template <
    class Map,
    typename Key = typename Map::key_type,
    typename Func,
    typename = typename std::enable_if<
        is_invocable_r_v<const typename Map::mapped_type&, Func>>::type,
    typename = typename std::enable_if<
        std::is_reference<invoke_result_t<Func>>::value>::type>
const typename Map::mapped_type& get_ref_default(
    Map&& map, const Key& key, Func&& dflt)
  requires(!std::is_lvalue_reference_v<Map>)
= delete; // disallow on temporary map to prevent dangling reference

template <
    class Map,
    typename Key = typename Map::key_type,
    typename Func,
    typename = typename std::enable_if<
        is_invocable_r_v<const typename Map::mapped_type&, Func>>::type,
    typename = typename std::enable_if<
        std::is_reference<invoke_result_t<Func>>::value>::type>
const typename Map::mapped_type& get_ref_default(
    const Map& map [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]],
    const Key& key,
    Func&& dflt) { __builtin_trap() /* STUB: not implemented */; }

/**
 * @brief Given a map and a key, return a pointer to the value corresponding to
 * the key in the map, or nullptr if the key doesn't exist in the map.
 */
template <class Map, typename Key = typename Map::key_type>
auto get_ptr(Map&& map, const Key& key)
  requires(!std::is_lvalue_reference_v<Map>)
= delete; // disallow on temporary map to prevent dangling pointer

template <class Map, typename Key = typename Map::key_type>
auto get_ptr(
    const Map& map [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]], const Key& key) { __builtin_trap() /* STUB: not implemented */; }
template <class Map, typename Key = typename Map::key_type>
const typename Map::mapped_type* FOLLY_NULLABLE get_ptr(
    const Map* FOLLY_NULLABLE map [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]],
    const Key& key) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Non-const overload of the above.
 */
template <class Map, typename Key = typename Map::key_type>
auto get_ptr(Map& map [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]], const Key& key) { __builtin_trap() /* STUB: not implemented */; }

template <class Map, typename Key = typename Map::key_type>
typename Map::mapped_type* FOLLY_NULLABLE get_ptr(
    Map* FOLLY_NULLABLE map [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]],
    const Key& key) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Same as `get_ptr` but for `find` variants that search for two keys at once.
 */
template <class Map, typename Key = typename Map::key_type>
std::pair<const typename Map::mapped_type*, const typename Map::mapped_type*>
get_ptr2(Map&& map, const Key& key0, const Key& key1)
  requires(!std::is_lvalue_reference_v<Map>)
= delete; // disallow on temporary map to prevent dangling pointer

template <class Map, typename Key = typename Map::key_type>
std::pair<const typename Map::mapped_type*, const typename Map::mapped_type*>
get_ptr2(const Map& map, const Key& key0, const Key& key1) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Same as `get_ptr` but for `find` variants that search for two keys at once.
 */
template <class Map, typename Key = typename Map::key_type>
std::pair<typename Map::mapped_type*, typename Map::mapped_type*> get_ptr2(
    Map& map, const Key& key0, const Key& key1) { __builtin_trap() /* STUB: not implemented */; }

// TODO: Remove the return type computations when clang 3.5 and gcc 5.1 are
// the minimum supported versions.
namespace detail {
template <
    class T,
    size_t pathLength,
    class = typename std::enable_if<(pathLength > 0)>::type>
struct NestedMapType {
  using type =
      typename NestedMapType<std::remove_pointer_t<T>, pathLength - 1>::type::
          mapped_type;
};

template <class T>
struct NestedMapType<T, 1> {
  using type = typename T::mapped_type;
};

template <typename... KeysDefault>
struct DefaultType;

template <typename Default>
struct DefaultType<Default> {
  using type = Default;
};

template <typename Key, typename... KeysDefault>
struct DefaultType<Key, KeysDefault...> {
  using type = typename DefaultType<KeysDefault...>::type;
};

template <class... KeysDefault>
auto extract_default(const KeysDefault&... keysDefault) ->
    typename DefaultType<KeysDefault...>::type const& { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail

/**
 * Given a map of maps and a path of keys, return a Optional<V> if the nested
 * key exists and None if the nested keys does not exist in the map.
 */
template <
    template <typename> class Optional = folly::Optional,
    class Map,
    class Key1,
    class Key2,
    class... Keys>
auto get_optional(
    const Map& map, const Key1& key1, const Key2& key2, const Keys&... keys)
    -> Optional<
        typename detail::NestedMapType<Map, 2 + sizeof...(Keys)>::type> { __builtin_trap() /* STUB: not implemented */; }

/**
 * Given a map of maps and a path of keys, return a pointer to the nested value,
 * or nullptr if the key doesn't exist in the map.
 */
template <class Map, class Key1, class Key2, class... Keys>
auto get_ptr(Map&& map, const Key1& key1, const Key2& key2, const Keys&... keys)
  requires(!std::is_lvalue_reference_v<Map>)
= delete; // disallow on temporary map to prevent dangling pointer

template <class Map, class Key1, class Key2, class... Keys>
auto get_ptr(
    const Map& map [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]],
    const Key1& key1,
    const Key2& key2,
    const Keys&... keys) ->
    typename detail::NestedMapType<Map, 2 + sizeof...(Keys)>::type
    const* FOLLY_NULLABLE { __builtin_trap() /* STUB: not implemented */; }

template <class Map, class Key1, class Key2, class... Keys>
auto get_ptr(
    const Map* FOLLY_NULLABLE map [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]],
    const Key1& key1,
    const Key2& key2,
    const Keys&... keys) ->
    typename detail::NestedMapType<Map, 2 + sizeof...(Keys)>::type
    const* FOLLY_NULLABLE { __builtin_trap() /* STUB: not implemented */; }

template <class Map, class Key1, class Key2, class... Keys>
auto get_ptr(
    Map& map [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]],
    const Key1& key1,
    const Key2& key2,
    const Keys&... keys) -> typename detail::
    NestedMapType<Map, 2 + sizeof...(Keys)>::type* FOLLY_NULLABLE { __builtin_trap() /* STUB: not implemented */; }

template <class Map, class Key1, class Key2, class... Keys>
auto get_ptr(
    Map* FOLLY_NULLABLE map [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]],
    const Key1& key1,
    const Key2& key2,
    const Keys&... keys) -> typename detail::
    NestedMapType<Map, 2 + sizeof...(Keys)>::type* FOLLY_NULLABLE { __builtin_trap() /* STUB: not implemented */; }

/**
 * Given a map and a path of keys, return the value corresponding to the nested
 * value, or a given default value if the path doesn't exist in the map.
 * The default value is the last parameter, and is copied when returned.
 */
template <
    class Map,
    class Key1,
    class Key2,
    class... KeysDefault,
    typename = typename std::enable_if<sizeof...(KeysDefault) != 0>::type>
auto get_default(
    const Map& map,
    const Key1& key1,
    const Key2& key2,
    const KeysDefault&... keysDefault) ->
    typename detail::NestedMapType<Map, 1 + sizeof...(KeysDefault)>::type { __builtin_trap() /* STUB: not implemented */; }

/**
 * Given a map and a path of keys, return a reference to the value corresponding
 * to the nested value, or the given default reference if the path doesn't exist
 * in the map.
 * The default value is the last parameter, and must be a lvalue reference.
 */
template <
    class Map,
    class Key1,
    class Key2,
    class... KeysDefault,
    typename = typename std::enable_if<sizeof...(KeysDefault) != 0>::type,
    typename = typename std::enable_if<std::is_lvalue_reference<
        typename detail::DefaultType<KeysDefault...>::type>::value>::type>
auto get_ref_default(
    Map&& map, const Key1& key1, const Key2& key2, KeysDefault&&... keysDefault)
  requires(!std::is_lvalue_reference_v<Map>)
= delete; // disallow on temporary map to prevent dangling reference

template <
    class Map,
    class Key1,
    class Key2,
    class... KeysDefault,
    typename = typename std::enable_if<sizeof...(KeysDefault) != 0>::type,
    typename = typename std::enable_if<std::is_lvalue_reference<
        typename detail::DefaultType<KeysDefault...>::type>::value>::type>
auto get_ref_default(
    const Map& map,
    const Key1& key1,
    const Key2& key2,
    KeysDefault&&... keysDefault) ->
    typename detail::NestedMapType<Map, 1 + sizeof...(KeysDefault)>::type
    const& { __builtin_trap() /* STUB: not implemented */; }
} // namespace folly
