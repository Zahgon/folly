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

#include <folly/executors/IOThreadPoolExecutor.h>

#include <glog/logging.h>

#include <folly/detail/MemoryIdler.h>
#include <folly/portability/GFlags.h>
#include <folly/system/ThreadId.h>

FOLLY_GFLAGS_DEFINE_bool(
    dynamic_iothreadpoolexecutor,
    true,
    "IOThreadPoolExecutor will dynamically create threads");

FOLLY_GFLAGS_DEFINE_int32(
    folly_iothreadpoolexecutor_max_read_at_once,
    -1,
    "IOThreadPoolExecutor will use this value as default for maxReadAtOnce in its event bases, valid values are [0, inf)");

namespace folly {

namespace {

using folly::detail::MemoryIdler;

/* Class that will free jemalloc caches and madvise the stack away
 * if the event loop is unused for some period of time
 */
class MemoryIdlerTimeout : public AsyncTimeout, public EventBase::LoopCallback {
 public:
  explicit MemoryIdlerTimeout(EventBase* b) : AsyncTimeout(b), base_(b) { __builtin_trap() /* STUB: not implemented */; }

  void timeoutExpired() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void runLoopCallback() noexcept override { __builtin_trap() /* STUB: not implemented */; }

 private:
  EventBase* base_;
  bool idled_{false};
  bool timerRunning_{false};
  size_t num_{0};
};

} // namespace

// IOThreadPoolExecutorBase
EventBase* IOThreadPoolExecutor::getEventBase(
    ThreadPoolExecutor::ThreadHandle* h) { __builtin_trap() /* STUB: not implemented */; }

// IOThreadPoolExecutor
IOThreadPoolExecutor::IOThreadPoolExecutor(
    size_t numThreads,
    std::shared_ptr<ThreadFactory> threadFactory,
    EventBaseManager* ebm,
    Options options)
    : IOThreadPoolExecutor(
          numThreads,
          FLAGS_dynamic_iothreadpoolexecutor ? 0 : numThreads,
          std::move(threadFactory),
          ebm,
          std::move(options)) { __builtin_trap() /* STUB: not implemented */; }

IOThreadPoolExecutor::IOThreadPoolExecutor(
    size_t maxThreads,
    size_t minThreads,
    std::shared_ptr<ThreadFactory> threadFactory,
    EventBaseManager* ebm,
    Options options)
    : IOThreadPoolExecutorBase(
          maxThreads, minThreads, std::move(threadFactory)),
      isWaitForAll_(options.waitForAll),
      nextThread_(0),
      eventBaseManager_(ebm),
      maxReadAtOnce_(options.maxReadAtOnce) { __builtin_trap() /* STUB: not implemented */; }

IOThreadPoolExecutor::~IOThreadPoolExecutor() { __builtin_trap() /* STUB: not implemented */; }

void IOThreadPoolExecutor::add(Func func) { __builtin_trap() /* STUB: not implemented */; }

void IOThreadPoolExecutor::add(
    Func func, std::chrono::milliseconds expiration, Func expireCallback) { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<IOThreadPoolExecutor::IOThread>
IOThreadPoolExecutor::pickThread() { __builtin_trap() /* STUB: not implemented */; }

EventBase* IOThreadPoolExecutor::getEventBase() { __builtin_trap() /* STUB: not implemented */; }

std::vector<Executor::KeepAlive<EventBase>>
IOThreadPoolExecutor::getAllEventBases() { __builtin_trap() /* STUB: not implemented */; }

EventBaseManager* IOThreadPoolExecutor::getEventBaseManager() { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<ThreadPoolExecutor::Thread> IOThreadPoolExecutor::makeThread() { __builtin_trap() /* STUB: not implemented */; }

void IOThreadPoolExecutor::threadRun(ThreadPtr thread) { __builtin_trap() /* STUB: not implemented */; }

// threadListLock_ is writelocked
void IOThreadPoolExecutor::stopThreads(size_t n) { __builtin_trap() /* STUB: not implemented */; }

// threadListLock_ is readlocked
size_t IOThreadPoolExecutor::getPendingTaskCountImpl() const { __builtin_trap() /* STUB: not implemented */; }

void IOThreadPoolExecutor::handleObserverRegisterThread(
    ThreadHandle* h, Observer& observer) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IOThreadPoolExecutor::handleObserverUnregisterThread(
    ThreadHandle* h, Observer& observer) noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
