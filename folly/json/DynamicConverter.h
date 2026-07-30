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
 * DynamicConverter provides a simple, generic interface by which dynamic
 * objects can be converted to/from concrete C++ types.
 *
 * Can be used in conjunction with folly/json.h to read a JSON value (which
 * returns a folly::dynamic) and then turn that JSON value into a well-typed
 * representation.
 *
 * @file DynamicConverter.h
 * @refcode folly/docs/examples/folly/DynamicConverter.cpp
 */

#pragma once

#include <iterator>
#include <type_traits>

#include <boost/iterator/iterator_adaptor.hpp>

#include <folly/Likely.h>
#include <folly/Optional.h>
#include <folly/Traits.h>
#include <folly/Utility.h>
#include <folly/json/dynamic.h>
#include <folly/lang/Exception.h>

namespace folly {

/**
 * Return a well-typed representation of a dynamic.
 *
 * See docs/DynamicConverter.md for supported types and customization.
 *
 * @tparam T  A type representing the structure of the dynamic argument.
 * @refcode folly/docs/examples/folly/DynamicConverter.cpp
 */
template <typename T>
T convertTo(const dynamic&);

/**
 * Turn an arbitrary type into a dynamic.
 *
 * @see convertTo for customization
 */
template <typename T>
dynamic toDynamic(const T&);
} // namespace folly

namespace folly {

///////////////////////////////////////////////////////////////////////////////
// traits

namespace dynamicconverter_detail {

template <typename T>
using detect_member_type_value_type = typename T::value_type;
template <typename T>
using detect_member_type_iterator = typename T::iterator;
template <typename T>
using detect_member_type_mapped_type = typename T::mapped_type;
template <typename T>
using detect_member_type_key_type = typename T::key_type;
template <typename T>
using detect_like_pointer =
    decltype((static_cast<bool>(std::declval<const T&>()), *std::declval<const T&>()), void());
template <typename T>
using detect_like_optional =
    decltype(T(std::declval<typename T::value_type>()));

template <typename T>
struct iterator_class_is_container {
  using some_iterator = typename T::iterator;
  enum {
    value = is_detected_v<detect_member_type_value_type, T> &&
        std::is_constructible<T, some_iterator, some_iterator>::value
  };
};

template <typename T>
using class_is_container = Conjunction<
    is_detected<detect_member_type_iterator, T>,
    iterator_class_is_container<T>>;

template <typename T>
using is_range = StrictConjunction<
    is_detected<detect_member_type_value_type, T>,
    is_detected<detect_member_type_iterator, T>>;

template <typename T>
using is_container = StrictConjunction<std::is_class<T>, class_is_container<T>>;

template <typename T>
using is_map = StrictConjunction<
    is_range<T>,
    is_detected<detect_member_type_mapped_type, T>>;

template <typename T>
using is_associative =
    StrictConjunction<is_range<T>, is_detected<detect_member_type_key_type, T>>;

template <typename T>
using is_like_pointer = Conjunction<
    // Exclude string literals.
    Negation<std::is_convertible<T, StringPiece>>,
    is_detected<detect_like_pointer, T>>;

template <typename T>
using is_optional = Conjunction<
    is_detected<detect_like_pointer, T>,
    is_detected<detect_like_optional, T>>;

} // namespace dynamicconverter_detail

///////////////////////////////////////////////////////////////////////////////
// custom iterators

/**
 * We have iterators that dereference to dynamics, but need iterators
 * that dereference to typename T.
 *
 * Implementation details:
 *   1. We cache the value of the dereference operator. This is necessary
 *      because boost::iterator_adaptor requires *it to return a
 *      reference.
 *   2. For const reasons, we cannot call operator= to refresh the
 *      cache: we must call the destructor then placement new.
 */

namespace dynamicconverter_detail {

template <typename T>
struct Dereferencer {
  static inline void derefToCache(
      Optional<T>* /* mem */, const dynamic::const_item_iterator& /* it */) { __builtin_trap() /* STUB: not implemented */; }

  static inline void derefToCache(
      Optional<T>* mem, const dynamic::const_iterator& it) { __builtin_trap() /* STUB: not implemented */; }
};

template <typename F, typename S>
struct Dereferencer<std::pair<F, S>> {
  static inline void derefToCache(
      Optional<std::pair<F, S>>* mem, const dynamic::const_item_iterator& it) { __builtin_trap() /* STUB: not implemented */; }

