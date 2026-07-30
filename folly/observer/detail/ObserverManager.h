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

#pragma once

#include <glog/logging.h>

#include <folly/Portability.h>
#include <folly/fibers/FiberManager.h>
#include <folly/functional/Invoke.h>
#include <folly/futures/Future.h>
#include <folly/observer/detail/Core.h>
#include <folly/observer/detail/GraphCycleDetector.h>
#include <folly/synchronization/SanitizeThread.h>

namespace folly {
namespace observer_detail {

/**
 * ObserverManager is a singleton which controls the re-computation of all
 * Observers. Such re-computation always happens on the thread pool owned by
 * ObserverManager.
 *
 * ObserverManager has global current version. All existing Observers
 * may have their version be less (yet to be updated) or equal (up to date)
 * to the global current version.
 *
 * ObserverManager::CurrentQueue contains all of the Observers which need to be
 * updated to the global current version. Those updates are peformed on the
 * ObserverManager's thread pool, until the queue is empty. If some Observer is
 * updated, all of its dependents are added to ObserverManager::CurrentQueue
 * to be updated.
 *
 * If some leaf Observer (i.e. created from Observable) is updated, then current
 * version of the ObserverManager should be bumped. All such updated leaf
 * Observers are added to the ObserverManager::NextQueue.
 *
 * *Only* when ObserverManager::CurrentQueue is empty, the global current
 * version is bumped and all updates from the ObserverManager::NextQueue are
 * performed. If leaf Observer gets updated more then once before being picked
 * from the ObserverManager::NextQueue, then only the last update is processed.
 */
class ObserverManager {
 public:
  static size_t getVersion() { __builtin_trap() /* STUB: not implemented */; }

  static bool inManagerThread() { __builtin_trap() /* STUB: not implemented */; }

  static void vivify() { __builtin_trap() /* STUB: not implemented */; }

  static void scheduleRefresh(Core::Ptr core, size_t minVersion) { __builtin_trap() /* STUB: not implemented */; }

  static void scheduleRefreshNewVersion(Function<Core::Ptr()> coreFunc) { __builtin_trap() /* STUB: not implemented */; }

  static void initCore(Core::Ptr core) { __builtin_trap() /* STUB: not implemented */; }

  static void waitForAllUpdates() { __builtin_trap() /* STUB: not implemented */; }
  static bool tryWaitForAllUpdates() { __builtin_trap() /* STUB: not implemented */; }
  template <typename Rep, typename Period>
  static bool tryWaitForAllUpdatesFor(
      std::chrono::duration<Rep, Period> timeout) { __builtin_trap() /* STUB: not implemented */; }
  template <typename Clock, typename Duration>
  static bool tryWaitForAllUpdatesUntil(
      std::chrono::time_point<Clock, Duration> deadline) { __builtin_trap() /* STUB: not implemented */; }

  class DependencyRecorder {
   public:
    using DependencySet = std::unordered_set<Core::Ptr>;
    struct Dependencies {
      explicit Dependencies(const Core& core_) : core(core_) { __builtin_trap() /* STUB: not implemented */; }

      DependencySet dependencies;
      const Core& core;
    };

    explicit DependencyRecorder(const Core& core) : dependencies_(core) { __builtin_trap() /* STUB: not implemented */; }

    static bool isActive() { __builtin_trap() /* STUB: not implemented */; }

    template <typename F>
    static invoke_result_t<F> withDependencyRecordingDisabled(F f) { __builtin_trap() /* STUB: not implemented */; }

    static void markDependency(Core::Ptr dependency) { __builtin_trap() /* STUB: not implemented */; }

    static void markRefreshDependency(const Core& core) { __builtin_trap() /* STUB: not implemented */; }

    static void unmarkRefreshDependency(const Core& core) { __builtin_trap() /* STUB: not implemented */; }

    DependencySet release() { __builtin_trap() /* STUB: not implemented */; }

    ~DependencyRecorder() { __builtin_trap() /* STUB: not implemented */; }

   private:
    Dependencies dependencies_;
    Dependencies* previousDepedencies_;

    static thread_local Dependencies* currentDependencies_;
  };

 private:
  using TryWaitForAllUpdatesImplOp = FunctionRef<
      std::unique_lock<SharedMutexReadPriority>(SharedMutexReadPriority&)>;
  ObserverManager() { __builtin_trap() /* STUB: not implemented */; }

  static bool tryWaitForAllUpdatesImpl(TryWaitForAllUpdatesImplOp op);

  void scheduleCurrent(Function<void()>);
  void scheduleNext(Function<Core::Ptr()>);

  class UpdatesManager {
   public:
    UpdatesManager();
    bool tryWaitForAllUpdatesImpl(TryWaitForAllUpdatesImplOp op);

   private:
    class CurrentQueueProcessor;
    class NextQueueProcessor;

    std::unique_ptr<CurrentQueueProcessor> currentQueueProcessor_;
    std::unique_ptr<NextQueueProcessor> nextQueueProcessor_;
  };
  struct Singleton;

  static ObserverManager& getInstance();
  static std::shared_ptr<UpdatesManager> getUpdatesManager();
  static thread_local bool inManagerThread_;

  /**
   * Version mutex is used to make sure all updates are processed from the
   * CurrentQueue, before bumping the version and moving to the NextQueue.
   *
   * To achieve this every task added to CurrentQueue holds a reader lock.
   * NextQueue grabs a writer lock before bumping the version, so it can only
   * happen if CurrentQueue is empty (notice that we use read-priority shared
   * mutex).
   */
  mutable SharedMutexReadPriority versionMutex_;
  std::atomic<size_t> version_{1};

  using CycleDetector = GraphCycleDetector<const Core*>;
  folly::Synchronized<CycleDetector, std::mutex> cycleDetector_;
};
} // namespace observer_detail
} // namespace folly
