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

#include <folly/Memory.h>

namespace folly {
namespace fibers {

inline EventBaseLoopController::EventBaseLoopController() : callback_(*this) { __builtin_trap() /* STUB: not implemented */; }

inline EventBaseLoopController::~EventBaseLoopController() { __builtin_trap() /* STUB: not implemented */; }

inline void EventBaseLoopController::attachEventBase(EventBase& eventBase) { __builtin_trap() /* STUB: not implemented */; }

inline void EventBaseLoopController::attachEventBase(
    VirtualEventBase& eventBase) { __builtin_trap() /* STUB: not implemented */; }

inline void EventBaseLoopController::setFiberManager(FiberManager* fm) { __builtin_trap() /* STUB: not implemented */; }

inline void EventBaseLoopController::schedule() { __builtin_trap() /* STUB: not implemented */; }

inline void EventBaseLoopController::runLoop() { __builtin_trap() /* STUB: not implemented */; }

inline void EventBaseLoopController::runEagerFiber(Fiber* fiber) { __builtin_trap() /* STUB: not implemented */; }

inline void EventBaseLoopController::scheduleThreadSafe() { __builtin_trap() /* STUB: not implemented */; }

inline HHWheelTimer* EventBaseLoopController::timer() { __builtin_trap() /* STUB: not implemented */; }
} // namespace fibers
} // namespace folly
