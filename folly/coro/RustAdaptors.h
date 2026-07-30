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

#include <folly/CancellationToken.h>
#include <folly/Executor.h>
#include <folly/Optional.h>
#include <folly/coro/AsyncGenerator.h>
#include <folly/coro/Task.h>
#include <folly/futures/Future.h>
#include <folly/synchronization/Baton.h>

#if FOLLY_HAS_COROUTINES

namespace folly {
namespace coro {

template <typename T>
class PollFuture final : private Executor {
 public:
  using Poll = Optional<lift_unit_t<T>>;
  using Waker = Function<void()>;

  explicit PollFuture(Task<T> task) { __builtin_trap() /* STUB: not implemented */; }

  explicit PollFuture(SemiFuture<lift_unit_t<T>> future) { __builtin_trap() /* STUB: not implemented */; }

  ~PollFuture() override { __builtin_trap() /* STUB: not implemented */; }

  PollFuture(const PollFuture&) = delete;
  PollFuture& operator=(const PollFuture&) = delete;
  PollFuture(PollFuture&&) = delete;
  PollFuture& operator=(PollFuture&&) = delete;

  Poll poll(Waker waker) { __builtin_trap() /* STUB: not implemented */; }

 private:
  void add(Func func) override { __builtin_trap() /* STUB: not implemented */; }

  bool keepAliveAcquire() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void keepAliveRelease() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  struct QueueAndWaker {
    std::queue<Func> funcs;
    Waker waker;
  };
  Synchronized<QueueAndWaker> queueAndWaker_;
  std::atomic<ssize_t> keepAliveCount_{1};
  Optional<lift_unit_t<T>> result_;
  CancellationSource cancellationSource_;
};

template <typename T>
class PollStream {
 public:
  using Poll = Optional<Optional<T>>;
  using Waker = Function<void()>;

  explicit PollStream(AsyncGenerator<T> asyncGenerator)
      : asyncGenerator_(std::move(asyncGenerator)) { __builtin_trap() /* STUB: not implemented */; }

  Poll poll(Waker waker) { __builtin_trap() /* STUB: not implemented */; }

 private:
  Task<Optional<T>> getNext() { __builtin_trap() /* STUB: not implemented */; }

  AsyncGenerator<T> asyncGenerator_;
  Optional<PollFuture<Optional<T>>> nextFuture_;
};

} // namespace coro
} // namespace folly

#endif // FOLLY_HAS_COROUTINES
