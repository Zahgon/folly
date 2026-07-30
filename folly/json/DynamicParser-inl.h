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

#include <type_traits>

#include <boost/function_types/parameter_types.hpp>
#include <boost/mpl/equal.hpp>
#include <boost/mpl/pop_front.hpp>
#include <boost/mpl/transform.hpp>
#include <boost/mpl/vector.hpp>

#include <folly/Conv.h>
#include <folly/Traits.h>

namespace folly {

// Auto-conversion of key/value based on callback signature, documented in
// DynamicParser.h.
namespace detail {
class IdentifyCallable {
 public:
  enum class Kind { Function, MemberFunction };
  template <typename Fn>
  constexpr static Kind getKind() { return {}; }

 private:
  template <typename Fn>
  using IsMemFn = std::is_member_pointer<decltype(&Fn::operator())>;
  template <typename Fn>
  constexpr static typename std::enable_if<IsMemFn<Fn>::value, Kind>::type test(
      IsMemFn<Fn>*) { return {}; }
  template <typename>
  constexpr static Kind test(...) { return {}; }
};

template <IdentifyCallable::Kind, typename Fn>
struct ArgumentTypesByKind {};
template <typename Fn>
struct ArgumentTypesByKind<IdentifyCallable::Kind::MemberFunction, Fn> {
  using type = typename boost::mpl::template pop_front<
      typename boost::function_types::template parameter_types<
          decltype(&Fn::operator())>::type>::type;
};
template <typename Fn>
struct ArgumentTypesByKind<IdentifyCallable::Kind::Function, Fn> {
  using type = typename boost::function_types::template parameter_types<Fn>;
};

template <typename Fn>
using ArgumentTypes =
    typename ArgumentTypesByKind<IdentifyCallable::getKind<Fn>(), Fn>::type;

// At present, works for lambdas or plain old functions, but can be
// extended.  The comparison deliberately strips cv-qualifiers and
// reference, leaving that choice up to the caller.
template <typename Fn, typename... Args>
struct HasArgumentTypes
    : boost::mpl::template equal<
          typename boost::mpl::
              transform<ArgumentTypes<Fn>, remove_cvref<boost::mpl::_1>>::type,
          boost::mpl::vector<Args...>>::type {};
template <typename... Args>
using EnableForArgTypes =
    typename std::enable_if<HasArgumentTypes<Args...>::value, void>::type;

// No arguments
template <typename Fn>
EnableForArgTypes<Fn> invokeForKeyValue(
    Fn f, const folly::dynamic&, const folly::dynamic&) { __builtin_trap() /* STUB: not implemented */; }

// 1 argument -- pass only the value
//
// folly::dynamic (no conversion)
template <typename Fn>
EnableForArgTypes<Fn, folly::dynamic> invokeForKeyValue(
    Fn fn, const folly::dynamic&, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }
// int64_t
template <typename Fn>
EnableForArgTypes<Fn, int64_t> invokeForKeyValue(
    Fn fn, const folly::dynamic&, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }
// bool
template <typename Fn>
EnableForArgTypes<Fn, bool> invokeForKeyValue(
    Fn fn, const folly::dynamic&, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }
// double
template <typename Fn>
EnableForArgTypes<Fn, double> invokeForKeyValue(
    Fn fn, const folly::dynamic&, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }
// std::string
template <typename Fn>
EnableForArgTypes<Fn, std::string> invokeForKeyValue(
    Fn fn, const folly::dynamic&, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }

//
// 2 arguments -- pass both the key and the value.
//

// Pass the key as folly::dynamic, without conversion
//
// folly::dynamic, folly::dynamic (no conversion of value, either)
template <typename Fn>
EnableForArgTypes<Fn, folly::dynamic, folly::dynamic> invokeForKeyValue(
    Fn fn, const folly::dynamic& k, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }
// folly::dynamic, int64_t
template <typename Fn>
EnableForArgTypes<Fn, folly::dynamic, int64_t> invokeForKeyValue(
    Fn fn, const folly::dynamic& k, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }
// folly::dynamic, bool
template <typename Fn>
EnableForArgTypes<Fn, folly::dynamic, bool> invokeForKeyValue(
    Fn fn, const folly::dynamic& k, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }
// folly::dynamic, double
template <typename Fn>
EnableForArgTypes<Fn, folly::dynamic, double> invokeForKeyValue(
    Fn fn, const folly::dynamic& k, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }
// folly::dynamic, std::string
template <typename Fn>
EnableForArgTypes<Fn, folly::dynamic, std::string> invokeForKeyValue(
    Fn fn, const folly::dynamic& k, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }

// Convert the key to std::string.
//
// std::string, folly::dynamic (no conversion of value)
template <typename Fn>
EnableForArgTypes<Fn, std::string, folly::dynamic> invokeForKeyValue(
    Fn fn, const folly::dynamic& k, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }
// std::string, int64_t
template <typename Fn>
EnableForArgTypes<Fn, std::string, int64_t> invokeForKeyValue(
    Fn fn, const folly::dynamic& k, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }
// std::string, bool
template <typename Fn>
EnableForArgTypes<Fn, std::string, bool> invokeForKeyValue(
    Fn fn, const folly::dynamic& k, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }
// std::string, double
template <typename Fn>
EnableForArgTypes<Fn, std::string, double> invokeForKeyValue(
    Fn fn, const folly::dynamic& k, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }
// std::string, std::string
template <typename Fn>
EnableForArgTypes<Fn, std::string, std::string> invokeForKeyValue(
    Fn fn, const folly::dynamic& k, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }

// Convert the key to int64_t (good for arrays).
//
// int64_t, folly::dynamic (no conversion of value)
template <typename Fn>
EnableForArgTypes<Fn, int64_t, folly::dynamic> invokeForKeyValue(
    Fn fn, const folly::dynamic& k, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }
// int64_t, int64_t
template <typename Fn>
EnableForArgTypes<Fn, int64_t, int64_t> invokeForKeyValue(
    Fn fn, const folly::dynamic& k, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }
// int64_t, bool
template <typename Fn>
EnableForArgTypes<Fn, int64_t, bool> invokeForKeyValue(
    Fn fn, const folly::dynamic& k, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }
// int64_t, double
template <typename Fn>
EnableForArgTypes<Fn, int64_t, double> invokeForKeyValue(
    Fn fn, const folly::dynamic& k, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }
// int64_t, std::string
template <typename Fn>
EnableForArgTypes<Fn, int64_t, std::string> invokeForKeyValue(
    Fn fn, const folly::dynamic& k, const folly::dynamic& v) { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail

template <typename Fn>
void DynamicParser::optional(const folly::dynamic& key, Fn fn) { __builtin_trap() /* STUB: not implemented */; }

//
// Implementation of DynamicParser template & inline methods.
//

template <typename Fn>
void DynamicParser::required(const folly::dynamic& key, Fn fn) { __builtin_trap() /* STUB: not implemented */; }

template <typename Fn>
void DynamicParser::objectItems(Fn fn) { __builtin_trap() /* STUB: not implemented */; }

template <typename Fn>
void DynamicParser::arrayItems(Fn fn) { __builtin_trap() /* STUB: not implemented */; }

template <typename Fn>
void DynamicParser::wrapError(const folly::dynamic* lookup_k, Fn fn) { __builtin_trap() /* STUB: not implemented */; }

template <typename Fn>
void DynamicParser::parse(
    const folly::dynamic& k, const folly::dynamic& v, Fn fn) { __builtin_trap() /* STUB: not implemented */; }

inline const folly::dynamic& DynamicParser::ParserStack::key() const { __builtin_trap() /* STUB: not implemented */; }

inline const folly::dynamic& DynamicParser::ParserStack::value() const { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
