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

#include <folly/Executor.h>

#include <stdexcept>

#include <glog/logging.h>

#include <folly/ExceptionString.h>
#include <folly/Portability.h>
#include <folly/lang/Exception.h>

namespace folly {

void Executor::invokeCatchingExnsLog(char const* const prefix) noexcept { __builtin_trap() /* STUB: not implemented */; }

void Executor::addWithPriority(Func, int8_t /* priority */) { __builtin_trap() /* STUB: not implemented */; }

bool Executor::keepAliveAcquire() noexcept { __builtin_trap() /* STUB: not implemented */; }

void Executor::keepAliveRelease() noexcept { __builtin_trap() /* STUB: not implemented */; }

// Base case of permitting with no termination to avoid nullptr tests
static ExecutorBlockingList emptyList{nullptr, {false, false, nullptr, {}}};

thread_local ExecutorBlockingList* executor_blocking_list = &emptyList;

Optional<ExecutorBlockingContext> getExecutorBlockingContext() noexcept { __builtin_trap() /* STUB: not implemented */; }

ExecutorBlockingGuard::ExecutorBlockingGuard(PermitTag) noexcept { __builtin_trap() /* STUB: not implemented */; }

ExecutorBlockingGuard::ExecutorBlockingGuard(
    TrackTag, Executor* ex, StringPiece tag) noexcept { __builtin_trap() /* STUB: not implemented */; }

ExecutorBlockingGuard::ExecutorBlockingGuard(
    ProhibitTag, Executor* ex, StringPiece tag) noexcept { __builtin_trap() /* STUB: not implemented */; }

ExecutorBlockingGuard::~ExecutorBlockingGuard() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
