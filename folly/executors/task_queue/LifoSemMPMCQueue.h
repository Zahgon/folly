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

#include <folly/MPMCQueue.h>
#include <folly/executors/task_queue/BlockingQueue.h>
#include <folly/synchronization/LifoSem.h>

namespace folly {

template <
    class T,
    QueueBehaviorIfFull kBehavior = QueueBehaviorIfFull::THROW,
    class Semaphore = folly::LifoSem>
class LifoSemMPMCQueue : public BlockingQueue<T> {
 public:
  // Note: The queue pre-allocates all memory for max_capacity
  explicit LifoSemMPMCQueue(
      size_t max_capacity,
      const typename Semaphore::Options& semaphoreOptions = {})
      : sem_(semaphoreOptions), queue_(max_capacity) { __builtin_trap() /* STUB: not implemented */; }

  BlockingQueueAddResult add(T&& item) override { __builtin_trap() /* STUB: not implemented */; }

  T take() override { __builtin_trap() /* STUB: not implemented */; }

  folly::Optional<T> try_take_for(std::chrono::milliseconds time) override { __builtin_trap() /* STUB: not implemented */; }

  size_t capacity() { __builtin_trap() /* STUB: not implemented */; }

  size_t size() override { __builtin_trap() /* STUB: not implemented */; }

 private:
  Semaphore sem_;
  folly::MPMCQueue<T> queue_;
};

} // namespace folly
