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

#include <folly/io/async/MuxIOThreadPoolExecutor.h>

#include <stdexcept>

#include <fmt/format.h>
#include <folly/container/Enumerate.h>
#include <folly/io/async/EpollBackend.h>
#include <folly/lang/Align.h>
#include <folly/synchronization/Latch.h>

namespace folly {

namespace {

ThrottledLifoSem::Options throttledLifoSemOptions(
    std::chrono::nanoseconds wakeUpInterval) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

struct MuxIOThreadPoolExecutor::EvbState {
  EvbState() : evb(evbOptions()) { __builtin_trap() /* STUB: not implemented */; }

  EventBase evb;
  std::unique_ptr<EventBasePoller::Handle> handle;

  alignas(cacheline_align_v) std::atomic<size_t> pendingTasks = 0;

 private:
  static const EventBase::Options& evbOptions() { __builtin_trap() /* STUB: not implemented */; }
};

MuxIOThreadPoolExecutor::MuxIOThreadPoolExecutor(
    size_t numThreads,
    Options options,
    std::shared_ptr<ThreadFactory> threadFactory,
    EventBaseManager* ebm)
    : IOThreadPoolExecutorBase(
          numThreads, numThreads, std::move(threadFactory)),
      options_(std::move(options)),
      numEventBases_(
          options_.numEventBases == 0 ? numThreads : options_.numEventBases),
      eventBaseManager_(ebm),
      readyQueueSem_(throttledLifoSemOptions(options.wakeUpInterval)) { __builtin_trap() /* STUB: not implemented */; }

MuxIOThreadPoolExecutor::~MuxIOThreadPoolExecutor() { __builtin_trap() /* STUB: not implemented */; }

void MuxIOThreadPoolExecutor::add(Func func) { __builtin_trap() /* STUB: not implemented */; }

void MuxIOThreadPoolExecutor::add(
    Func func, std::chrono::milliseconds expiration, Func expireCallback) { __builtin_trap() /* STUB: not implemented */; }

void MuxIOThreadPoolExecutor::validateNumThreads(size_t numThreads) { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<ThreadPoolExecutor::Thread>
MuxIOThreadPoolExecutor::makeThread() { __builtin_trap() /* STUB: not implemented */; }

void MuxIOThreadPoolExecutor::threadRun(ThreadPtr thread) { __builtin_trap() /* STUB: not implemented */; }

MuxIOThreadPoolExecutor::EvbState& MuxIOThreadPoolExecutor::pickEvbState() { __builtin_trap() /* STUB: not implemented */; }

size_t MuxIOThreadPoolExecutor::getPendingTaskCountImpl() const { __builtin_trap() /* STUB: not implemented */; }

void MuxIOThreadPoolExecutor::addObserver(std::shared_ptr<Observer> o) { __builtin_trap() /* STUB: not implemented */; }

void MuxIOThreadPoolExecutor::maybeUnregisterEventBases(Observer* o) { __builtin_trap() /* STUB: not implemented */; }

void MuxIOThreadPoolExecutor::removeObserver(std::shared_ptr<Observer> o) { __builtin_trap() /* STUB: not implemented */; }

std::vector<folly::Executor::KeepAlive<folly::EventBase>>
MuxIOThreadPoolExecutor::getAllEventBases() { __builtin_trap() /* STUB: not implemented */; }

folly::EventBaseManager* MuxIOThreadPoolExecutor::getEventBaseManager() { __builtin_trap() /* STUB: not implemented */; }

EventBase* MuxIOThreadPoolExecutor::getEventBase() { __builtin_trap() /* STUB: not implemented */; }

void MuxIOThreadPoolExecutor::stopThreads(size_t n) { __builtin_trap() /* STUB: not implemented */; }

void MuxIOThreadPoolExecutor::stop() { __builtin_trap() /* STUB: not implemented */; }

void MuxIOThreadPoolExecutor::join() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
