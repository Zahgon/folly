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

#include <folly/ConstexprMath.h>
#include <folly/Executor.h>
#include <folly/concurrency/PriorityUnboundedQueueSet.h>
#include <folly/executors/task_queue/BlockingQueue.h>
#include <folly/lang/Exception.h>
#include <folly/synchronization/LifoSem.h>

namespace folly {

template <class T, class Semaphore = folly::LifoSem>
class PriorityUnboundedBlockingQueue : public BlockingQueue<T> {
 public:
  // Note: To use folly::Executor::*_PRI, for numPriorities == 2
  //       MID_PRI and HI_PRI are treated at the same priority level.
  explicit PriorityUnboundedBlockingQueue(
      uint8_t numPriorities,
      const typename Semaphore::Options& semaphoreOptions = {})
      : sem_(semaphoreOptions), queue_(numPriorities) { __builtin_trap() /* STUB: not implemented */; }

  uint8_t getNumPriorities() override { __builtin_trap() /* STUB: not implemented */; }

  // Add at medium priority by default
  BlockingQueueAddResult add(T&& item) override { __builtin_trap() /* STUB: not implemented */; }

  BlockingQueueAddResult addWithPriority(T&& item, int8_t priority) override { __builtin_trap() /* STUB: not implemented */; }

  T take() override { __builtin_trap() /* STUB: not implemented */; }

  folly::Optional<T> try_take() { __builtin_trap() /* STUB: not implemented */; }

  folly::Optional<T> try_take_for(std::chrono::milliseconds time) override { __builtin_trap() /* STUB: not implemented */; }

  size_t size() override { __builtin_trap() /* STUB: not implemented */; }

 private:
  size_t translatePriority(int8_t const priority) { __builtin_trap() /* STUB: not implemented */; }

  T dequeue() { __builtin_trap() /* STUB: not implemented */; }

  Semaphore sem_;
  PriorityUMPMCQueueSet<T, /* MayBlock = */ true> queue_;
};

} // namespace folly
