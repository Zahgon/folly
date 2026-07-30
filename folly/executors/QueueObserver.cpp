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

#include <folly/executors/QueueObserver.h>

namespace {

std::unique_ptr<folly::QueueObserverFactory>
make_queue_observer_factory_fallback(
    const std::string&, size_t, folly::WorkerProvider*) noexcept { __builtin_trap() /* STUB: not implemented */; }

class WorkerKeepAlive : public folly::WorkerProvider::KeepAlive {
 public:
  explicit WorkerKeepAlive(std::shared_lock<folly::SharedMutex> idsLock)
      : threadsExitLock_(std::move(idsLock)) { __builtin_trap() /* STUB: not implemented */; }
  ~WorkerKeepAlive() override { __builtin_trap() /* STUB: not implemented */; }

 private:
  std::shared_lock<folly::SharedMutex> threadsExitLock_;
};

} // namespace

namespace folly {

ThreadIdWorkerProvider::IdsWithKeepAlive
ThreadIdWorkerProvider::collectThreadIds() { __builtin_trap() /* STUB: not implemented */; }

void ThreadIdWorkerProvider::addTid(pid_t tid) { __builtin_trap() /* STUB: not implemented */; }

void ThreadIdWorkerProvider::removeTid(pid_t tid) { __builtin_trap() /* STUB: not implemented */; }

WorkerProvider::KeepAlive::~KeepAlive() { __builtin_trap() /* STUB: not implemented */; }

/* static */ std::unique_ptr<QueueObserverFactory> QueueObserverFactory::make(
    const std::string& context,
    size_t numPriorities,
    WorkerProvider* workerProvider) { __builtin_trap() /* STUB: not implemented */; }
} // namespace folly
