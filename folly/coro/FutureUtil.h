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
#include <folly/coro/Baton.h>
#include <folly/coro/Coroutine.h>
#include <folly/coro/CurrentExecutor.h>
#include <folly/coro/Invoke.h>
#include <folly/coro/Task.h>
#include <folly/coro/Traits.h>
#include <folly/futures/Future.h>

#if FOLLY_HAS_COROUTINES

namespace folly {
namespace coro {

// Converts the given SemiAwaitable to a Task (without starting it)
struct ToTaskFn {
  template <typename SemiAwaitable>
  Task<semi_await_result_t<SemiAwaitable>> operator()(SemiAwaitable a) const { __builtin_trap() /* STUB: not implemented */; }
  template <typename SemiAwaitable>
  Task<semi_await_result_t<SemiAwaitable>> operator()(
      std::reference_wrapper<SemiAwaitable> a) const { __builtin_trap() /* STUB: not implemented */; }
  Task<void> operator()(folly::Future<Unit> a) const { __builtin_trap() /* STUB: not implemented */; }
  Task<void> operator()(folly::SemiFuture<Unit> a) const { __builtin_trap() /* STUB: not implemented */; }
};
inline constexpr ToTaskFn toTask{};

template <typename V>
Task<drop_unit_t<V>> toTaskInterruptOnCancel(folly::Future<V> f) { __builtin_trap() /* STUB: not implemented */; }

template <typename V>
Task<drop_unit_t<V>> toTaskInterruptOnCancel(folly::SemiFuture<V> f) { __builtin_trap() /* STUB: not implemented */; }

// Converts the given SemiAwaitable to a SemiFuture (without starting it)
template <typename SemiAwaitable>
folly::SemiFuture<
    lift_unit_t<semi_await_result_t<remove_reference_wrapper_t<SemiAwaitable>>>>
toSemiFuture(SemiAwaitable&& a) { __builtin_trap() /* STUB: not implemented */; }

// Converts the given SemiAwaitable to a Future, starting it on the Executor
template <typename SemiAwaitable>
folly::Future<
    lift_unit_t<semi_await_result_t<remove_reference_wrapper_t<SemiAwaitable>>>>
toFuture(SemiAwaitable&& a, Executor::KeepAlive<> ex) { __builtin_trap() /* STUB: not implemented */; }

} // namespace coro
} // namespace folly

#endif // FOLLY_HAS_COROUTINES
