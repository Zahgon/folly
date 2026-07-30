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
#include <folly/GLog.h>
#include <folly/concurrency/CacheLocality.h>
#include <folly/concurrency/PriorityUnboundedQueueSet.h>
#include <folly/executors/task_queue/BlockingQueue.h>
#include <folly/executors/task_queue/PriorityUnboundedBlockingQueue.h>
#include <folly/lang/Exception.h>
#include <folly/synchronization/StripedThrottledLifoSem.h>

namespace folly {

/**
 * A BlockingQueue sharded by LLC cache. Compared to the default
 * PriorityUnboundedBlockingQueue, this can reduce contention on systems with a
 * large number of LLC caches, at the cost of unfairness and work conservation;
 * see the StripedThrottledLifoSem documentation for a detailed explanation.
 *
 * This queue should preferably be used on thread pools with numThreads equal to
 * the number of available cores, in order to guarantee good balancing across
 * the LLCs. For the same reason, dynamic resizing should be disabled.
 *
 * NOTE: StripeGetter is customizable only for testing purposes.
 */
template <typename T, class StripeGetter = LLCAccessSpreader>
class StripedPriorityUnboundedBlockingQueue : public BlockingQueue<T> {
  struct PrivateTag {};

 public:
  static std::unique_ptr<BlockingQueue<T>> create(
      uint8_t numPriorities,
      const typename ThrottledLifoSem::Options& semaphoreOptions = {}) { __builtin_trap() /* STUB: not implemented */; }

  // Private, use create().
  StripedPriorityUnboundedBlockingQueue(
      PrivateTag,
      size_t numStripes,
      uint8_t numPriorities,
      const typename ThrottledLifoSem::Options& semaphoreOptions = {})
      : numPriorities_(numPriorities),
        sem_(numStripes, std::tuple{numPriorities_}, semaphoreOptions) { __builtin_trap() /* STUB: not implemented */; }

  ~StripedPriorityUnboundedBlockingQueue() override { __builtin_trap() /* STUB: not implemented */; }

  uint8_t getNumPriorities() override { __builtin_trap() /* STUB: not implemented */; }

  BlockingQueueAddResult add(T&& item) override { __builtin_trap() /* STUB: not implemented */; }

  BlockingQueueAddResult addWithPriority(T&& item, int8_t priority) override { __builtin_trap() /* STUB: not implemented */; }

  T take() override { __builtin_trap() /* STUB: not implemented */; }

  folly::Optional<T> try_take_for(std::chrono::milliseconds time) override { __builtin_trap() /* STUB: not implemented */; }

  size_t size() override { __builtin_trap() /* STUB: not implemented */; }

 private:
  size_t translatePriority(int8_t const priority) { __builtin_trap() /* STUB: not implemented */; }

  T dequeue(size_t stripeIdx) { __builtin_trap() /* STUB: not implemented */; }

  static size_t getStripeIdx() { __builtin_trap() /* STUB: not implemented */; }

  using Queue = PriorityUMPMCQueueSet<T, /* MayBlock = */ false>;

  const size_t numPriorities_;
  StripedThrottledLifoSem<Queue> sem_;
};

} // namespace folly
