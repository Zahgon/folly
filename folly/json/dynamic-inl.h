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

#include <functional>

#include <folly/CPortability.h>
#include <folly/Conv.h>
#include <folly/Format.h>
#include <folly/Likely.h>
#include <folly/Portability.h>
#include <folly/detail/Iterators.h>
#include <folly/lang/Exception.h>

namespace folly {
namespace detail {

struct DynamicHasher {
  using is_transparent = void;
  using folly_is_avalanching = std::true_type;

  size_t operator()(dynamic const& d) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename T>
  std::enable_if_t<std::is_convertible<T, StringPiece>::value, size_t>
  operator()(T const& val) const { __builtin_trap() /* STUB: not implemented */; }
};

struct DynamicKeyEqual {
  using is_transparent = void;

  bool operator()(const dynamic& lhs, const dynamic& rhs) const { __builtin_trap() /* STUB: not implemented */; }

  // Dynamic objects contains a map<dynamic, dynamic>. At least one of the
  // operands should be a dynamic. Hence, an operator() where both operands are
  // convertible to StringPiece is unnecessary.
  template <typename A, typename B>
  std::enable_if_t<
      std::is_convertible<A, StringPiece>::value &&
          std::is_convertible<B, StringPiece>::value,
      bool>
  operator()(A const& lhs, B const& rhs) const = delete;

  template <typename A>
  std::enable_if_t<std::is_convertible<A, StringPiece>::value, bool> operator()(
      A const& lhs, dynamic const& rhs) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename B>
  std::enable_if_t<std::is_convertible<B, StringPiece>::value, bool> operator()(
      dynamic const& lhs, B const& rhs) const { __builtin_trap() /* STUB: not implemented */; }
};
} // namespace detail
} // namespace folly

//////////////////////////////////////////////////////////////////////

/* clang-format off */
// This is a higher-order preprocessor macro to aid going from runtime
// types to the compile time type system.

#define FB_DYNAMIC_APPLY(type, apply)                                             \
  do {                                                                            \
    FOLLY_PUSH_WARNING FOLLY_CLANG_DISABLE_WARNING("-Wcovered-switch-default")    \
    switch ((type)) {                                                             \
      case NULLT:                                                                 \
        apply(std::nullptr_t);                                                    \
        break;                                                                    \
      case ARRAY:                                                                 \
        apply(Array);                                                             \
        break;                                                                    \
      case BOOL:                                                                  \
        apply(bool);                                                              \
        break;                                                                    \
      case DOUBLE:                                                                \
        apply(double);                                                            \
        break;                                                                    \
      case INT64:                                                                 \
        apply(int64_t);                                                           \
        break;                                                                    \
      case OBJECT:                                                                \
        apply(ObjectImpl);                                                        \
        break;                                                                    \
      case STRING:                                                                \
        apply(std::string);                                                       \
        break;                                                                    \
      default:                                                                    \
        abort();                                                                  \
    }                                                                             \
    FOLLY_POP_WARNING                                                             \
  } while (0)
/* clang-format on */
//////////////////////////////////////////////////////////////////////

namespace folly {

struct FOLLY_EXPORT TypeError : std::runtime_error {
  explicit TypeError(const std::string& expected, dynamic::Type actual);
  explicit TypeError(
      const std::string& expected,
      dynamic::Type actual1,
      dynamic::Type actual2);
};

//////////////////////////////////////////////////////////////////////

namespace detail {

/*
 * Helper for implementing numeric conversions in operators on
 * numbers.  Just promotes to double when one of the arguments is
 * double, or throws if either is not a numeric type.
 */
template <template <class> class Op>
dynamic numericOp(dynamic const& a, dynamic const& b) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

//////////////////////////////////////////////////////////////////////

/*
 * We're doing this instead of a simple member typedef to avoid the
 * undefined behavior of parameterizing F14NodeMap<> with an
 * incomplete type.
 *
 * Note: Later we may add separate order tracking here (a multi-index
 * type of thing.)
 */
struct dynamic::ObjectImpl
    : F14NodeMap<
          dynamic,
          dynamic,
          detail::DynamicHasher,
          detail::DynamicKeyEqual> {};

//////////////////////////////////////////////////////////////////////

// Helper object for creating objects conveniently.  See object and
// the dynamic::dynamic(ObjectMaker&&) ctor.
struct dynamic::ObjectMaker {
  friend struct dynamic;

