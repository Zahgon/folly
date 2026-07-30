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

#include <folly/CancellationToken.h>
#include <folly/Optional.h>
#include <folly/ScopeGuard.h>
#include <folly/lang/New.h>
#include <folly/portability/Memory.h>
#include <folly/synchronization/detail/Sleeper.h>

#include <glog/logging.h>

#include <new>
#include <thread>
#include <tuple>

namespace folly {
namespace detail {

CancellationState::~CancellationState() { __builtin_trap() /* STUB: not implemented */; }

bool CancellationState::tryAddCallback(
    CancellationCallback* callback,
    bool incrementRefCountIfSuccessful) noexcept { __builtin_trap() /* STUB: not implemented */; }

void CancellationState::removeCallback(
    CancellationCallback* callback) noexcept { __builtin_trap() /* STUB: not implemented */; }

bool CancellationState::requestCancellation() noexcept { __builtin_trap() /* STUB: not implemented */; }

void CancellationState::lock() noexcept { __builtin_trap() /* STUB: not implemented */; }

void CancellationState::unlock() noexcept { __builtin_trap() /* STUB: not implemented */; }

void CancellationState::unlockAndIncrementTokenCount() noexcept { __builtin_trap() /* STUB: not implemented */; }

void CancellationState::unlockAndDecrementTokenCount() noexcept { __builtin_trap() /* STUB: not implemented */; }

bool CancellationState::tryLockAndCancelUnlessCancelled() noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename Predicate>
bool CancellationState::tryLock(Predicate predicate) noexcept { __builtin_trap() /* STUB: not implemented */; }

// CTOR EXCEPTION SAFETY: In case the `CancellationCallback` ctors below
// throw, we increment `callbackEnd_` as we go.  This ensures that the dtor
// unwinds only the ctors that succeeded.

MergingCancellationState::MergingCancellationState()
    : CancellationState(MergingCancellationStateTag{}),
      callbackEnd_(reinterpret_cast<CancellationCallback*>(this + 1)) { __builtin_trap() /* STUB: not implemented */; }

MergingCancellationState::MergingCancellationState(
    CopyTag, size_t nCopy, const CancellationToken** copyToks)
    : MergingCancellationState() { __builtin_trap() /* STUB: not implemented */; }

MergingCancellationState::MergingCancellationState(
    MoveTag, size_t nMove, CancellationToken** moveToks)
    : MergingCancellationState() { __builtin_trap() /* STUB: not implemented */; }

MergingCancellationState::MergingCancellationState(
    CopyMoveTag,
    size_t nCopy,
    const CancellationToken** copyToks,
    size_t nMove,
    CancellationToken** moveToks)
    : MergingCancellationState(CopyTag{}, nCopy, copyToks) { __builtin_trap() /* STUB: not implemented */; }

namespace {
template <typename... Args>
auto allocAndConstructMergingState(size_t n, Args&&... ctorArgs) { __builtin_trap() /* STUB: not implemented */; }
} // namespace

CancellationStateTokenPtr MergingCancellationState::createCopy(
    size_t nCopy, const CancellationToken** copyToks) { __builtin_trap() /* STUB: not implemented */; }
CancellationStateTokenPtr MergingCancellationState::createMove(
    size_t nMove, CancellationToken** moveToks) { __builtin_trap() /* STUB: not implemented */; }
CancellationStateTokenPtr MergingCancellationState::createCopyMove(
    size_t nCopy,
    const CancellationToken** copyToks,
    size_t nMove,
    CancellationToken** moveToks) { __builtin_trap() /* STUB: not implemented */; }

MergingCancellationState::~MergingCancellationState() { __builtin_trap() /* STUB: not implemented */; }

void MergingCancellationState::destroy() noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

} // namespace folly
