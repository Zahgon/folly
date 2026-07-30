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

#include <folly/ScopeGuard.h>
#include <folly/Try.h>
#include <folly/coro/Coroutine.h>
#include <folly/coro/WithAsyncStack.h>
#include <folly/coro/detail/Malloc.h>
#include <folly/lang/Assume.h>
#include <folly/tracing/AsyncStack.h>

#include <cassert>
#include <utility>

#if FOLLY_HAS_COROUTINES

namespace folly {
namespace coro {
namespace detail {

/// InlineTask<T> is a coroutine-return type where the coroutine is launched
/// inline in the current execution context when it is co_awaited and the
/// task's continuation is launched inline in the execution context that the
/// task completed on.
///
/// This task type is primarily intended as a building block for certain
/// coroutine operators. It is not intended for general use in application
/// code or in library interfaces exposed to library code as it can easily be
/// abused to accidentally run logic on the wrong execution context.
///
/// For this reason, the InlineTask<T> type has been placed inside the
/// folly::coro::detail namespace to discourage general usage.
template <typename T>
class InlineTask;

class InlineTaskPromiseBase {
  struct FinalAwaiter {
    bool await_ready() noexcept { __builtin_trap() /* STUB: not implemented */; }

    template <typename Promise>
    coroutine_handle<> await_suspend(coroutine_handle<Promise> h) noexcept { __builtin_trap() /* STUB: not implemented */; }

    void await_resume() noexcept { __builtin_trap() /* STUB: not implemented */; }
  };

 protected:
  InlineTaskPromiseBase() noexcept = default;

  InlineTaskPromiseBase(const InlineTaskPromiseBase&) = delete;
  InlineTaskPromiseBase(InlineTaskPromiseBase&&) = delete;
  InlineTaskPromiseBase& operator=(const InlineTaskPromiseBase&) = delete;
  InlineTaskPromiseBase& operator=(InlineTaskPromiseBase&&) = delete;

 public:
  static void* operator new(std::size_t size) { __builtin_trap() /* STUB: not implemented */; }

  static void operator delete(void* ptr, std::size_t size) { __builtin_trap() /* STUB: not implemented */; }

  suspend_always initial_suspend() noexcept { __builtin_trap() /* STUB: not implemented */; }

  auto final_suspend() noexcept { __builtin_trap() /* STUB: not implemented */; }

  void set_continuation(coroutine_handle<> continuation) noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  coroutine_handle<> continuation_;
};

template <typename T>
class InlineTaskPromise : public InlineTaskPromiseBase {
 public:
  static_assert(
      std::is_move_constructible<T>::value,
      "InlineTask<T> only supports types that are move-constructible.");
  static_assert(
      !std::is_rvalue_reference<T>::value, "InlineTask<T&&> is not supported");

  InlineTaskPromise() noexcept = default;

  ~InlineTaskPromise() = default;

  InlineTask<T> get_return_object() noexcept;

  template <
      typename Value = T,
      std::enable_if_t<std::is_convertible<Value&&, T>::value, int> = 0>
  void return_value(Value&& value) noexcept(
      std::is_nothrow_constructible<T, Value&&>::value) { __builtin_trap() /* STUB: not implemented */; }

  void unhandled_exception() noexcept { __builtin_trap() /* STUB: not implemented */; }

  T result() { __builtin_trap() /* STUB: not implemented */; }

 private:
  // folly::Try<T> doesn't support storing reference types so we store a
  // std::reference_wrapper instead.
  using StorageType = std::conditional_t<
      std::is_lvalue_reference<T>::value,
      std::reference_wrapper<std::remove_reference_t<T>>,
      T>;

  folly::Try<StorageType> result_;
};

template <>
class InlineTaskPromise<void> : public InlineTaskPromiseBase {
 public:
  InlineTaskPromise() noexcept = default;

  InlineTask<void> get_return_object() noexcept;

  void return_void() noexcept { __builtin_trap() /* STUB: not implemented */; }

  void unhandled_exception() noexcept { __builtin_trap() /* STUB: not implemented */; }

  void result() { __builtin_trap() /* STUB: not implemented */; }

 private:
  folly::Try<void> result_;
};

template <typename T>
class InlineTask {
 public:
  using promise_type = detail::InlineTaskPromise<T>;