  explicit ObjectMaker() : val_(dynamic::object) { __builtin_trap() /* STUB: not implemented */; }
  explicit ObjectMaker(dynamic key, dynamic val) : val_(dynamic::object) { __builtin_trap() /* STUB: not implemented */; }

  // Make sure no one tries to save one of these into an lvalue with
  // auto or anything like that.
  ObjectMaker(ObjectMaker&&) = default;
  ObjectMaker(ObjectMaker const&) = delete;
  ObjectMaker& operator=(ObjectMaker const&) = delete;
  ObjectMaker& operator=(ObjectMaker&&) = delete;

  // This returns an rvalue-reference instead of an lvalue-reference
  // to allow constructs like this to moved instead of copied:
  //  dynamic a = dynamic::object("a", "b")("c", "d")
  ObjectMaker&& operator()(dynamic key, dynamic val) { __builtin_trap() /* STUB: not implemented */; }

 private:
  dynamic val_;
};

inline void dynamic::array(EmptyArrayTag) { __builtin_trap() /* STUB: not implemented */; }

template <class... Args>
inline dynamic dynamic::array(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::ObjectMaker dynamic::object() { __builtin_trap() /* STUB: not implemented */; }
inline dynamic::ObjectMaker dynamic::object(dynamic a, dynamic b) { __builtin_trap() /* STUB: not implemented */; }

//////////////////////////////////////////////////////////////////////

struct dynamic::item_iterator
    : detail::IteratorAdaptor<
          dynamic::item_iterator,
          dynamic::ObjectImpl::iterator,
          std::pair<dynamic const, dynamic>,
          std::forward_iterator_tag> {
  using Super = detail::IteratorAdaptor<
      dynamic::item_iterator,
      dynamic::ObjectImpl::iterator,
      std::pair<dynamic const, dynamic>,
      std::forward_iterator_tag>;
  item_iterator() = default;
  /* implicit */ item_iterator(dynamic::ObjectImpl::iterator b) : Super(b) { __builtin_trap() /* STUB: not implemented */; }

  using object_type = dynamic::ObjectImpl;
};

struct dynamic::value_iterator
    : detail::IteratorAdaptor<
          dynamic::value_iterator,
          dynamic::ObjectImpl::iterator,
          dynamic,
          std::forward_iterator_tag> {
  using Super = detail::IteratorAdaptor<
      dynamic::value_iterator,
      dynamic::ObjectImpl::iterator,
      dynamic,
      std::forward_iterator_tag>;
  value_iterator() = default;
  /* implicit */ value_iterator(dynamic::ObjectImpl::iterator b) : Super(b) { __builtin_trap() /* STUB: not implemented */; }

  using object_type = dynamic::ObjectImpl;

  dynamic& dereference() const { __builtin_trap() /* STUB: not implemented */; }
};

struct dynamic::const_item_iterator
    : detail::IteratorAdaptor<
          dynamic::const_item_iterator,
          dynamic::ObjectImpl::const_iterator,
          std::pair<dynamic const, dynamic> const,
          std::forward_iterator_tag> {
  using Super = detail::IteratorAdaptor<
      dynamic::const_item_iterator,
      dynamic::ObjectImpl::const_iterator,
      std::pair<dynamic const, dynamic> const,
      std::forward_iterator_tag>;
  const_item_iterator() = default;
  /* implicit */ const_item_iterator(dynamic::ObjectImpl::const_iterator b)
      : Super(b) { __builtin_trap() /* STUB: not implemented */; }
  /* implicit */ const_item_iterator(item_iterator i) : Super(i.base()) { __builtin_trap() /* STUB: not implemented */; }

  using object_type = dynamic::ObjectImpl const;
};

struct dynamic::const_key_iterator
    : detail::IteratorAdaptor<
          dynamic::const_key_iterator,
          dynamic::ObjectImpl::const_iterator,
          dynamic const,
          std::forward_iterator_tag> {
  using Super = detail::IteratorAdaptor<
      dynamic::const_key_iterator,
      dynamic::ObjectImpl::const_iterator,
      dynamic const,
      std::forward_iterator_tag>;
  const_key_iterator() = default;
  /* implicit */ const_key_iterator(dynamic::ObjectImpl::const_iterator b)
      : Super(b) { __builtin_trap() /* STUB: not implemented */; }

  using object_type = dynamic::ObjectImpl const;

  dynamic const& dereference() const { __builtin_trap() /* STUB: not implemented */; }
};

struct dynamic::const_value_iterator
    : detail::IteratorAdaptor<
          dynamic::const_value_iterator,
          dynamic::ObjectImpl::const_iterator,
          dynamic const,
          std::forward_iterator_tag> {
  using Super = detail::IteratorAdaptor<
      dynamic::const_value_iterator,
      dynamic::ObjectImpl::const_iterator,
      dynamic const,
      std::forward_iterator_tag>;
  const_value_iterator() = default;
  /* implicit */ const_value_iterator(dynamic::ObjectImpl::const_iterator b)
      : Super(b) { __builtin_trap() /* STUB: not implemented */; }
  /* implicit */ const_value_iterator(value_iterator i) : Super(i.base()) { __builtin_trap() /* STUB: not implemented */; }
  /* implicit */ const_value_iterator(dynamic::ObjectImpl::iterator i)
      : Super(i) { __builtin_trap() /* STUB: not implemented */; }

  using object_type = dynamic::ObjectImpl const;

  dynamic const& dereference() const { __builtin_trap() /* STUB: not implemented */; }
};

//////////////////////////////////////////////////////////////////////

inline dynamic::dynamic() : dynamic(nullptr) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::dynamic(std::nullptr_t) : type_(NULLT) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::dynamic(void (*)(EmptyArrayTag)) : type_(ARRAY) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::dynamic(ObjectMaker (*)()) : type_(OBJECT) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::dynamic(char const* s) : type_(STRING) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::dynamic(std::string s) : type_(STRING) { __builtin_trap() /* STUB: not implemented */; }

template <typename Stringish, typename>
inline dynamic::dynamic(Stringish&& s) : type_(STRING) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::dynamic(ObjectMaker&& maker) : type_(OBJECT) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::~dynamic() noexcept { __builtin_trap() /* STUB: not implemented */; }

// Integral types except bool convert to int64_t, float types to double.
template <class T>
struct dynamic::NumericTypeHelper<
    T,
    typename std::enable_if<std::is_integral<T>::value>::type> {
  static_assert(
      !kIsObjC || sizeof(T) > sizeof(char),
      "char-sized types are ambiguous in objc; cast to bool or wider type");
  using type = int64_t;
};
template <>
struct dynamic::NumericTypeHelper<bool> {
  using type = bool;
};
template <>
struct dynamic::NumericTypeHelper<float> {
  using type = double;
};
template <>
struct dynamic::NumericTypeHelper<double> {
  using type = double;
};

inline dynamic::dynamic(std::vector<bool>::reference b)
    : dynamic(static_cast<bool>(b)) { __builtin_trap() /* STUB: not implemented */; }
inline dynamic::dynamic(VectorBoolConstRefCtorType b)
    : dynamic(static_cast<bool>(b)) { __builtin_trap() /* STUB: not implemented */; }

template <
    class T,
    class NumericType /* = typename NumericTypeHelper<T>::type */>
dynamic::dynamic(T t) { __builtin_trap() /* STUB: not implemented */; }

template <class Iterator>
dynamic::dynamic(array_range_construct_t, Iterator first, Iterator last)
    : type_(ARRAY) { __builtin_trap() /* STUB: not implemented */; }

template <
    class T,
    class NumericType /* = typename NumericTypeHelper<T>::type */>
dynamic& dynamic::operator=(T t) { __builtin_trap() /* STUB: not implemented */; }
//////////////////////////////////////////////////////////////////////

inline dynamic::const_iterator dynamic::begin() const { __builtin_trap() /* STUB: not implemented */; }
inline dynamic::const_iterator dynamic::end() const { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::iterator dynamic::begin() { __builtin_trap() /* STUB: not implemented */; }
inline dynamic::iterator dynamic::end() { __builtin_trap() /* STUB: not implemented */; }

template <class It>
struct dynamic::IterableProxy {
  typedef It iterator;
  typedef typename It::value_type value_type;
  typedef typename It::object_type object_type;

  /* implicit */ IterableProxy(object_type* o) : o_(o) { __builtin_trap() /* STUB: not implemented */; }

  It begin() const { __builtin_trap() /* STUB: not implemented */; }

  It end() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  object_type* o_;
};

inline dynamic::IterableProxy<dynamic::const_key_iterator> dynamic::keys()
    const { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::IterableProxy<dynamic::const_value_iterator> dynamic::values()
    const { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::IterableProxy<dynamic::const_item_iterator> dynamic::items()
    const { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::IterableProxy<dynamic::value_iterator> dynamic::values() { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::IterableProxy<dynamic::item_iterator> dynamic::items() { __builtin_trap() /* STUB: not implemented */; }

inline bool dynamic::isString() const { __builtin_trap() /* STUB: not implemented */; }
inline bool dynamic::isObject() const { __builtin_trap() /* STUB: not implemented */; }
inline bool dynamic::isBool() const { __builtin_trap() /* STUB: not implemented */; }
inline bool dynamic::isArray() const { __builtin_trap() /* STUB: not implemented */; }
inline bool dynamic::isDouble() const { __builtin_trap() /* STUB: not implemented */; }
inline bool dynamic::isInt() const { __builtin_trap() /* STUB: not implemented */; }
inline bool dynamic::isNull() const { __builtin_trap() /* STUB: not implemented */; }
inline bool dynamic::isNumber() const { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::Type dynamic::type() const { __builtin_trap() /* STUB: not implemented */; }

inline std::string dynamic::asString() const { __builtin_trap() /* STUB: not implemented */; }
inline double dynamic::asDouble() const { __builtin_trap() /* STUB: not implemented */; }
inline int64_t dynamic::asInt() const { __builtin_trap() /* STUB: not implemented */; }
inline bool dynamic::asBool() const { __builtin_trap() /* STUB: not implemented */; }

inline const std::string& dynamic::getString() const& { __builtin_trap() /* STUB: not implemented */; }
inline double dynamic::getDouble() const& { __builtin_trap() /* STUB: not implemented */; }
inline int64_t dynamic::getInt() const& { __builtin_trap() /* STUB: not implemented */; }
inline bool dynamic::getBool() const& { __builtin_trap() /* STUB: not implemented */; }

inline std::string& dynamic::getString() & { __builtin_trap() /* STUB: not implemented */; }
inline double& dynamic::getDouble() & { __builtin_trap() /* STUB: not implemented */; }
inline int64_t& dynamic::getInt() & { __builtin_trap() /* STUB: not implemented */; }
inline bool& dynamic::getBool() & { __builtin_trap() /* STUB: not implemented */; }

inline std::string&& dynamic::getString() && { __builtin_trap() /* STUB: not implemented */; }
inline double dynamic::getDouble() && { __builtin_trap() /* STUB: not implemented */; }
inline int64_t dynamic::getInt() && { __builtin_trap() /* STUB: not implemented */; }
inline bool dynamic::getBool() && { __builtin_trap() /* STUB: not implemented */; }

inline const char* dynamic::c_str() const& { __builtin_trap() /* STUB: not implemented */; }
inline StringPiece dynamic::stringPiece() const { __builtin_trap() /* STUB: not implemented */; }

template <class T>
struct dynamic::CompareOp {
  static bool comp(T const& a, T const& b) { __builtin_trap() /* STUB: not implemented */; }
};
template <>
struct dynamic::CompareOp<dynamic::ObjectImpl> {
  static bool comp(ObjectImpl const&, ObjectImpl const&) { __builtin_trap() /* STUB: not implemented */; }
};
template <>
struct dynamic::CompareOp<std::nullptr_t> {
  static bool comp(std::nullptr_t const&, std::nullptr_t const&) { __builtin_trap() /* STUB: not implemented */; }
};

inline dynamic& dynamic::operator+=(dynamic const& o) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic& dynamic::operator-=(dynamic const& o) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic& dynamic::operator*=(dynamic const& o) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic& dynamic::operator/=(dynamic const& o) { __builtin_trap() /* STUB: not implemented */; }

#define FB_DYNAMIC_INTEGER_OP(op)                            \
  inline dynamic& dynamic::operator op(dynamic const& o) {   \
    if (!isInt() || !o.isInt()) {                            \
      throw_exception<TypeError>("int64", type(), o.type()); \
    }                                                        \
    *getAddress<int64_t>() op o.asInt();                     \
    return *this;                                            \
  }

FB_DYNAMIC_INTEGER_OP(%=)
FB_DYNAMIC_INTEGER_OP(|=)
FB_DYNAMIC_INTEGER_OP(&=)
FB_DYNAMIC_INTEGER_OP(^=)

#undef FB_DYNAMIC_INTEGER_OP

inline dynamic& dynamic::operator++() { __builtin_trap() /* STUB: not implemented */; }

inline dynamic& dynamic::operator--() { __builtin_trap() /* STUB: not implemented */; }

template <typename K>
dynamic::IfIsNonStringDynamicConvertible<K, dynamic const&> dynamic::operator[](
    K&& idx) const& { __builtin_trap() /* STUB: not implemented */; }

template <typename K>
dynamic::IfIsNonStringDynamicConvertible<K, dynamic&> dynamic::operator[](
    K&& idx) & { __builtin_trap() /* STUB: not implemented */; }

template <typename K>
dynamic::IfIsNonStringDynamicConvertible<K, dynamic&&> dynamic::operator[](
    K&& idx) && { __builtin_trap() /* STUB: not implemented */; }

inline dynamic const& dynamic::operator[](StringPiece k) const& { __builtin_trap() /* STUB: not implemented */; }

inline dynamic&& dynamic::operator[](StringPiece k) && { __builtin_trap() /* STUB: not implemented */; }

template <typename K>
dynamic::IfIsNonStringDynamicConvertible<K, dynamic> dynamic::getDefault(
    K&& k, const dynamic& v) const& { __builtin_trap() /* STUB: not implemented */; }

template <typename K>
dynamic::IfIsNonStringDynamicConvertible<K, dynamic> dynamic::getDefault(
    K&& k, dynamic&& v) const& { __builtin_trap() /* STUB: not implemented */; }

template <typename K>
dynamic::IfIsNonStringDynamicConvertible<K, dynamic> dynamic::getDefault(
    K&& k, const dynamic& v) && { __builtin_trap() /* STUB: not implemented */; }

template <typename K>
dynamic::IfIsNonStringDynamicConvertible<K, dynamic> dynamic::getDefault(
    K&& k, dynamic&& v) && { __builtin_trap() /* STUB: not implemented */; }

template <typename K, typename V>
dynamic::IfIsNonStringDynamicConvertible<K, dynamic&> dynamic::setDefault(
    K&& k, V&& v) { __builtin_trap() /* STUB: not implemented */; }

template <typename K>
dynamic::IfIsNonStringDynamicConvertible<K, dynamic&> dynamic::setDefault(
    K&& k, dynamic&& v) { __builtin_trap() /* STUB: not implemented */; }

template <typename K>
dynamic::IfIsNonStringDynamicConvertible<K, dynamic&> dynamic::setDefault(
    K&& k, const dynamic& v) { __builtin_trap() /* STUB: not implemented */; }

template <typename V>
dynamic& dynamic::setDefault(StringPiece k, V&& v) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic& dynamic::setDefault(StringPiece k, dynamic&& v) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic& dynamic::setDefault(StringPiece k, const dynamic& v) { __builtin_trap() /* STUB: not implemented */; }

template <typename K>
dynamic::IfIsNonStringDynamicConvertible<K, dynamic const*> dynamic::get_ptr(
    K&& k) const& { __builtin_trap() /* STUB: not implemented */; }

template <typename K>
dynamic::IfIsNonStringDynamicConvertible<K, dynamic*> dynamic::get_ptr(
    K&& idx) & { __builtin_trap() /* STUB: not implemented */; }

inline dynamic* dynamic::get_ptr(StringPiece idx) & { __builtin_trap() /* STUB: not implemented */; }

// clang-format off
inline
dynamic::resolved_json_pointer<dynamic>
dynamic::try_get_ptr(json_pointer const& jsonPtr) & { __builtin_trap() /* STUB: not implemented */; }
// clang-format on

inline dynamic* dynamic::get_ptr(json_pointer const& jsonPtr) & { __builtin_trap() /* STUB: not implemented */; }

template <typename K>
dynamic::IfIsNonStringDynamicConvertible<K, dynamic const&> dynamic::at(
    K&& k) const& { __builtin_trap() /* STUB: not implemented */; }

template <typename K>
dynamic::IfIsNonStringDynamicConvertible<K, dynamic&> dynamic::at(K&& idx) & { __builtin_trap() /* STUB: not implemented */; }

template <typename K>
dynamic::IfIsNonStringDynamicConvertible<K, dynamic&&> dynamic::at(K&& idx) && { __builtin_trap() /* STUB: not implemented */; }

inline dynamic& dynamic::at(StringPiece idx) & { __builtin_trap() /* STUB: not implemented */; }

inline dynamic&& dynamic::at(StringPiece idx) && { __builtin_trap() /* STUB: not implemented */; }

inline bool dynamic::empty() const { __builtin_trap() /* STUB: not implemented */; }

template <typename K>
dynamic::IfIsNonStringDynamicConvertible<K, dynamic::const_item_iterator>
dynamic::find(K&& key) const { __builtin_trap() /* STUB: not implemented */; }

template <typename K>
dynamic::IfIsNonStringDynamicConvertible<K, dynamic::item_iterator>
dynamic::find(K&& key) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::const_item_iterator dynamic::find(StringPiece key) const { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::item_iterator dynamic::find(StringPiece key) { __builtin_trap() /* STUB: not implemented */; }

template <typename K>
dynamic::IfIsNonStringDynamicConvertible<K, std::size_t> dynamic::count(
    K&& key) const { __builtin_trap() /* STUB: not implemented */; }

inline std::size_t dynamic::count(StringPiece key) const { __builtin_trap() /* STUB: not implemented */; }

template <typename K>
dynamic::IfIsNonStringDynamicConvertible<K, bool> dynamic::contains(
    K&& key) const { __builtin_trap() /* STUB: not implemented */; }

inline bool dynamic::contains(StringPiece key) const { __builtin_trap() /* STUB: not implemented */; }

template <class K, class V>
inline dynamic::IfNotIterator<K, void> dynamic::insert(K&& key, V&& val) { __builtin_trap() /* STUB: not implemented */; }

template <class... Args>
inline std::pair<dynamic::item_iterator, bool> dynamic::emplace(
    Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

template <class K, class... Args>
inline std::pair<dynamic::item_iterator, bool> dynamic::try_emplace(
    K&& key, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
inline dynamic::iterator dynamic::insert(const_iterator pos, T&& value) { __builtin_trap() /* STUB: not implemented */; }

template <class InputIt>
inline dynamic::iterator dynamic::insert(
    const_iterator pos, InputIt first, InputIt last) { __builtin_trap() /* STUB: not implemented */; }

inline void dynamic::update(const dynamic& mergeObj) { __builtin_trap() /* STUB: not implemented */; }

inline void dynamic::update_missing(const dynamic& mergeObj1) { __builtin_trap() /* STUB: not implemented */; }

inline void dynamic::merge_patch(const dynamic& patch) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic dynamic::merge(
    const dynamic& mergeObj1, const dynamic& mergeObj2) { __builtin_trap() /* STUB: not implemented */; }

template <typename K>
dynamic::IfIsNonStringDynamicConvertible<K, std::size_t> dynamic::erase(
    K&& key) { __builtin_trap() /* STUB: not implemented */; }
inline std::size_t dynamic::erase(StringPiece key) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::iterator dynamic::erase(const_iterator it) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::const_key_iterator dynamic::erase(const_key_iterator it) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::const_key_iterator dynamic::erase(
    const_key_iterator first, const_key_iterator last) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::value_iterator dynamic::erase(const_value_iterator it) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::value_iterator dynamic::erase(
    const_value_iterator first, const_value_iterator last) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::item_iterator dynamic::erase(const_item_iterator it) { __builtin_trap() /* STUB: not implemented */; }

inline dynamic::item_iterator dynamic::erase(
    const_item_iterator first, const_item_iterator last) { __builtin_trap() /* STUB: not implemented */; }

template <typename BeforeDestroy>
inline dynamic::item_iterator dynamic::eraseInto(
    const_item_iterator it, BeforeDestroy&& beforeDestroy) { __builtin_trap() /* STUB: not implemented */; }

inline void dynamic::resize(std::size_t sz, dynamic const& c) { __builtin_trap() /* STUB: not implemented */; }

inline void dynamic::push_back(dynamic const& v) { __builtin_trap() /* STUB: not implemented */; }

inline void dynamic::push_back(dynamic&& v) { __builtin_trap() /* STUB: not implemented */; }

inline void dynamic::pop_back() { __builtin_trap() /* STUB: not implemented */; }

inline const dynamic& dynamic::back() const { __builtin_trap() /* STUB: not implemented */; }

//////////////////////////////////////////////////////////////////////

inline dynamic::dynamic(Array&& r) : type_(ARRAY) { __builtin_trap() /* STUB: not implemented */; }

#define FOLLY_DYNAMIC_DEC_TYPEINFO(T, val)     \
  template <>                                  \
  struct dynamic::TypeInfo<T> {                \
    static const char* const name;             \
    static constexpr dynamic::Type type = val; \
  };                                           \
  //

FOLLY_DYNAMIC_DEC_TYPEINFO(std::nullptr_t, dynamic::NULLT)
FOLLY_DYNAMIC_DEC_TYPEINFO(bool, dynamic::BOOL)
FOLLY_DYNAMIC_DEC_TYPEINFO(std::string, dynamic::STRING)
FOLLY_DYNAMIC_DEC_TYPEINFO(dynamic::Array, dynamic::ARRAY)
FOLLY_DYNAMIC_DEC_TYPEINFO(double, dynamic::DOUBLE)
FOLLY_DYNAMIC_DEC_TYPEINFO(int64_t, dynamic::INT64)
FOLLY_DYNAMIC_DEC_TYPEINFO(dynamic::ObjectImpl, dynamic::OBJECT)

#undef FOLLY_DYNAMIC_DEC_TYPEINFO

template <class T>
T dynamic::asImpl() const { __builtin_trap() /* STUB: not implemented */; }

// Return a T* to our type, or null if we're not that type.
template <class T>
T* dynamic::get_nothrow() & noexcept { __builtin_trap() /* STUB: not implemented */; }

template <class T>
T const* dynamic::get_nothrow() const& noexcept { __builtin_trap() /* STUB: not implemented */; }

// Return T* for where we can put a T, without type checking.  (Memory
// might be uninitialized, even.)
template <class T>
T* dynamic::getAddress() noexcept { __builtin_trap() /* STUB: not implemented */; }

template <class T>
T const* dynamic::getAddress() const noexcept { __builtin_trap() /* STUB: not implemented */; }

template <class T>
struct dynamic::GetAddrImpl {};
template <>
struct dynamic::GetAddrImpl<std::nullptr_t> {
  static std::nullptr_t* get(Data& d) noexcept { __builtin_trap() /* STUB: not implemented */; }
};
template <>
struct dynamic::GetAddrImpl<dynamic::Array> {
  static Array* get(Data& d) noexcept { __builtin_trap() /* STUB: not implemented */; }
};
template <>
struct dynamic::GetAddrImpl<bool> {
  static bool* get(Data& d) noexcept { __builtin_trap() /* STUB: not implemented */; }
};
template <>
struct dynamic::GetAddrImpl<int64_t> {
  static int64_t* get(Data& d) noexcept { __builtin_trap() /* STUB: not implemented */; }
};
template <>
struct dynamic::GetAddrImpl<double> {
  static double* get(Data& d) noexcept { __builtin_trap() /* STUB: not implemented */; }
};
template <>
struct dynamic::GetAddrImpl<std::string> {
  static std::string* get(Data& d) noexcept { __builtin_trap() /* STUB: not implemented */; }
};
template <>
struct dynamic::GetAddrImpl<dynamic::ObjectImpl> {
  static_assert(
      sizeof(ObjectImpl) <= sizeof(Data::objectBuffer),
      "In your implementation, F14NodeMap<> apparently takes different"
      " amount of space depending on its template parameters.  This is "
      "weird.  Make objectBuffer bigger if you want to compile dynamic.");

  static ObjectImpl* get(Data& d) noexcept { __builtin_trap() /* STUB: not implemented */; }
};

template <class T>
T& dynamic::get() { __builtin_trap() /* STUB: not implemented */; }

template <class T>
T const& dynamic::get() const { __builtin_trap() /* STUB: not implemented */; }

//////////////////////////////////////////////////////////////////////

/*
 * Helper for implementing operator<<.  Throws if the type shouldn't
 * support it.
 */
template <class T>
struct dynamic::PrintImpl {
  static void print(dynamic const&, std::ostream& out, T const& t) { __builtin_trap() /* STUB: not implemented */; }
};
// Otherwise, null, being (void*)0, would print as 0.
template <>
struct dynamic::PrintImpl<std::nullptr_t> {
  static void print(
      dynamic const& /* d */, std::ostream& out, std::nullptr_t const&) { __builtin_trap() /* STUB: not implemented */; }
};
template <>
struct dynamic::PrintImpl<dynamic::ObjectImpl> {
  static void print(
      dynamic const& d, std::ostream& out, dynamic::ObjectImpl const&) { __builtin_trap() /* STUB: not implemented */; }
};
template <>
struct dynamic::PrintImpl<dynamic::Array> {
  static void print(
      dynamic const& d, std::ostream& out, dynamic::Array const&) { __builtin_trap() /* STUB: not implemented */; }
};

inline void dynamic::print(std::ostream& out) const { __builtin_trap() /* STUB: not implemented */; }

inline std::ostream& operator<<(std::ostream& out, dynamic const& d) { __builtin_trap() /* STUB: not implemented */; }

template <typename Val>
size_t erase(folly::dynamic& dyn, Val const& val) { __builtin_trap() /* STUB: not implemented */; }

template <typename Pred>
size_t erase_if(dynamic& dyn, Pred pred) { __builtin_trap() /* STUB: not implemented */; }

//////////////////////////////////////////////////////////////////////

inline const_dynamic_view::const_dynamic_view(dynamic const& d) noexcept
    : d_(&d) { __builtin_trap() /* STUB: not implemented */; }

inline const_dynamic_view::const_dynamic_view(dynamic const* d) noexcept
    : d_(d) { __builtin_trap() /* STUB: not implemented */; }

inline const_dynamic_view::operator bool() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline bool const_dynamic_view::empty() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void const_dynamic_view::reset() noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename Key, typename... Keys>
inline const_dynamic_view const_dynamic_view::descend(
    Key const& key, Keys const&... keys) const noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename Key1, typename Key2, typename... Keys>
inline dynamic const* const_dynamic_view::descend_(
    Key1 const& key1, Key2 const& key2, Keys const&... keys) const noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename Key>
inline dynamic const* const_dynamic_view::descend_(
    Key const& key) const noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename Key>
inline dynamic::IfIsNonStringDynamicConvertible<Key, dynamic const*>
const_dynamic_view::descend_unchecked_(Key const& key) const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline dynamic const* const_dynamic_view::descend_unchecked_(
    folly::StringPiece key) const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline dynamic const_dynamic_view::value_or(dynamic&& val) const { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename... Args>
inline T const_dynamic_view::get_copy(Args&&... args) const { __builtin_trap() /* STUB: not implemented */; }

inline std::string const_dynamic_view::string_or(char const* val) const { __builtin_trap() /* STUB: not implemented */; }

inline std::string const_dynamic_view::string_or(std::string val) const { __builtin_trap() /* STUB: not implemented */; }

// Specialized version for StringPiece, FixedString, and other types which are
// not convertible to std::string, but can construct one from .data and .size
// to std::string. Will not trigger a copy unless data and size require it.
template <typename Stringish, typename>
inline std::string const_dynamic_view::string_or(Stringish&& val) const { __builtin_trap() /* STUB: not implemented */; }

inline double const_dynamic_view::double_or(double val) const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline int64_t const_dynamic_view::int_or(int64_t val) const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline bool const_dynamic_view::bool_or(bool val) const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline dynamic_view::dynamic_view(dynamic& d) noexcept
    : const_dynamic_view(d) { __builtin_trap() /* STUB: not implemented */; }

template <typename Key, typename... Keys>
inline dynamic_view dynamic_view::descend(
    Key const& key, Keys const&... keys) const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline dynamic dynamic_view::move_value_or(dynamic&& val) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename... Args>
inline T dynamic_view::get_move(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

inline std::string dynamic_view::move_string_or(char const* val) { __builtin_trap() /* STUB: not implemented */; }

inline std::string dynamic_view::move_string_or(std::string val) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename Stringish, typename>
inline std::string dynamic_view::move_string_or(Stringish&& val) { __builtin_trap() /* STUB: not implemented */; }

//////////////////////////////////////////////////////////////////////

// Specialization of FormatValue so dynamic objects can be formatted
template <>
class FormatValue<dynamic> {
 public:
  explicit FormatValue(const dynamic& val) : val_(val) { __builtin_trap() /* STUB: not implemented */; }

  template <class FormatCallback>
  void format(FormatArg& arg, FormatCallback& cb) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  const dynamic& val_;
};

template <class V>
class FormatValue<detail::DefaultValueWrapper<dynamic, V>> {
 public:
  explicit FormatValue(const detail::DefaultValueWrapper<dynamic, V>& val)
      : val_(val) { __builtin_trap() /* STUB: not implemented */; }

  template <class FormatCallback>
  void format(FormatArg& arg, FormatCallback& cb) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  const detail::DefaultValueWrapper<dynamic, V>& val_;
};

} // namespace folly

#undef FB_DYNAMIC_APPLY
