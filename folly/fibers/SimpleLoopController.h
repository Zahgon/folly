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

#include <atomic>

#include <folly/Function.h>
#include <folly/Likely.h>
#include <folly/fibers/FiberManager.h>
#include <folly/fibers/LoopController.h>

namespace folly {
namespace fibers {

class FiberManager;

class SimpleLoopController : public LoopController {
 public:
  SimpleLoopController();
  ~SimpleLoopController();

  /**
   * Run FiberManager loop; if no ready task are present,
   * run provided function. Stops after both stop() has been called
   * and no waiting tasks remain.
   */
  template <typename F>
  void loop(F&& func) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Requests exit from loop() as soon as all waiting tasks complete.
   */
  void stop() { __builtin_trap() /* STUB: not implemented */; }

  int remoteScheduleCalled() const { __builtin_trap() /* STUB: not implemented */; }

  void runLoop() override { __builtin_trap() /* STUB: not implemented */; }

  void runEagerFiber(Fiber* fiber) override { __builtin_trap() /* STUB: not implemented */; }

  void schedule() override { __builtin_trap() /* STUB: not implemented */; }

  HHWheelTimer* timer() override { __builtin_trap() /* STUB: not implemented */; }

  bool isInLoopThread() override { __builtin_trap() /* STUB: not implemented */; }

 private:
  FiberManager* fm_;
  std::atomic<bool> scheduled_{false};
  bool stopRequested_;
  std::atomic<int> remoteScheduleCalled_{0};
  int remoteLoopRun_{0};
  std::atomic<std::thread::id> loopThread_;
  std::atomic<std::thread::id> runLoopThread_;

  class SimpleTimeoutManager;
  std::unique_ptr<SimpleTimeoutManager> timeoutManager_;
  std::shared_ptr<HHWheelTimer> timer_;

  /* LoopController interface */

  void setFiberManager(FiberManager* fm) override { __builtin_trap() /* STUB: not implemented */; }

  void scheduleThreadSafe() override { __builtin_trap() /* STUB: not implemented */; }

  void runTimeouts();

  friend class FiberManager;
};
} // namespace fibers
} // namespace folly
