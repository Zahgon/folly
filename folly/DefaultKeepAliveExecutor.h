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

#include <glog/logging.h>

#include <folly/Executor.h>
#include <folly/executors/SequencedExecutor.h>
#include <folly/synchronization/Baton.h>

namespace folly {

/// An Executor accepts units of work with add(), which should be
/// threadsafe.
class DefaultKeepAliveExecutor : public virtual Executor {
 public:
  virtual ~DefaultKeepAliveExecutor() override { __builtin_trap() /* STUB: not implemented */; }

  template <typename ExecutorT>
  static auto getWeakRef(ExecutorT& executor) { __builtin_trap() /* STUB: not implemented */; }

  folly::Executor::KeepAlive<> weakRef() { __builtin_trap() /* STUB: not implemented */; }

  class WeakRefExecutor : public virtual Executor {};

 protected:
  void joinKeepAlive() { __builtin_trap() /* STUB: not implemented */; }

  void joinAndResetKeepAlive() { __builtin_trap() /* STUB: not implemented */; }

 private:
  struct ControlBlock {
    std::atomic<ptrdiff_t> keepAliveCount_{1};
  };

  template <typename ExecutorT = Executor>
  class WeakRef : public virtual ExecutorT, public virtual WeakRefExecutor {
   public:
    static folly::Executor::KeepAlive<ExecutorT> create(
        std::shared_ptr<ControlBlock> controlBlock, ExecutorT* executor) { __builtin_trap() /* STUB: not implemented */; }

    void add(Func f) override { __builtin_trap() /* STUB: not implemented */; }

    void addWithPriority(Func f, int8_t priority) override { __builtin_trap() /* STUB: not implemented */; }

    virtual uint8_t getNumPriorities() const override { __builtin_trap() /* STUB: not implemented */; }

   private:
    WeakRef(std::shared_ptr<ControlBlock> controlBlock, ExecutorT* executor)
        : controlBlock_(std::move(controlBlock)),
          executor_(executor),
          numPriorities_(executor->getNumPriorities()) { __builtin_trap() /* STUB: not implemented */; }

    bool keepAliveAcquire() noexcept override { __builtin_trap() /* STUB: not implemented */; }

    void keepAliveRelease() noexcept override { __builtin_trap() /* STUB: not implemented */; }

    folly::Executor::KeepAlive<ExecutorT> lock() { __builtin_trap() /* STUB: not implemented */; }

    std::atomic<size_t> keepAliveCount_{1};

    std::shared_ptr<ControlBlock> controlBlock_;
    ExecutorT* executor_;

    uint8_t numPriorities_;
  };

  bool keepAliveAcquire() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void keepAliveRelease() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  std::shared_ptr<ControlBlock> controlBlock_{std::make_shared<ControlBlock>()};
  Baton<> keepAliveReleaseBaton_;
  KeepAlive<DefaultKeepAliveExecutor> keepAlive_{makeKeepAlive(this)};
};

template <typename ExecutorT>
auto getWeakRef(ExecutorT& executor) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
