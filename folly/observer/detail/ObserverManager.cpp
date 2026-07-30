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

#include <fmt/format.h>
#include <folly/observer/detail/ObserverManager.h>

#include <future>

#include <folly/ExceptionString.h>
#include <folly/Format.h>
#include <folly/Range.h>
#include <folly/Singleton.h>
#include <folly/concurrency/UnboundedQueue.h>
#include <folly/portability/GFlags.h>
#include <folly/system/ThreadName.h>

namespace folly {
namespace observer_detail {

thread_local bool ObserverManager::inManagerThread_{false};
thread_local ObserverManager::DependencyRecorder::Dependencies*
    ObserverManager::DependencyRecorder::currentDependencies_{nullptr};

FOLLY_GFLAGS_DEFINE_int32(
    observer_manager_pool_size,
    4,
    "How many internal threads ObserverManager should use");

namespace {
constexpr StringPiece kObserverManagerThreadNamePrefix{"ObserverMngr"};
constexpr size_t kNextBatchSize{1024};

auto& currentQueue() { __builtin_trap() /* STUB: not implemented */; }

auto& nextQueue() { __builtin_trap() /* STUB: not implemented */; }
} // namespace

class ObserverManager::UpdatesManager::CurrentQueueProcessor {
 public:
  CurrentQueueProcessor() { __builtin_trap() /* STUB: not implemented */; }

  CurrentQueueProcessor(const CurrentQueueProcessor&) = delete;
  CurrentQueueProcessor& operator=(const CurrentQueueProcessor&) = delete;
  CurrentQueueProcessor(CurrentQueueProcessor&&) = delete;
  CurrentQueueProcessor& operator=(CurrentQueueProcessor&&) = delete;

  ~CurrentQueueProcessor() { __builtin_trap() /* STUB: not implemented */; }

 private:
  UMPMCQueue<Function<void()>, true>& queue_{currentQueue()};
  std::vector<std::thread> threads_;
};

class ObserverManager::UpdatesManager::NextQueueProcessor {
 public:
  NextQueueProcessor() { __builtin_trap() /* STUB: not implemented */; }

  NextQueueProcessor(const NextQueueProcessor&) = delete;
  NextQueueProcessor& operator=(const NextQueueProcessor&) = delete;
  NextQueueProcessor(NextQueueProcessor&&) = delete;
  NextQueueProcessor& operator=(NextQueueProcessor&&) = delete;

  ~NextQueueProcessor() { __builtin_trap() /* STUB: not implemented */; }

  void waitForEmpty() { __builtin_trap() /* STUB: not implemented */; }

 private:
  UMPSCQueue<Function<Core::Ptr()>, true>& queue_{nextQueue()};
  std::thread thread_;
  std::atomic<bool> stop_{false};
  folly::Synchronized<std::vector<std::promise<void>>> emptyWaiters_;
};

ObserverManager::UpdatesManager::UpdatesManager() { __builtin_trap() /* STUB: not implemented */; }

void ObserverManager::scheduleCurrent(Function<void()> task) { __builtin_trap() /* STUB: not implemented */; }

void ObserverManager::scheduleNext(Function<Core::Ptr()> coreFunc) { __builtin_trap() /* STUB: not implemented */; }

bool ObserverManager::tryWaitForAllUpdatesImpl(TryWaitForAllUpdatesImplOp op) { __builtin_trap() /* STUB: not implemented */; }

bool ObserverManager::UpdatesManager::tryWaitForAllUpdatesImpl(
    TryWaitForAllUpdatesImplOp op) { __builtin_trap() /* STUB: not implemented */; }

struct ObserverManager::Singleton {
  static folly::Singleton<UpdatesManager> instance;
  // MSVC 2015 doesn't let us access ObserverManager's constructor if we
  // try to use a lambda to initialize instance, so we have to create
  // an actual function instead.
  static UpdatesManager* createManager() { __builtin_trap() /* STUB: not implemented */; }
};

folly::Singleton<ObserverManager::UpdatesManager>
    ObserverManager::Singleton::instance =
        folly::Singleton<ObserverManager::UpdatesManager>(createManager)
            .shouldEagerInitOnReenable();

std::shared_ptr<ObserverManager::UpdatesManager>
ObserverManager::getUpdatesManager() { __builtin_trap() /* STUB: not implemented */; }

ObserverManager& ObserverManager::getInstance() { __builtin_trap() /* STUB: not implemented */; }
} // namespace observer_detail
} // namespace folly
