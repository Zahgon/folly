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

#include <exception>
#include <memory>

#include <folly/CancellationToken.h>
#include <folly/Executor.h>
#include <folly/ScopeGuard.h>
#include <folly/coro/Baton.h>
#include <folly/coro/Mutex.h>
#include <folly/coro/Task.h>
#include <folly/coro/ViaIfAsync.h>
#include <folly/coro/WithCancellation.h>
#include <folly/coro/detail/Barrier.h>
#include <folly/coro/detail/BarrierTask.h>
#include <folly/coro/detail/CurrentAsyncFrame.h>
#include <folly/coro/detail/Helpers.h>

#if FOLLY_HAS_COROUTINES

namespace folly {
namespace coro {
namespace detail {

enum class CallbackRecordSelector { Invalid, Value, None, Error };

constexpr inline std::in_place_index_t<0> const callback_record_value{};
constexpr inline std::in_place_index_t<1> const callback_record_none{};
constexpr inline std::in_place_index_t<2> const callback_record_error{};

//
// CallbackRecord records the result of a single invocation of a callback.
//
// This is very related to Try and expected, but this also records None in
// addition to Value and Error results.
//
// When the callback supports multiple overloads of Value then T would be
// something like a variant<tuple<..>, ..>
//
// When the callback supports multiple overloads of Error then all the errors
// are coerced to folly::exception_wrapper
//
template <class T>
class CallbackRecord {
  static void clear(CallbackRecord* that) { __builtin_trap() /* STUB: not implemented */; }
  template <class OtherReference>
  static void convert_variant(
      CallbackRecord* that, const CallbackRecord<OtherReference>& other) { __builtin_trap() /* STUB: not implemented */; }
  template <class OtherReference>
  static void convert_variant(
      CallbackRecord* that, CallbackRecord<OtherReference>&& other) { __builtin_trap() /* STUB: not implemented */; }

 public:
  ~CallbackRecord() { __builtin_trap() /* STUB: not implemented */; }

  CallbackRecord() noexcept : selector_(CallbackRecordSelector::Invalid) { __builtin_trap() /* STUB: not implemented */; }

  template <class V>
  CallbackRecord(const std::in_place_index_t<0>&, V&& v) noexcept(
      std::is_nothrow_constructible_v<T, V>)
      : CallbackRecord() { __builtin_trap() /* STUB: not implemented */; }
  explicit CallbackRecord(const std::in_place_index_t<1>&) noexcept
      : selector_(CallbackRecordSelector::None) { __builtin_trap() /* STUB: not implemented */; }
  CallbackRecord(
      const std::in_place_index_t<2>&, folly::exception_wrapper e) noexcept
      : CallbackRecord() { __builtin_trap() /* STUB: not implemented */; }

  CallbackRecord(CallbackRecord&& other) noexcept(
      std::is_nothrow_move_constructible_v<T>)
      : CallbackRecord() { __builtin_trap() /* STUB: not implemented */; }

  CallbackRecord& operator=(CallbackRecord&& other) noexcept(
      std::is_nothrow_move_constructible_v<T>) { __builtin_trap() /* STUB: not implemented */; }

  template <class U>
  CallbackRecord(CallbackRecord<U>&& other) noexcept(
      std::is_nothrow_constructible_v<T, U>)
      : CallbackRecord() { __builtin_trap() /* STUB: not implemented */; }

  bool hasNone() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool hasError() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  decltype(auto) error() & { __builtin_trap() /* STUB: not implemented */; }

  decltype(auto) error() && { __builtin_trap() /* STUB: not implemented */; }

  decltype(auto) error() const& { __builtin_trap() /* STUB: not implemented */; }

  decltype(auto) error() const&& { __builtin_trap() /* STUB: not implemented */; }

  bool hasValue() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  decltype(auto) value() & { __builtin_trap() /* STUB: not implemented */; }

  decltype(auto) value() && { __builtin_trap() /* STUB: not implemented */; }

  decltype(auto) value() const& { __builtin_trap() /* STUB: not implemented */; }

  decltype(auto) value() const&& { __builtin_trap() /* STUB: not implemented */; }

  explicit operator bool() const noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  union {
    detail::ManualLifetime<T> value_;
    detail::ManualLifetime<folly::exception_wrapper> error_;
  };
  CallbackRecordSelector selector_;
};

template <typename Reference, typename Value, typename GeneratorType>
AsyncGenerator<Reference, Value> mergeImpl(
    folly::Executor::KeepAlive<> executor, GeneratorType sources) { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail

template <typename Reference, typename Value>
AsyncGenerator<Reference, Value> merge(
    folly::Executor::KeepAlive<> executor,
    AsyncGenerator<AsyncGenerator<Reference, Value>&&> sources) { __builtin_trap() /* STUB: not implemented */; }

template <typename Reference, typename Value>
AsyncGenerator<Reference, Value> merge(
    folly::Executor::KeepAlive<> executor,
    AsyncGenerator<AsyncGenerator<Reference, Value>> sources) { __builtin_trap() /* STUB: not implemented */; }

} // namespace coro
} // namespace folly

#endif // FOLLY_HAS_COROUTINES
