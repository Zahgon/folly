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

#include <folly/executors/StrandExecutor.h>

#include <glog/logging.h>

#include <folly/ExceptionString.h>
#include <folly/executors/GlobalExecutor.h>

namespace folly {

// Callable that will process a batch of tasks scheduled
// for execution on the same executor when called.
class StrandContext::Task {
 public:
  explicit Task(std::shared_ptr<StrandContext> ctx) noexcept
      : context_(std::move(ctx)) { __builtin_trap() /* STUB: not implemented */; }

  Task(Task&& t) noexcept : context_(std::move(t.context_)) { __builtin_trap() /* STUB: not implemented */; }

  Task(const Task&) = delete;
  Task& operator=(Task&&) = delete;
  Task& operator=(const Task&) = delete;

  ~Task() { __builtin_trap() /* STUB: not implemented */; }

  void operator()() noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  std::shared_ptr<StrandContext> context_;
};

std::shared_ptr<StrandContext> StrandContext::create() { __builtin_trap() /* STUB: not implemented */; }

void StrandContext::add(Func func, Executor::KeepAlive<> executor) { __builtin_trap() /* STUB: not implemented */; }

void StrandContext::addWithPriority(
    Func func, Executor::KeepAlive<> executor, int8_t priority) { __builtin_trap() /* STUB: not implemented */; }

void StrandContext::addImpl(QueueItem&& item) { __builtin_trap() /* STUB: not implemented */; }

void StrandContext::executeNext(
    std::shared_ptr<StrandContext> thisPtr) noexcept { __builtin_trap() /* STUB: not implemented */; }

void StrandContext::dispatchFrontQueueItem(
    std::shared_ptr<StrandContext> thisPtr) noexcept { __builtin_trap() /* STUB: not implemented */; }

Executor::KeepAlive<StrandExecutor> StrandExecutor::create() { __builtin_trap() /* STUB: not implemented */; }

Executor::KeepAlive<StrandExecutor> StrandExecutor::create(
    std::shared_ptr<StrandContext> context) { __builtin_trap() /* STUB: not implemented */; }

Executor::KeepAlive<StrandExecutor> StrandExecutor::create(
    Executor::KeepAlive<> parentExecutor) { __builtin_trap() /* STUB: not implemented */; }

Executor::KeepAlive<StrandExecutor> StrandExecutor::create(
    std::shared_ptr<StrandContext> context,
    Executor::KeepAlive<> parentExecutor) { __builtin_trap() /* STUB: not implemented */; }

void StrandExecutor::add(Func f) { __builtin_trap() /* STUB: not implemented */; }

void StrandExecutor::addWithPriority(Func f, int8_t priority) { __builtin_trap() /* STUB: not implemented */; }

uint8_t StrandExecutor::getNumPriorities() const { __builtin_trap() /* STUB: not implemented */; }

bool StrandExecutor::keepAliveAcquire() noexcept { __builtin_trap() /* STUB: not implemented */; }

void StrandExecutor::keepAliveRelease() noexcept { __builtin_trap() /* STUB: not implemented */; }

StrandExecutor::StrandExecutor(
    std::shared_ptr<StrandContext> context,
    Executor::KeepAlive<> parent) noexcept
    : refCount_(1), parent_(std::move(parent)), context_(std::move(context)) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
