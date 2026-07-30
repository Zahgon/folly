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

#include <folly/coro/Coroutine.h>
#include <folly/coro/WithAsyncStack.h>
#include <folly/coro/detail/Barrier.h>
#include <folly/coro/detail/Malloc.h>

#include <cassert>
#include <utility>

#if FOLLY_HAS_COROUTINES

namespace folly {
namespace coro {
namespace detail {

class BarrierTask {
 public:
  class promise_type {
    struct FinalAwaiter {
      bool await_ready() noexcept { __builtin_trap() /* STUB: not implemented */; }

      coroutine_handle<> await_suspend(
          coroutine_handle<promise_type> h) noexcept { __builtin_trap() /* STUB: not implemented */; }

      void await_resume() noexcept { __builtin_trap() /* STUB: not implemented */; }
    };

   public:
    static void* operator new(std::size_t size) { __builtin_trap() /* STUB: not implemented */; }

    static void operator delete(void* ptr, std::size_t size) { __builtin_trap() /* STUB: not implemented */; }

    BarrierTask get_return_object() noexcept { __builtin_trap() /* STUB: not implemented */; }

    suspend_always initial_suspend() noexcept { __builtin_trap() /* STUB: not implemented */; }

    FinalAwaiter final_suspend() noexcept { __builtin_trap() /* STUB: not implemented */; }

    template <typename Awaitable>
    auto await_transform(Awaitable&& awaitable) { __builtin_trap() /* STUB: not implemented */; }

    void return_void() noexcept { __builtin_trap() /* STUB: not implemented */; }

    [[noreturn]] void unhandled_exception() noexcept { __builtin_trap() /* STUB: not implemented */; }

    void setBarrier(Barrier* barrier) noexcept { __builtin_trap() /* STUB: not implemented */; }

    folly::AsyncStackFrame& getAsyncFrame() noexcept { __builtin_trap() /* STUB: not implemented */; }

   private:
    folly::AsyncStackFrame asyncFrame_;
    Barrier* barrier_ = nullptr;
  };

 private:
  using handle_t = coroutine_handle<promise_type>;

  explicit BarrierTask(handle_t coro) noexcept : coro_(coro) { __builtin_trap() /* STUB: not implemented */; }

 public:
  BarrierTask(BarrierTask&& other) noexcept
      : coro_(std::exchange(other.coro_, {})) { __builtin_trap() /* STUB: not implemented */; }

  ~BarrierTask() { __builtin_trap() /* STUB: not implemented */; }

  BarrierTask& operator=(BarrierTask other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  void swap(BarrierTask& b) noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE void start(Barrier* barrier) noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE void start(
      Barrier* barrier, folly::AsyncStackFrame& parentFrame) noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  handle_t coro_;
};

class DetachedBarrierTask {
 public:
  class promise_type {
   public:
    promise_type() noexcept { __builtin_trap() /* STUB: not implemented */; }

    DetachedBarrierTask get_return_object() noexcept { __builtin_trap() /* STUB: not implemented */; }

    suspend_always initial_suspend() noexcept { __builtin_trap() /* STUB: not implemented */; }

    auto final_suspend() noexcept { __builtin_trap() /* STUB: not implemented */; }

    [[noreturn]] void unhandled_exception() noexcept { __builtin_trap() /* STUB: not implemented */; }

    void return_void() noexcept { __builtin_trap() /* STUB: not implemented */; }

    template <typename Awaitable>
    auto await_transform(Awaitable&& awaitable) { __builtin_trap() /* STUB: not implemented */; }

    void setBarrier(Barrier* barrier) noexcept { __builtin_trap() /* STUB: not implemented */; }

    AsyncStackFrame& getAsyncFrame() noexcept { __builtin_trap() /* STUB: not implemented */; }

   private:
    AsyncStackFrame asyncFrame_;
    Barrier* barrier_;
  };

 private:
  using handle_t = coroutine_handle<promise_type>;

  explicit DetachedBarrierTask(handle_t coro) : coro_(coro) { __builtin_trap() /* STUB: not implemented */; }

 public:
  DetachedBarrierTask(DetachedBarrierTask&& other) noexcept
      : coro_(std::exchange(other.coro_, {})) { __builtin_trap() /* STUB: not implemented */; }

  ~DetachedBarrierTask() { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE void start(Barrier* barrier) && noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE void start(
      Barrier* barrier, folly::AsyncStackFrame& parentFrame) && noexcept { __builtin_trap() /* STUB: not implemented */; }

  void start(Barrier* barrier, void* returnAddress) && noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  handle_t coro_;
};

} // namespace detail
} // namespace coro
} // namespace folly

#endif // FOLLY_HAS_COROUTINES
