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

#include <folly/Try.h>
#include <folly/coro/Coroutine.h>
#include <folly/coro/Task.h>
#include <folly/coro/Traits.h>
#include <folly/coro/ViaIfAsync.h>
#include <folly/coro/WithAsyncStack.h>
#include <folly/coro/detail/Malloc.h>
#include <folly/coro/detail/Traits.h>
#include <folly/executors/ManualExecutor.h>
#include <folly/executors/SequencedExecutor.h>
#include <folly/fibers/Baton.h>
#include <folly/lang/MustUseImmediately.h>
#include <folly/synchronization/Baton.h>
#include <folly/tracing/AsyncStack.h>

#include <cassert>
#include <deque>
#include <exception>
#include <type_traits>
#include <utility>

#if FOLLY_HAS_COROUTINES

namespace folly {
namespace coro {

namespace detail {

template <typename T>
class BlockingWaitTask;

class BlockingWaitPromiseBase {
  struct FinalAwaiter {
    bool await_ready() noexcept { __builtin_trap() /* STUB: not implemented */; }
    template <typename Promise>
    void await_suspend(coroutine_handle<Promise> coro) noexcept { __builtin_trap() /* STUB: not implemented */; }
    void await_resume() noexcept { __builtin_trap() /* STUB: not implemented */; }
  };

 public:
  BlockingWaitPromiseBase() noexcept = default;

  static void* operator new(std::size_t size) { __builtin_trap() /* STUB: not implemented */; }

  static void operator delete(void* ptr, std::size_t size) { __builtin_trap() /* STUB: not implemented */; }

  suspend_always initial_suspend() { __builtin_trap() /* STUB: not implemented */; }

  FinalAwaiter final_suspend() noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename Awaitable>
  decltype(auto) await_transform(Awaitable&& awaitable) { __builtin_trap() /* STUB: not implemented */; }

  bool done() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  void wait() noexcept { __builtin_trap() /* STUB: not implemented */; }

  folly::AsyncStackFrame& getAsyncFrame() noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  folly::fibers::Baton baton_;
  folly::AsyncStackFrame asyncFrame_;
};

template <typename T>
class BlockingWaitPromise final : public BlockingWaitPromiseBase {
 public:
  BlockingWaitPromise() noexcept = default;

  ~BlockingWaitPromise() = default;

  BlockingWaitTask<T> get_return_object() noexcept;

  void unhandled_exception() noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename U = T>
    requires std::is_convertible_v<U, T>
  void return_value(U&& value) noexcept(
      std::is_nothrow_constructible<T, U&&>::value) { __builtin_trap() /* STUB: not implemented */; }

  void setTry(folly::Try<T>* result) noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  folly::Try<T>* result_;
};

template <typename T>
class BlockingWaitPromise<T&> final : public BlockingWaitPromiseBase {
 public:
  BlockingWaitPromise() noexcept = default;

  ~BlockingWaitPromise() = default;

  BlockingWaitTask<T&> get_return_object() noexcept;

  void unhandled_exception() noexcept { __builtin_trap() /* STUB: not implemented */; }

  auto yield_value(T&& value) noexcept { __builtin_trap() /* STUB: not implemented */; }

  auto yield_value(T& value) noexcept { __builtin_trap() /* STUB: not implemented */; }

  void return_void() { __builtin_trap() /* STUB: not implemented */; }

  void setTry(folly::Try<std::reference_wrapper<T>>* result) noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  folly::Try<std::reference_wrapper<T>>* result_;
};

template <>
class BlockingWaitPromise<void> final : public BlockingWaitPromiseBase {
 public:
  BlockingWaitPromise() = default;

  BlockingWaitTask<void> get_return_object() noexcept;

  void return_void() noexcept { __builtin_trap() /* STUB: not implemented */; }

  void unhandled_exception() noexcept { __builtin_trap() /* STUB: not implemented */; }

  void setTry(folly::Try<void>* result) noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  folly::Try<void>* result_;
};

template <typename T>
class BlockingWaitTask {
 public:
  using promise_type = BlockingWaitPromise<T>;
  using handle_t = coroutine_handle<promise_type>;

  explicit BlockingWaitTask(handle_t coro) noexcept : coro_(coro) { __builtin_trap() /* STUB: not implemented */; }

  BlockingWaitTask(BlockingWaitTask&& other) noexcept
      : coro_(std::exchange(other.coro_, {})) { __builtin_trap() /* STUB: not implemented */; }

  BlockingWaitTask& operator=(BlockingWaitTask&& other) noexcept = delete;

