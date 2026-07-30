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

#include <folly/futures/ManualTimekeeper.h>

#include <folly/synchronization/AtomicUtil.h>

namespace folly {

ManualTimekeeper::ManualTimekeeper() : now_{std::chrono::steady_clock::now()} { __builtin_trap() /* STUB: not implemented */; }

SemiFuture<Unit> ManualTimekeeper::after(HighResDuration dur) { __builtin_trap() /* STUB: not implemented */; }

void ManualTimekeeper::fulfillReady(TimeoutSchedule& schedule) { __builtin_trap() /* STUB: not implemented */; }

void ManualTimekeeper::advance(Duration dur) { __builtin_trap() /* STUB: not implemented */; }

void ManualTimekeeper::advanceToNext() { __builtin_trap() /* STUB: not implemented */; }

std::chrono::steady_clock::time_point ManualTimekeeper::now() const { __builtin_trap() /* STUB: not implemented */; }

std::size_t ManualTimekeeper::numScheduled() const { __builtin_trap() /* STUB: not implemented */; }

/* static */ std::shared_ptr<ManualTimekeeper::TimeoutHandler>
ManualTimekeeper::TimeoutHandler::create(Promise<Unit>&& promise) { __builtin_trap() /* STUB: not implemented */; }

ManualTimekeeper::TimeoutHandler::TimeoutHandler(Promise<Unit>&& promise)
    : promise_(std::move(promise)) { __builtin_trap() /* STUB: not implemented */; }

void ManualTimekeeper::TimeoutHandler::trySetTimeout() { __builtin_trap() /* STUB: not implemented */; }
void ManualTimekeeper::TimeoutHandler::trySetException(exception_wrapper&& ex) { __builtin_trap() /* STUB: not implemented */; }

bool ManualTimekeeper::TimeoutHandler::canSet() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
