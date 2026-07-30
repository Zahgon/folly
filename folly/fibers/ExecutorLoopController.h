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

#include <memory>

#include <folly/Executor.h>
#include <folly/fibers/ExecutorBasedLoopController.h>
#include <folly/fibers/FiberManagerInternal.h>
#include <folly/futures/Future.h>

namespace folly {
namespace fibers {

class ExecutorTimeoutManager : public TimeoutManager {
 public:
  explicit ExecutorTimeoutManager(folly::Executor* executor)
      : executor_(executor) { __builtin_trap() /* STUB: not implemented */; }

  ExecutorTimeoutManager(ExecutorTimeoutManager&&) = default;
  ExecutorTimeoutManager& operator=(ExecutorTimeoutManager&&) = default;
  ExecutorTimeoutManager(const ExecutorTimeoutManager&) = delete;
  ExecutorTimeoutManager& operator=(const ExecutorTimeoutManager&) = delete;

  void attachTimeoutManager(
      AsyncTimeout* /* unused */, InternalEnum /* unused */) final { __builtin_trap() /* STUB: not implemented */; }

  void detachTimeoutManager(AsyncTimeout* /* unused */) final { __builtin_trap() /* STUB: not implemented */; }

  bool scheduleTimeout(AsyncTimeout* obj, timeout_type timeout) final { __builtin_trap() /* STUB: not implemented */; }

  void cancelTimeout(AsyncTimeout* /* unused */) final { __builtin_trap() /* STUB: not implemented */; }

  void bumpHandlingTime() final { __builtin_trap() /* STUB: not implemented */; }

  bool isInTimeoutManagerThread() final { __builtin_trap() /* STUB: not implemented */; }

 private:
  folly::Executor* executor_;
};

/**
 * A fiber loop controller that works for arbitrary folly::Executor
 */
class ExecutorLoopController : public fibers::ExecutorBasedLoopController {
 public:
  explicit ExecutorLoopController(folly::Executor* executor);
  ~ExecutorLoopController() override;

  folly::Executor* executor() const override { __builtin_trap() /* STUB: not implemented */; }

 private:
  folly::Executor* executor_;
  Executor::KeepAlive<> executorKeepAlive_;
  fibers::FiberManager* fm_{nullptr};
  ExecutorTimeoutManager timeoutManager_;
  HHWheelTimer::UniquePtr timer_;
  std::atomic<std::thread::id> loopThread_;

  class LocalCallbackControlBlock {
   public:
    struct DeleteOrCancel {
      void operator()(LocalCallbackControlBlock* controlBlock) { __builtin_trap() /* STUB: not implemented */; }
    };
    using Ptr = std::unique_ptr<LocalCallbackControlBlock, DeleteOrCancel>;

    struct GuardDeleter {
      void operator()(LocalCallbackControlBlock* controlBlock) { __builtin_trap() /* STUB: not implemented */; }
    };
    using Guard = std::unique_ptr<LocalCallbackControlBlock, GuardDeleter>;

    static Ptr create() { __builtin_trap() /* STUB: not implemented */; }

    Guard trySchedule() { __builtin_trap() /* STUB: not implemented */; }

    bool isCancelled() const { __builtin_trap() /* STUB: not implemented */; }

   private:
    LocalCallbackControlBlock() { __builtin_trap() /* STUB: not implemented */; }

    bool cancelled_{false};
    bool scheduled_{false};
  };
  LocalCallbackControlBlock::Ptr localCallbackControlBlock_{
      LocalCallbackControlBlock::create()};

  void setFiberManager(fibers::FiberManager* fm) override;
  void schedule() override;
  void runLoop() override;
  void runEagerFiber(Fiber*) override;
  void scheduleThreadSafe() override;
  HHWheelTimer* timer() override;
  bool isInLoopThread() override { __builtin_trap() /* STUB: not implemented */; }

  friend class fibers::FiberManager;
};

} // namespace fibers
} // namespace folly

#include <folly/fibers/ExecutorLoopController-inl.h>
