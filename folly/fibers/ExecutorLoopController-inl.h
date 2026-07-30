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
#include <thread>
#include <folly/ScopeGuard.h>
#include <folly/futures/Future.h>

namespace folly {
namespace fibers {

inline ExecutorLoopController::ExecutorLoopController(folly::Executor* executor)
    : executor_(executor),
      timeoutManager_(executor_),
      timer_(HHWheelTimer::newTimer(&timeoutManager_)) { __builtin_trap() /* STUB: not implemented */; }

inline ExecutorLoopController::~ExecutorLoopController() { __builtin_trap() /* STUB: not implemented */; }

inline void ExecutorLoopController::setFiberManager(fibers::FiberManager* fm) { __builtin_trap() /* STUB: not implemented */; }

inline void ExecutorLoopController::schedule() { __builtin_trap() /* STUB: not implemented */; }

inline void ExecutorLoopController::runLoop() { __builtin_trap() /* STUB: not implemented */; }

inline void ExecutorLoopController::runEagerFiber(Fiber* fiber) { __builtin_trap() /* STUB: not implemented */; }

inline void ExecutorLoopController::scheduleThreadSafe() { __builtin_trap() /* STUB: not implemented */; }

inline HHWheelTimer* ExecutorLoopController::timer() { __builtin_trap() /* STUB: not implemented */; }

} // namespace fibers
} // namespace folly
