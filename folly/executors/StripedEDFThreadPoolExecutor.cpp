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

#include <folly/executors/StripedEDFThreadPoolExecutor.h>

#include <optional>

#include <glog/logging.h>
#include <folly/concurrency/CacheLocality.h>
#include <folly/container/IntrusiveHeap.h>
#include <folly/synchronization/DistributedMutex.h>
#include <folly/synchronization/StripedThrottledLifoSem.h>

namespace folly {

namespace {

template <class T>
class EDFPriorityQueue {
 public:
  EDFPriorityQueue() = default;

  ~EDFPriorityQueue() { __builtin_trap() /* STUB: not implemented */; }

  void enqueue(T&& item, uint64_t deadline) { __builtin_trap() /* STUB: not implemented */; }

  T dequeue() { __builtin_trap() /* STUB: not implemented */; }

 private:
  struct Node : IntrusiveHeapNode<> {
    Node(T&& it, uint64_t d) : item(std::move(it)), deadline(d) { __builtin_trap() /* STUB: not implemented */; }

    T item;
    uint64_t deadline;
    uint64_t enqueueOrder = 0;

    // IntrusiveHeap is a max-heap, so the smallest deadline must compare as
    // the greatest. On ties, the earliest submission must come out first, so
    // the smaller enqueueOrder must compare as the greater.
    friend bool operator<(const Node& lhs, const Node& rhs) { __builtin_trap() /* STUB: not implemented */; }
  };

  EDFPriorityQueue(const EDFPriorityQueue&) = delete;
  EDFPriorityQueue(EDFPriorityQueue&&) = delete;
  EDFPriorityQueue& operator=(const EDFPriorityQueue&) = delete;
  EDFPriorityQueue& operator=(EDFPriorityQueue&&) = delete;

  DistributedMutex mutex_;
  IntrusiveHeap<Node> heap_;
  uint64_t nextEnqueueOrder_ = 0;
};

template <class T>
class BlockingQueueWithDeadline : public BlockingQueue<T> {
 public:
  virtual BlockingQueueAddResult addWithDeadline(
      T&& item, uint64_t deadline) = 0;
};

template <class T>
class StripedEDFPriorityBlockingQueue final
    : public BlockingQueueWithDeadline<T> {
 public:
  explicit StripedEDFPriorityBlockingQueue(
      const ThrottledLifoSem::Options& options)
      : sem_(LLCAccessSpreader::get().numStripes(), std::tuple{}, options) { __builtin_trap() /* STUB: not implemented */; }

  ~StripedEDFPriorityBlockingQueue() override { __builtin_trap() /* STUB: not implemented */; }

  BlockingQueueAddResult addWithDeadline(T&& item, uint64_t deadline) override { __builtin_trap() /* STUB: not implemented */; }

  BlockingQueueAddResult add(T&& item) override { __builtin_trap() /* STUB: not implemented */; }

  T take() override { __builtin_trap() /* STUB: not implemented */; }

  folly::Optional<T> try_take_for(std::chrono::milliseconds time) override { __builtin_trap() /* STUB: not implemented */; }

  size_t size() override { __builtin_trap() /* STUB: not implemented */; }

 private:
  static size_t getStripeIdx() { __builtin_trap() /* STUB: not implemented */; }

  StripedThrottledLifoSem<EDFPriorityQueue<T>> sem_;
};

// Specialized implementation for the numStripes == 1 case, to avoid the
// StripedThrottledLifoSem overhead when we don't need it.
template <class T>
class EDFPriorityBlockingQueue final : public BlockingQueueWithDeadline<T> {
 public:
  explicit EDFPriorityBlockingQueue(const ThrottledLifoSem::Options& options)
      : sem_(options) { __builtin_trap() /* STUB: not implemented */; }

  BlockingQueueAddResult addWithDeadline(T&& item, uint64_t deadline) override { __builtin_trap() /* STUB: not implemented */; }

  BlockingQueueAddResult add(T&& item) override { __builtin_trap() /* STUB: not implemented */; }

  T take() override { __builtin_trap() /* STUB: not implemented */; }

  folly::Optional<T> try_take_for(std::chrono::milliseconds time) override { __builtin_trap() /* STUB: not implemented */; }

  size_t size() override { __builtin_trap() /* STUB: not implemented */; }

 private:
  EDFPriorityQueue<T> pq_;
  ThrottledLifoSem sem_;
};

std::unique_ptr<BlockingQueue<CPUThreadPoolExecutor::CPUTask>> makeQueue(
    const StripedEDFThreadPoolExecutor::Options& options) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

StripedEDFThreadPoolExecutor::StripedEDFThreadPoolExecutor(
    std::pair<size_t, size_t> numThreads,
    std::shared_ptr<ThreadFactory> threadFactory,
    const Options& options)
    : CPUThreadPoolExecutor(
          numThreads, makeQueue(options), std::move(threadFactory)) { __builtin_trap() /* STUB: not implemented */; }

void StripedEDFThreadPoolExecutor::add(Func f, uint64_t deadline) { __builtin_trap() /* STUB: not implemented */; }

void StripedEDFThreadPoolExecutor::add(
    std::vector<Func> fs, uint64_t deadline) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