  // Intentional duplication of the code in Dereferencer
  template <typename T>
  static inline void derefToCache(
      Optional<T>* mem, const dynamic::const_iterator& it) { __builtin_trap() /* STUB: not implemented */; }
};

template <typename T, typename It>
class Transformer
    : public boost::iterator_adaptor<
          Transformer<T, It>,
          It,
          typename T::value_type,
          std::input_iterator_tag> {
  friend class boost::iterator_core_access;

  using ttype = typename T::value_type;

  mutable Optional<ttype> cache_;

  void increment() { __builtin_trap() /* STUB: not implemented */; }

  ttype& dereference() const { __builtin_trap() /* STUB: not implemented */; }

 public:
  explicit Transformer(const It& it) : Transformer::iterator_adaptor_(it) { __builtin_trap() /* STUB: not implemented */; }

  ttype&& operator*() const { __builtin_trap() /* STUB: not implemented */; }
};

// conversion factory
template <typename T, typename It>
inline Transformer<T, It> conversionIterator(const It& it) { __builtin_trap() /* STUB: not implemented */; }

} // namespace dynamicconverter_detail

///////////////////////////////////////////////////////////////////////////////
// DynamicConverter specializations

/**
 * Each specialization of DynamicConverter has the function
 *     'static T convert(const dynamic&);'
 */

// default - intentionally unimplemented
template <typename T, typename Enable = void>
struct DynamicConverter;

// dynamic
template <>
struct DynamicConverter<dynamic> {
  static dynamic convert(const dynamic& d) { __builtin_trap() /* STUB: not implemented */; }
};

// boolean
template <>
struct DynamicConverter<bool> {
  static bool convert(const dynamic& d) { __builtin_trap() /* STUB: not implemented */; }
};

// integrals
template <typename T>
struct DynamicConverter<
    T,
    typename std::enable_if<
        std::is_integral<T>::value && !std::is_same<T, bool>::value>::type> {
  static T convert(const dynamic& d) { __builtin_trap() /* STUB: not implemented */; }
};

// enums
template <typename T>
struct DynamicConverter<
    T,
    typename std::enable_if<std::is_enum<T>::value>::type> {
  static T convert(const dynamic& d) { __builtin_trap() /* STUB: not implemented */; }
};

// floating point
template <typename T>
struct DynamicConverter<
    T,
    typename std::enable_if<std::is_floating_point<T>::value>::type> {
  static T convert(const dynamic& d) { __builtin_trap() /* STUB: not implemented */; }
};

// fbstring
template <>
struct DynamicConverter<folly::fbstring> {
  static folly::fbstring convert(const dynamic& d) { __builtin_trap() /* STUB: not implemented */; }
};

// std::string
template <>
struct DynamicConverter<std::string> {
  static std::string convert(const dynamic& d) { __builtin_trap() /* STUB: not implemented */; }
};

// std::pair
template <typename F, typename S>
struct DynamicConverter<std::pair<F, S>> {
  static std::pair<F, S> convert(const dynamic& d) { __builtin_trap() /* STUB: not implemented */; }
};

// optionals and other pointer-like types.
template <typename T>
struct DynamicConverter<
    T,
    typename std::enable_if<
        dynamicconverter_detail::is_optional<T>::value>::type> {
  static T convert(const dynamic& d) { __builtin_trap() /* STUB: not implemented */; }
};

// non-associative containers
template <typename C>
struct DynamicConverter<
    C,
    typename std::enable_if<
        dynamicconverter_detail::is_container<C>::value &&
        !dynamicconverter_detail::is_associative<C>::value>::type> {
  static C convert(const dynamic& d) { __builtin_trap() /* STUB: not implemented */; }
};

// associative containers
template <typename C>
struct DynamicConverter<
    C,
    typename std::enable_if<
        dynamicconverter_detail::is_container<C>::value &&
        dynamicconverter_detail::is_associative<C>::value>::type> {
  static C convert(const dynamic& d) { __builtin_trap() /* STUB: not implemented */; }
};

///////////////////////////////////////////////////////////////////////////////
// DynamicConstructor specializations

/**
 * Each specialization of DynamicConstructor has the function
 *     'static dynamic construct(const C&);'
 */

// default
template <typename C, typename Enable = void>
struct DynamicConstructor {
  static dynamic construct(const C& x) { __builtin_trap() /* STUB: not implemented */; }
};

// identity
template <typename C>
struct DynamicConstructor<
    C,
    typename std::enable_if<std::is_same<C, dynamic>::value>::type> {
  static dynamic construct(const C& x) { __builtin_trap() /* STUB: not implemented */; }
};

// enums
template <typename C>
struct DynamicConstructor<
    C,
    typename std::enable_if<std::is_enum<C>::value>::type> {
  static dynamic construct(const C& x) { __builtin_trap() /* STUB: not implemented */; }
};

// maps
template <typename C>
struct DynamicConstructor<
    C,
    typename std::enable_if<
        !std::is_same<C, dynamic>::value &&
        dynamicconverter_detail::is_map<C>::value>::type> {
  static dynamic construct(const C& x) { __builtin_trap() /* STUB: not implemented */; }
};

// other ranges
template <typename C>
struct DynamicConstructor<
    C,
    typename std::enable_if<
        !std::is_same<C, dynamic>::value &&
        !dynamicconverter_detail::is_map<C>::value &&
        !std::is_constructible<StringPiece, const C&>::value &&
        dynamicconverter_detail::is_range<C>::value>::type> {
  static dynamic construct(const C& x) { __builtin_trap() /* STUB: not implemented */; }
};

// pair
template <typename A, typename B>
struct DynamicConstructor<std::pair<A, B>, void> {
  static dynamic construct(const std::pair<A, B>& x) { __builtin_trap() /* STUB: not implemented */; }
};

// optionals and other pointer-like types.
template <typename T>
struct DynamicConstructor<
    T,
    typename std::enable_if<
        dynamicconverter_detail::is_like_pointer<T>::value>::type> {
  static dynamic construct(const T& x) { __builtin_trap() /* STUB: not implemented */; }
};

// vector<bool>
template <>
struct DynamicConstructor<std::vector<bool>, void> {
  static dynamic construct(const std::vector<bool>& x) { __builtin_trap() /* STUB: not implemented */; }
};

///////////////////////////////////////////////////////////////////////////////
// implementation

template <typename T>
T convertTo(const dynamic& d) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
dynamic toDynamic(const T& x) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
