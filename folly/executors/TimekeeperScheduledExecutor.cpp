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

#include <folly/executors/TimekeeperScheduledExecutor.h>

#include <folly/futures/Future.h>

namespace folly {

/* static */ Executor::KeepAlive<TimekeeperScheduledExecutor>
TimekeeperScheduledExecutor::create(
    Executor::KeepAlive<> parent,
    Function<std::shared_ptr<Timekeeper>()> getTimekeeper) { __builtin_trap() /* STUB: not implemented */; }

void TimekeeperScheduledExecutor::run(Func func) { __builtin_trap() /* STUB: not implemented */; }

void TimekeeperScheduledExecutor::add(Func func) { __builtin_trap() /* STUB: not implemented */; }

void TimekeeperScheduledExecutor::scheduleAt(
    Func&& func, ScheduledExecutor::TimePoint const& t) { __builtin_trap() /* STUB: not implemented */; }

bool TimekeeperScheduledExecutor::keepAliveAcquire() noexcept { __builtin_trap() /* STUB: not implemented */; }

void TimekeeperScheduledExecutor::keepAliveRelease() noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
