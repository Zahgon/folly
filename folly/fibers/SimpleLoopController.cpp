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

#include <folly/fibers/SimpleLoopController.h>

#include <folly/io/async/TimeoutManager.h>

namespace folly {
namespace fibers {

/**
 * A simple version of TimeoutManager that maintains only a single AsyncTimeout
 * object that is used by HHWheelTimer in SimpleLoopController.
 */
class SimpleLoopController::SimpleTimeoutManager : public TimeoutManager {
 public:
  explicit SimpleTimeoutManager(SimpleLoopController& loopController)
      : loopController_(loopController) { __builtin_trap() /* STUB: not implemented */; }

  void attachTimeoutManager(
      AsyncTimeout* /* unused */, InternalEnum /* unused */) final { __builtin_trap() /* STUB: not implemented */; }
  void detachTimeoutManager(AsyncTimeout* /* unused */) final { __builtin_trap() /* STUB: not implemented */; }

  bool scheduleTimeout(AsyncTimeout* obj, timeout_type timeout) final { __builtin_trap() /* STUB: not implemented */; }

  void cancelTimeout(AsyncTimeout* obj) final { __builtin_trap() /* STUB: not implemented */; }

  void bumpHandlingTime() final { __builtin_trap() /* STUB: not implemented */; }

  bool isInTimeoutManagerThread() final { __builtin_trap() /* STUB: not implemented */; }

  void runTimeouts() { __builtin_trap() /* STUB: not implemented */; }

 private:
  SimpleLoopController& loopController_;
  folly::Optional<
      std::pair<AsyncTimeout*, std::chrono::steady_clock::time_point>>
      timeout_;
};

SimpleLoopController::SimpleLoopController()
    : fm_(nullptr),
      stopRequested_(false),
      loopThread_(),
      timeoutManager_(std::make_unique<SimpleTimeoutManager>(*this)),
      timer_(HHWheelTimer::newTimer(timeoutManager_.get())) { __builtin_trap() /* STUB: not implemented */; }

SimpleLoopController::~SimpleLoopController() { __builtin_trap() /* STUB: not implemented */; }

void SimpleLoopController::runTimeouts() { __builtin_trap() /* STUB: not implemented */; }

} // namespace fibers
} // namespace folly