  ~BlockingWaitTask() { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE T get(folly::AsyncStackFrame& parentFrame) && { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE T getVia(
      folly::DrivableExecutor* executor,
      folly::AsyncStackFrame& parentFrame) && { __builtin_trap() /* STUB: not implemented */; }

 private:
  handle_t coro_;
};

template <typename T>
inline BlockingWaitTask<T>
BlockingWaitPromise<T>::get_return_object() noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline BlockingWaitTask<T&>
BlockingWaitPromise<T&>::get_return_object() noexcept { __builtin_trap() /* STUB: not implemented */; }

inline BlockingWaitTask<void>
BlockingWaitPromise<void>::get_return_object() noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename Awaitable, typename Result = await_result_t<Awaitable>>
  requires std::is_void_v<Result>
BlockingWaitTask<void> makeRefBlockingWaitTask(Awaitable&& awaitable) { __builtin_trap() /* STUB: not implemented */; }

template <typename Awaitable, typename Result = await_result_t<Awaitable>>
  requires(!std::is_void_v<Result>)
auto makeRefBlockingWaitTask(Awaitable&& awaitable)
    -> BlockingWaitTask<std::add_lvalue_reference_t<Result>> { __builtin_trap() /* STUB: not implemented */; }

class BlockingWaitExecutor final
    : public folly::DrivableExecutor,
      public SequencedExecutor {
 public:
  ~BlockingWaitExecutor() override { __builtin_trap() /* STUB: not implemented */; }

  void add(Func func) override { __builtin_trap() /* STUB: not implemented */; }

  void drive() override { __builtin_trap() /* STUB: not implemented */; }

 private:
  bool keepAliveAcquire() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void keepAliveRelease() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  struct BlockingWaitTaskInfo {
    Func func;
    std::shared_ptr<folly::RequestContext> rctx;
    BlockingWaitTaskInfo(Func f, std::shared_ptr<folly::RequestContext> r)
        : func(std::move(f)), rctx(std::move(r)) { __builtin_trap() /* STUB: not implemented */; }
  };

  folly::Synchronized<std::deque<BlockingWaitTaskInfo>> queue_;
  fibers::Baton baton_;

  std::atomic<ssize_t> keepAliveCount_{0};
};

} // namespace detail

/// blocking_wait_fn
///
/// Awaits co_awaits the passed awaitable and blocks the current thread until
/// the await operation completes.
///
/// Useful for launching an asynchronous operation from the top-level main()
/// function or from unit-tests.
///
/// WARNING:
/// Avoid using this function within any code that might run on the thread
/// of an executor as this can potentially lead to deadlock if the operation
/// you are waiting on needs to do some work on that executor in order to
/// complete.
struct blocking_wait_fn {
  template <typename Awaitable>
  FOLLY_NOINLINE auto operator()(Awaitable&& awaitable) const
      -> detail::decay_rvalue_reference_t<await_result_t<Awaitable>> { __builtin_trap() /* STUB: not implemented */; }

  template <typename SemiAwaitable>
    requires(!folly::ext::must_use_immediately_v<SemiAwaitable>)
  FOLLY_NOINLINE auto operator()(
      SemiAwaitable&& awaitable, folly::DrivableExecutor* executor) const
      -> detail::decay_rvalue_reference_t<semi_await_result_t<SemiAwaitable>> { __builtin_trap() /* STUB: not implemented */; }
  template <typename SemiAwaitable>
    requires folly::ext::must_use_immediately_v<SemiAwaitable>
  FOLLY_NOINLINE auto operator()(
      SemiAwaitable awaitable, folly::DrivableExecutor* executor) const
      -> detail::decay_rvalue_reference_t<semi_await_result_t<SemiAwaitable>> { __builtin_trap() /* STUB: not implemented */; }

  template <typename SemiAwaitable>
    requires(
        !is_awaitable_v<SemiAwaitable> &&
        !folly::ext::must_use_immediately_v<SemiAwaitable>)
  auto operator()(SemiAwaitable&& awaitable) const
      -> detail::decay_rvalue_reference_t<semi_await_result_t<SemiAwaitable>> { __builtin_trap() /* STUB: not implemented */; }
  template <typename SemiAwaitable>
    requires(
        !is_awaitable_v<SemiAwaitable> &&
        folly::ext::must_use_immediately_v<SemiAwaitable>)
  auto operator()(SemiAwaitable awaitable) const
      -> detail::decay_rvalue_reference_t<semi_await_result_t<SemiAwaitable>> { __builtin_trap() /* STUB: not implemented */; }
};
inline constexpr blocking_wait_fn blocking_wait{};
static constexpr blocking_wait_fn const& blockingWait =
    blocking_wait; // backcompat

} // namespace coro
} // namespace folly

#endif // FOLLY_HAS_COROUTINES
