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

#include <folly/executors/ThreadedRepeatingFunctionRunner.h>

#include <iostream>

#include <folly/system/ThreadName.h>

#include <glog/logging.h>

namespace folly {

ThreadedRepeatingFunctionRunner::ThreadedRepeatingFunctionRunner() = default;

ThreadedRepeatingFunctionRunner::~ThreadedRepeatingFunctionRunner() { __builtin_trap() /* STUB: not implemented */; }

void ThreadedRepeatingFunctionRunner::stop() { __builtin_trap() /* STUB: not implemented */; }

bool ThreadedRepeatingFunctionRunner::stopImpl() { __builtin_trap() /* STUB: not implemented */; }

void ThreadedRepeatingFunctionRunner::add(
    std::string name, RepeatingFn fn, std::chrono::milliseconds initialSleep) { __builtin_trap() /* STUB: not implemented */; }

bool ThreadedRepeatingFunctionRunner::waitFor(
    std::chrono::milliseconds duration) noexcept { __builtin_trap() /* STUB: not implemented */; }

void ThreadedRepeatingFunctionRunner::executeInLoop(
    RepeatingFn fn, std::chrono::milliseconds initialSleep) noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
