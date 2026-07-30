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

#include <folly/coro/SharedMutex.h>

#if FOLLY_HAS_COROUTINES

using namespace folly::coro;

SharedMutexFair::~SharedMutexFair() { __builtin_trap() /* STUB: not implemented */; }

bool SharedMutexFair::try_lock() noexcept { __builtin_trap() /* STUB: not implemented */; }

bool SharedMutexFair::try_lock_shared() noexcept { __builtin_trap() /* STUB: not implemented */; }

bool SharedMutexFair::try_lock_upgrade() noexcept { __builtin_trap() /* STUB: not implemented */; }

bool SharedMutexFair::try_unlock_upgrade_and_lock() noexcept { __builtin_trap() /* STUB: not implemented */; }

void SharedMutexFair::unlock() noexcept { __builtin_trap() /* STUB: not implemented */; }

void SharedMutexFair::unlock_shared() noexcept { __builtin_trap() /* STUB: not implemented */; }

void SharedMutexFair::unlock_upgrade() noexcept { __builtin_trap() /* STUB: not implemented */; }

// `getWaitersToResume` can sometimes perform long reader scan to
// find readers to resume. But the amortized cost of it is still O(1),
// as we never scan the same waiter more than once (except the head).
SharedMutexFair::LockAwaiterBase* SharedMutexFair::getWaitersToResume(
    SharedMutexFair::State& state, LockType prevLockType) noexcept { __builtin_trap() /* STUB: not implemented */; }

void SharedMutexFair::resumeWaiters(LockAwaiterBase* awaiters) noexcept { __builtin_trap() /* STUB: not implemented */; }

// Scan for a run of SHARED and UPGRADE lock types and return the next
// waiter
SharedMutexFair::LockAwaiterBase* SharedMutexFair::scanReadersAndUpgrader(
    SharedMutexFair::LockAwaiterBase* head,
    SharedMutexFair::State& lockedState,
    LockType prevLockType) noexcept { __builtin_trap() /* STUB: not implemented */; }
#endif
