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

#include <folly/fibers/SemaphoreBase.h>

namespace folly {
namespace fibers {

bool SemaphoreBase::signalSlow(int64_t tokens) { __builtin_trap() /* STUB: not implemented */; }

bool SemaphoreBase::waitSlow(Waiter& waiter, int64_t tokens) { __builtin_trap() /* STUB: not implemented */; }

void SemaphoreBase::wait_common(int64_t tokens) { __builtin_trap() /* STUB: not implemented */; }

bool SemaphoreBase::try_wait_common(Waiter& waiter, int64_t tokens) { __builtin_trap() /* STUB: not implemented */; }

bool SemaphoreBase::try_wait_common(int64_t tokens) { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_HAS_COROUTINES

coro::Task<void> SemaphoreBase::co_wait_common(int64_t tokens) { __builtin_trap() /* STUB: not implemented */; }

#endif

namespace {

class FutureWaiter final : public fibers::Baton::Waiter {
 public:
  explicit FutureWaiter(int64_t tokens) : semaphoreWaiter(tokens) { __builtin_trap() /* STUB: not implemented */; }

  void post() override { __builtin_trap() /* STUB: not implemented */; }

  SemaphoreBase::Waiter semaphoreWaiter;
  folly::Promise<Unit> promise;
};

} // namespace

SemiFuture<Unit> SemaphoreBase::future_wait_common(int64_t tokens) { __builtin_trap() /* STUB: not implemented */; }

size_t SemaphoreBase::getCapacity() const { __builtin_trap() /* STUB: not implemented */; }

size_t SemaphoreBase::getAvailableTokens() const { __builtin_trap() /* STUB: not implemented */; }

} // namespace fibers
} // namespace folly
