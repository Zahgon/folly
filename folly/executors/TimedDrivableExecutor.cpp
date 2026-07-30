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

#include <folly/executors/TimedDrivableExecutor.h>

#include <cstring>
#include <ctime>
#include <string>
#include <tuple>

namespace folly {

TimedDrivableExecutor::TimedDrivableExecutor() = default;

TimedDrivableExecutor::~TimedDrivableExecutor() noexcept { __builtin_trap() /* STUB: not implemented */; }

void TimedDrivableExecutor::add(Func callback) { __builtin_trap() /* STUB: not implemented */; }

void TimedDrivableExecutor::drive() noexcept { __builtin_trap() /* STUB: not implemented */; }

bool TimedDrivableExecutor::try_drive() noexcept { __builtin_trap() /* STUB: not implemented */; }

size_t TimedDrivableExecutor::run() noexcept { __builtin_trap() /* STUB: not implemented */; }

size_t TimedDrivableExecutor::drain() noexcept { __builtin_trap() /* STUB: not implemented */; }

void TimedDrivableExecutor::wait() noexcept { __builtin_trap() /* STUB: not implemented */; }

bool TimedDrivableExecutor::try_wait() noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
