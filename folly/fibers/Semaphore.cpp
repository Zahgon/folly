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

#include <folly/fibers/Semaphore.h>

namespace folly {
namespace fibers {

bool Semaphore::signalSlow() { __builtin_trap() /* STUB: not implemented */; }

void Semaphore::signal() { __builtin_trap() /* STUB: not implemented */; }

bool Semaphore::waitSlow(Waiter& waiter) { __builtin_trap() /* STUB: not implemented */; }

void Semaphore::wait() { __builtin_trap() /* STUB: not implemented */; }

bool Semaphore::try_wait(Waiter& waiter) { __builtin_trap() /* STUB: not implemented */; }

bool Semaphore::try_wait() { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_HAS_COROUTINES

coro::Task<void> Semaphore::co_wait() { __builtin_trap() /* STUB: not implemented */; }

#endif

namespace {

class FutureWaiter final : public fibers::Baton::Waiter {
 public:
  FutureWaiter() { __builtin_trap() /* STUB: not implemented */; }

  void post() override { __builtin_trap() /* STUB: not implemented */; }

  Semaphore::Waiter semaphoreWaiter;
  folly::Promise<Unit> promise;
};

} // namespace

SemiFuture<Unit> Semaphore::future_wait() { __builtin_trap() /* STUB: not implemented */; }

size_t Semaphore::getCapacity() const { __builtin_trap() /* STUB: not implemented */; }

size_t Semaphore::getAvailableTokens() const { __builtin_trap() /* STUB: not implemented */; }

} // namespace fibers
} // namespace folly
