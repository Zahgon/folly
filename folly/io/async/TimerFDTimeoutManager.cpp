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

#include <folly/io/async/TimerFDTimeoutManager.h>

namespace folly {
// TimerFDTimeoutManager
TimerFDTimeoutManager::TimerFDTimeoutManager(folly::EventBase* eventBase)
    : TimerFD(eventBase) { __builtin_trap() /* STUB: not implemented */; }

TimerFDTimeoutManager::~TimerFDTimeoutManager() { __builtin_trap() /* STUB: not implemented */; }

void TimerFDTimeoutManager::onTimeout() noexcept { __builtin_trap() /* STUB: not implemented */; }

void TimerFDTimeoutManager::scheduleTimeout(
    Callback* callback, std::chrono::microseconds timeout) { __builtin_trap() /* STUB: not implemented */; }

bool TimerFDTimeoutManager::cancelTimeout(Callback* callback) { __builtin_trap() /* STUB: not implemented */; }

size_t TimerFDTimeoutManager::cancelAll() { __builtin_trap() /* STUB: not implemented */; }

size_t TimerFDTimeoutManager::count() const { __builtin_trap() /* STUB: not implemented */; }

void TimerFDTimeoutManager::processExpiredTimers() { __builtin_trap() /* STUB: not implemented */; }

void TimerFDTimeoutManager::scheduleNextTimer() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
