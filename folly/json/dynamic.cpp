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

#include <folly/json/dynamic.h>

#include <numeric>

#include <glog/logging.h>

#include <folly/Format.h>
#include <folly/container/Enumerate.h>
#include <folly/hash/Hash.h>
#include <folly/lang/Assume.h>
#include <folly/lang/Exception.h>

namespace folly {

//////////////////////////////////////////////////////////////////////

#define FOLLY_DYNAMIC_DEF_TYPEINFO(T, str)            \
  const char* const dynamic::TypeInfo<T>::name = str; \
  //

FOLLY_DYNAMIC_DEF_TYPEINFO(std::nullptr_t, "null")
FOLLY_DYNAMIC_DEF_TYPEINFO(bool, "boolean")
FOLLY_DYNAMIC_DEF_TYPEINFO(std::string, "string")
FOLLY_DYNAMIC_DEF_TYPEINFO(dynamic::Array, "array")
FOLLY_DYNAMIC_DEF_TYPEINFO(double, "double")
FOLLY_DYNAMIC_DEF_TYPEINFO(int64_t, "int64")
FOLLY_DYNAMIC_DEF_TYPEINFO(dynamic::ObjectImpl, "object")

#undef FOLLY_DYNAMIC_DEF_TYPEINFO

const char* dynamic::typeName() const { __builtin_trap() /* STUB: not implemented */; }

TypeError::TypeError(const std::string& expected, dynamic::Type actual)
    : std::runtime_error(sformat(
          "TypeError: expected dynamic type '{}', but had type '{}'",
          expected,
          dynamic::typeName(actual))) { __builtin_trap() /* STUB: not implemented */; }

TypeError::TypeError(
    const std::string& expected, dynamic::Type actual1, dynamic::Type actual2)
    : std::runtime_error(sformat(
          "TypeError: expected dynamic types '{}', but had types '{}' and '{}'",
          expected,
          dynamic::typeName(actual1),
          dynamic::typeName(actual2))) { __builtin_trap() /* STUB: not implemented */; }

// This is a higher-order preprocessor macro to aid going from runtime
// types to the compile time type system.
#define FB_DYNAMIC_APPLY(type, apply) \
  do {                                \
    switch ((type)) {                 \
      case dynamic::NULLT:            \
        apply(std::nullptr_t);        \
        break;                        \
      case dynamic::ARRAY:            \
        apply(dynamic::Array);        \
        break;                        \
      case dynamic::BOOL:             \
        apply(bool);                  \
        break;                        \
      case dynamic::DOUBLE:           \
        apply(double);                \
        break;                        \
      case dynamic::INT64:            \
        apply(int64_t);               \
        break;                        \
      case dynamic::OBJECT:           \
        apply(dynamic::ObjectImpl);   \
        break;                        \
      case dynamic::STRING:           \
        apply(std::string);           \
        break;                        \
      default:                        \
        CHECK(0);                     \
        abort();                      \
    }                                 \
  } while (0)

bool operator<(dynamic const& a, dynamic const& b) { __builtin_trap() /* STUB: not implemented */; }

bool operator==(dynamic const& a, dynamic const& b) { __builtin_trap() /* STUB: not implemented */; }

dynamic::dynamic(dynamic const& o) : type_(o.type_) { __builtin_trap() /* STUB: not implemented */; }

dynamic::dynamic(dynamic&& o) noexcept : type_(o.type_) { __builtin_trap() /* STUB: not implemented */; }

dynamic& dynamic::operator=(dynamic const& o) { __builtin_trap() /* STUB: not implemented */; }

dynamic& dynamic::operator=(dynamic&& o) noexcept { __builtin_trap() /* STUB: not implemented */; }

dynamic& dynamic::operator=(std::nullptr_t) { __builtin_trap() /* STUB: not implemented */; }

dynamic const& dynamic::atImpl(dynamic const& idx) const& { __builtin_trap() /* STUB: not implemented */; }

dynamic const& dynamic::at(StringPiece idx) const& { __builtin_trap() /* STUB: not implemented */; }

dynamic& dynamic::operator[](StringPiece k) & { __builtin_trap() /* STUB: not implemented */; }

dynamic dynamic::getDefault(StringPiece k, const dynamic& v) const& { __builtin_trap() /* STUB: not implemented */; }

dynamic dynamic::getDefault(StringPiece k, dynamic&& v) const& { __builtin_trap() /* STUB: not implemented */; }

dynamic dynamic::getDefault(StringPiece k, const dynamic& v) && { __builtin_trap() /* STUB: not implemented */; }

dynamic dynamic::getDefault(StringPiece k, dynamic&& v) && { __builtin_trap() /* STUB: not implemented */; }

const dynamic* dynamic::get_ptrImpl(dynamic const& idx) const& { __builtin_trap() /* STUB: not implemented */; }

const dynamic* dynamic::get_ptr(StringPiece idx) const& { __builtin_trap() /* STUB: not implemented */; }

std::size_t dynamic::size() const { __builtin_trap() /* STUB: not implemented */; }

dynamic::iterator dynamic::erase(const_iterator first, const_iterator last) { __builtin_trap() /* STUB: not implemented */; }

namespace {

//  UBSAN traps on casts from floating-point to integral types when the
//  floating-point value at runtime is outside of the representable range of the
//  interal type. This is normally helpful for catching bugs. But the goal here
//  is to test at runtime whether the floating-point value could roundtrip via
//  the integral type back to the floating-point type unchanged. For this, UBSAN
//  must be suppressed. It is possibleto emulate such tests, but emulation is
//  slower.
template <typename D, typename S>
FOLLY_DISABLE_SANITIZERS D static_cast_nosan(S s) { __builtin_trap() /* STUB: not implemented */; }
template <typename D, typename S>
FOLLY_ERASE D static_cast_unchecked(S s) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

std::size_t dynamic::hash() const { __builtin_trap() /* STUB: not implemented */; }

char const* dynamic::typeName(Type t) { __builtin_trap() /* STUB: not implemented */; }

// NOTE: like ~dynamic, destroy() leaves type_ and u_ in an invalid state.
void dynamic::destroy() noexcept { __builtin_trap() /* STUB: not implemented */; }

dynamic dynamic::merge_diff(const dynamic& source, const dynamic& target) { __builtin_trap() /* STUB: not implemented */; }

// clang-format off
dynamic::resolved_json_pointer<dynamic const>
// clang-format on
dynamic::try_get_ptr(json_pointer const& jsonPtr) const& { __builtin_trap() /* STUB: not implemented */; }

const dynamic* dynamic::get_ptr(json_pointer const& jsonPtr) const& { __builtin_trap() /* STUB: not implemented */; }

void dynamic::reserve(std::size_t capacity) { __builtin_trap() /* STUB: not implemented */; }

//////////////////////////////////////////////////////////////////////

} // namespace folly
