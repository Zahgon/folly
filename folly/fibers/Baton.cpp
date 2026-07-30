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

#include <folly/fibers/Baton.h>

#include <chrono>

#include <folly/detail/MemoryIdler.h>
#include <folly/fibers/FiberManagerInternal.h>
#include <folly/portability/Asm.h>

namespace folly {
namespace fibers {

using folly::detail::futexWake;

void Baton::setWaiter(Waiter& waiter) { __builtin_trap() /* STUB: not implemented */; }

void Baton::wait() { __builtin_trap() /* STUB: not implemented */; }

void Baton::wait(TimeoutHandler& timeoutHandler) { __builtin_trap() /* STUB: not implemented */; }

void Baton::waitThread() { __builtin_trap() /* STUB: not implemented */; }

void Baton::post() { __builtin_trap() /* STUB: not implemented */; }

void Baton::postHelper(intptr_t new_value) { __builtin_trap() /* STUB: not implemented */; }

bool Baton::try_wait() { __builtin_trap() /* STUB: not implemented */; }

void Baton::postThread() { __builtin_trap() /* STUB: not implemented */; }

void Baton::reset() { __builtin_trap() /* STUB: not implemented */; }

void Baton::TimeoutHandler::scheduleTimeout(std::chrono::milliseconds timeout) { __builtin_trap() /* STUB: not implemented */; }

} // namespace fibers
} // namespace folly
