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

#include <future>

#include <folly/Executor.h>
#include <folly/Function.h>
#include <folly/Synchronized.h>
#include <folly/executors/SequencedExecutor.h>
#include <folly/io/async/EventBase.h>
#include <folly/synchronization/Baton.h>

namespace folly {

/**
 * VirtualEventBase implements a light-weight view onto existing EventBase.
 *
 * Multiple VirtualEventBases can be backed by a single EventBase. Similarly
 * to EventBase, VirtualEventBase implements KeepAlive functionality,
 * which allows callbacks holding KeepAlive token to keep EventBase looping
 * until they are complete.
 *
 * VirtualEventBase destructor blocks until all its KeepAliveTokens are released
 * and all tasks scheduled through it are complete. EventBase destructor also
 * blocks until all VirtualEventBases backed by it are released.
 */
class VirtualEventBase
    : public folly::TimeoutManager,
      public folly::SequencedExecutor {
 public:
  explicit VirtualEventBase(EventBase& evb);

  VirtualEventBase(const VirtualEventBase&) = delete;
  VirtualEventBase& operator=(const VirtualEventBase&) = delete;

  ~VirtualEventBase() override;

  EventBase& getEventBase() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Adds the given callback to a queue of things run before destruction
   * of current VirtualEventBase.
   *
   * This allows users of VirtualEventBase that run in it, but don't control it,
   * to be notified before VirtualEventBase gets destructed.
   *
   * Note: this will be called from the loop of the EventBase, backing this
   * VirtualEventBase
   */
  void runOnDestruction(EventBase::OnDestructionCallback& callback);
  void runOnDestruction(Func f);

  /**
   * VirtualEventBase destructor blocks until all tasks scheduled through its
   * runInEventBaseThread are complete.
   *
   * @see EventBase::runInEventBaseThread
   */
  template <typename F>
  void runInEventBaseThread(F&& f) noexcept { __builtin_trap() /* STUB: not implemented */; }

  HHWheelTimer& timer() { __builtin_trap() /* STUB: not implemented */; }

  void attachTimeoutManager(
      AsyncTimeout* obj, TimeoutManager::InternalEnum internal) override { __builtin_trap() /* STUB: not implemented */; }

  void detachTimeoutManager(AsyncTimeout* obj) override { __builtin_trap() /* STUB: not implemented */; }

  bool scheduleTimeout(
      AsyncTimeout* obj, TimeoutManager::timeout_type timeout) override { __builtin_trap() /* STUB: not implemented */; }

  void cancelTimeout(AsyncTimeout* obj) override { __builtin_trap() /* STUB: not implemented */; }

  void bumpHandlingTime() override { __builtin_trap() /* STUB: not implemented */; }

  bool isInTimeoutManagerThread() override { __builtin_trap() /* STUB: not implemented */; }

  /**
   * @see runInEventBaseThread
   */
  void add(folly::Func f) override { __builtin_trap() /* STUB: not implemented */; }

  bool inRunningEventBaseThread() const { __builtin_trap() /* STUB: not implemented */; }

 protected:
  bool keepAliveAcquire() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void keepAliveRelease() noexcept override { __builtin_trap() /* STUB: not implemented */; }

 private:
  friend class EventBase;

  size_t keepAliveCount() { __builtin_trap() /* STUB: not implemented */; }

  std::future<void> destroy();
  void destroyImpl() noexcept;

  using LoopCallbackList = EventBase::LoopCallback::List;

  KeepAlive<EventBase> evb_;

  std::atomic<size_t> keepAliveCount_{1};
  std::promise<void> destroyPromise_;
  std::future<void> destroyFuture_{destroyPromise_.get_future()};
  KeepAlive<VirtualEventBase> loopKeepAlive_{
      makeKeepAlive<VirtualEventBase>(this)};

  Synchronized<EventBase::OnDestructionCallback::List> onDestructionCallbacks_;
};
} // namespace folly
