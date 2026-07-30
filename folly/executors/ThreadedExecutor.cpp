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

#include <folly/executors/ThreadedExecutor.h>

#include <chrono>
#include <utility>

#include <glog/logging.h>

#include <folly/ScopeGuard.h>
#include <folly/executors/thread_factory/NamedThreadFactory.h>
#include <folly/system/ThreadName.h>

namespace folly {

ThreadedExecutor::ThreadedExecutor(std::shared_ptr<ThreadFactory> threadFactory)
    : threadFactory_(std::move(threadFactory)),
      controlThread_([this] { control(); }) { __builtin_trap() /* STUB: not implemented */; }

ThreadedExecutor::~ThreadedExecutor() { __builtin_trap() /* STUB: not implemented */; }

void ThreadedExecutor::add(Func func) { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<ThreadFactory> ThreadedExecutor::newDefaultThreadFactory() { __builtin_trap() /* STUB: not implemented */; }

void ThreadedExecutor::work(Func& func) { __builtin_trap() /* STUB: not implemented */; }

void ThreadedExecutor::control() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
