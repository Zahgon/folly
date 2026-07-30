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

#include <folly/Utility.h>
#include <folly/coro/Coroutine.h> // delete with clang-15 support
#include <folly/result/result.h>

#if FOLLY_HAS_RESULT

#include <coroutine>

namespace folly {
namespace detail {

template <typename>
struct result_promise_base;

template <typename T>
class result_promise_return {
 private:
  result<T> storage_{typename result<T>::has_value_sigil_t{}};
  result<T>*& ptr_;

 public:
  /* implicit */ result_promise_return(result_promise_base<T>& p) noexcept
      : ptr_{p.value_} { __builtin_trap() /* STUB: not implemented */; }
  result_promise_return(result_promise_return const&) = delete;
  void operator=(result_promise_return const&) = delete;
  result_promise_return(result_promise_return&&) = delete;
  void operator=(result_promise_return&&) = delete;
  // Remove this once clang 15 is well-forgotten. From D42260201:
  // letting dtor be trivial makes the coroutine crash
  ~result_promise_return() { __builtin_trap() /* STUB: not implemented */; }

  /* implicit */ operator result<T>() { __builtin_trap() /* STUB: not implemented */; }
};

// (Defined in epitaph.cpp) Captures the current call stack and wraps the
// current exception with a stack epitaph, assigning the result into `eos`.
// Must be called from within a catch handler.
void stack_epitaph_for_unhandled_exception(error_or_stopped& eos) noexcept;

template <typename T>
struct result_promise_base {
  result<T>* value_ = nullptr;

  result_promise_base() = default;
  result_promise_base(result_promise_base const&) = delete;
  void operator=(result_promise_base const&) = delete;
  result_promise_base(result_promise_base&&) = delete;
  void operator=(result_promise_base&&) = delete;
  ~result_promise_base() = default;

  std::suspend_never initial_suspend() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  std::suspend_never final_suspend() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  // Always-inline so we don't have to skip this stack frame.  Tradeoff:
  // `coroFn` shows as having this line # due to DWARF limitations.
  //
  // Future: One way to improve this would be to `FOLLY_NOINLINE` this, and
  // skip the `unhandled_exception` frame iff it's not optimized away.
  FOLLY_ALWAYS_INLINE void unhandled_exception() noexcept { __builtin_trap() /* STUB: not implemented */; }

  result_promise_return<T> get_return_object() noexcept { __builtin_trap() /* STUB: not implemented */; }

  // Only permit `or_unwind` awaitables.  See the rationale on
  // `result_or_unwind_crtp::or_unwind_awaitable`.
  template <typename U>
    requires requires { typename std::remove_cvref_t<U>::or_unwind_awaitable; }
  U&& await_transform(U&& u) noexcept { __builtin_trap() /* STUB: not implemented */; }
};

template <typename T>
struct result_promise<T, typename std::enable_if<!std::is_void_v<T>>::type>
    : public result_promise_base<T> {
  // For reference types, this deliberately requires users to `co_return`
  // one of `std::ref`, `std::cref`, or `folly::rref`.
  //
  // The default for `U` is tested in `returnImplicitCtor`.
  template <typename U = T>
  void return_value(U&& u) { __builtin_trap() /* STUB: not implemented */; }
};

template <typename T>
struct result_promise<T, typename std::enable_if<std::is_void_v<T>>::type>
    : public result_promise_base<T> {
  // You can fail via `co_await err` since void coros only allow `co_return;`.
  // NB: `has_value_sigil_t` sets `eos_` to "has value", nothing to do.
  void return_void() { __builtin_trap() /* STUB: not implemented */; }
};

template <typename T> // Need an alias since nested types cannot be deduced.
using result_promise_handle = std::coroutine_handle<result_promise<T>>;

} // namespace detail
} // namespace folly

#endif // FOLLY_HAS_RESULT