 private:
  using handle_t = coroutine_handle<promise_type>;

 public:
  InlineTask(InlineTask&& other) noexcept
      : coro_(std::exchange(other.coro_, {})) { __builtin_trap() /* STUB: not implemented */; }

  ~InlineTask() { __builtin_trap() /* STUB: not implemented */; }

  class Awaiter {
   public:
    ~Awaiter() { __builtin_trap() /* STUB: not implemented */; }

    bool await_ready() noexcept { __builtin_trap() /* STUB: not implemented */; }

    handle_t await_suspend(coroutine_handle<> awaitingCoroutine) noexcept { __builtin_trap() /* STUB: not implemented */; }

    T await_resume() { __builtin_trap() /* STUB: not implemented */; }

   private:
    friend class InlineTask<T>;
    explicit Awaiter(handle_t coro) noexcept : coro_(coro) { __builtin_trap() /* STUB: not implemented */; }
    handle_t coro_;
  };

  Awaiter operator co_await() && { __builtin_trap() /* STUB: not implemented */; }

 private:
  friend class InlineTaskPromise<T>;
  explicit InlineTask(handle_t coro) noexcept : coro_(coro) { __builtin_trap() /* STUB: not implemented */; }
  handle_t coro_;
};

template <typename T>
inline InlineTask<T> InlineTaskPromise<T>::get_return_object() noexcept { __builtin_trap() /* STUB: not implemented */; }

inline InlineTask<void> InlineTaskPromise<void>::get_return_object() noexcept { __builtin_trap() /* STUB: not implemented */; }

/// InlineTaskDetached is a coroutine-return type where the coroutine is
/// launched in the current execution context when it is created and the
/// task's continuation is launched inline in the execution context that the
/// task completed on.
///
/// This task type is primarily intended as a building block for certain
/// coroutine operators. It is not intended for general use in application
/// code or in library interfaces exposed to library code as it can easily be
/// abused to accidentally run logic on the wrong execution context.
///
/// For this reason, the InlineTaskDetached type has been placed inside the
/// folly::coro::detail namespace to discourage general usage.
struct InlineTaskDetached {
  class promise_type {
    struct FinalAwaiter {
      bool await_ready() noexcept { __builtin_trap() /* STUB: not implemented */; }
      void await_suspend(coroutine_handle<promise_type> h) noexcept { __builtin_trap() /* STUB: not implemented */; }
      [[noreturn]] void await_resume() noexcept { __builtin_trap() /* STUB: not implemented */; }
    };

   public:
    static void* operator new(std::size_t size) { __builtin_trap() /* STUB: not implemented */; }

    static void operator delete(void* ptr, std::size_t size) { __builtin_trap() /* STUB: not implemented */; }

    promise_type() noexcept { __builtin_trap() /* STUB: not implemented */; }

    InlineTaskDetached get_return_object() noexcept { __builtin_trap() /* STUB: not implemented */; }

    suspend_always initial_suspend() noexcept { __builtin_trap() /* STUB: not implemented */; }

    FinalAwaiter final_suspend() noexcept { __builtin_trap() /* STUB: not implemented */; }

    void return_void() noexcept { __builtin_trap() /* STUB: not implemented */; }

    [[noreturn]] void unhandled_exception() noexcept { __builtin_trap() /* STUB: not implemented */; }

    template <typename Awaitable>
    decltype(auto) await_transform(Awaitable&& awaitable) { __builtin_trap() /* STUB: not implemented */; }

    folly::AsyncStackFrame& getAsyncFrame() noexcept { __builtin_trap() /* STUB: not implemented */; }

   private:
    folly::AsyncStackFrame asyncFrame_;
  };

  InlineTaskDetached(InlineTaskDetached&& other) noexcept
      : coro_(std::exchange(other.coro_, {})) { __builtin_trap() /* STUB: not implemented */; }

  ~InlineTaskDetached() { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE void start() noexcept { __builtin_trap() /* STUB: not implemented */; }

  void start(void* returnAddress) noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  explicit InlineTaskDetached(coroutine_handle<promise_type> h) noexcept
      : coro_(h) { __builtin_trap() /* STUB: not implemented */; }

  coroutine_handle<promise_type> coro_;
};

} // namespace detail
} // namespace coro
} // namespace folly

#endif // FOLLY_HAS_COROUTINES
