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

#include <folly/executors/EDFThreadPoolExecutor.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <exception>
#include <limits>
#include <memory>
#include <queue>
#include <utility>
#include <vector>

#include <glog/logging.h>
#include <folly/concurrency/ProcessLocalUniqueId.h>
#include <folly/portability/GFlags.h>
#include <folly/synchronization/LifoSem.h>
#include <folly/synchronization/ThrottledLifoSem.h>
#include <folly/tracing/StaticTracepoint.h>

FOLLY_GFLAGS_DEFINE_bool(
    folly_edfthreadpoolexecutor_use_throttled_lifo_sem,
    true,
    "EDFThreadPoolExecutor will use ThrottledLifoSem by default");

namespace folly {

class EDFThreadPoolExecutor::Task {
 public:
  struct Poison {};

  explicit Task(Func&& f, uint64_t deadline)
      : f_(std::move(f)), total_(1), deadline_(deadline) { __builtin_trap() /* STUB: not implemented */; }

  explicit Task(std::vector<Func>&& fs, uint64_t deadline)
      : fs_(std::move(fs)), total_(fs_.size()), deadline_(deadline) { __builtin_trap() /* STUB: not implemented */; }

  explicit Task(Poison, int total) : total_(total), deadline_(kLatestDeadline) { __builtin_trap() /* STUB: not implemented */; }

  uint64_t getDeadline() const { __builtin_trap() /* STUB: not implemented */; }
  uint64_t getEnqueueOrder() const { __builtin_trap() /* STUB: not implemented */; }

  bool isPoison() const { __builtin_trap() /* STUB: not implemented */; }

  bool isDone() const { __builtin_trap() /* STUB: not implemented */; }

  // Cannot be set in the ctor because known only after acquiring the lock.
  void setEnqueueOrder(uint64_t enqueueOrder) { __builtin_trap() /* STUB: not implemented */; }

  int next() { __builtin_trap() /* STUB: not implemented */; }

  void run(int i) { __builtin_trap() /* STUB: not implemented */; }

  Func f_;
  std::vector<Func> fs_;
  std::atomic<int> iter_{0};
  int total_;
  uint64_t deadline_;
  uint64_t enqueueOrder_ = 0;
  std::shared_ptr<RequestContext> context_ = RequestContext::saveContext();
  std::chrono::steady_clock::time_point enqueueTime_ =
      std::chrono::steady_clock::now();
  uint64_t taskId_ = processLocalUniqueId();
};

class EDFThreadPoolExecutor::TaskQueue {
 public:
  using TaskPtr = std::shared_ptr<Task>;

  // This is not a `Synchronized` because we perform a few "peek" operations.
  struct Bucket {
    mutable SharedMutex mutex;

    struct Compare {
      bool operator()(const TaskPtr& lhs, const TaskPtr& rhs) const { __builtin_trap() /* STUB: not implemented */; }
    };

    std::priority_queue<TaskPtr, std::vector<TaskPtr>, Compare> tasks;
    std::atomic<bool> empty{true};
    uint64_t enqueued = 0;
  };

  static constexpr std::size_t kNumBuckets = 2 << 5;

  void push(TaskPtr task) { __builtin_trap() /* STUB: not implemented */; }

  // Should only be called on a nonempty queue.
  TaskPtr pop() { __builtin_trap() /* STUB: not implemented */; }

 private:
  Bucket& getBucket(uint64_t deadline) { __builtin_trap() /* STUB: not implemented */; }

  uint64_t findNextDeadline(uint64_t prevDeadline) { __builtin_trap() /* STUB: not implemented */; }

  std::array<Bucket, kNumBuckets> buckets_;
  std::atomic<uint64_t> curDeadline_ = kLatestDeadline;
};

/* static */ std::unique_ptr<EDFThreadPoolSemaphore>
EDFThreadPoolExecutor::makeDefaultSemaphore() { __builtin_trap() /* STUB: not implemented */; }

/* static */ std::unique_ptr<EDFThreadPoolSemaphore>
EDFThreadPoolExecutor::makeLifoSemSemaphore() { __builtin_trap() /* STUB: not implemented */; }

/* static */ std::unique_ptr<EDFThreadPoolSemaphore>
EDFThreadPoolExecutor::makeThrottledLifoSemSemaphore(
    std::chrono::nanoseconds wakeUpInterval) { __builtin_trap() /* STUB: not implemented */; }

EDFThreadPoolExecutor::EDFThreadPoolExecutor(
    std::size_t numThreads,
    std::shared_ptr<ThreadFactory> threadFactory,
    std::unique_ptr<EDFThreadPoolSemaphore> semaphore)
    : ThreadPoolExecutor(numThreads, numThreads, std::move(threadFactory)),
      taskQueue_(std::make_unique<TaskQueue>()),
      sem_(std::move(semaphore)) { __builtin_trap() /* STUB: not implemented */; }

EDFThreadPoolExecutor::~EDFThreadPoolExecutor() { __builtin_trap() /* STUB: not implemented */; }

void EDFThreadPoolExecutor::add(Func f) { __builtin_trap() /* STUB: not implemented */; }

void EDFThreadPoolExecutor::add(Func f, uint64_t deadline) { __builtin_trap() /* STUB: not implemented */; }

void EDFThreadPoolExecutor::add(std::vector<Func> fs, uint64_t deadline) { __builtin_trap() /* STUB: not implemented */; }

size_t EDFThreadPoolExecutor::getTaskQueueSize() const { __builtin_trap() /* STUB: not implemented */; }

bool EDFThreadPoolExecutor::tryStopThread(
    const ThreadPtr& thread, bool isPoison) { __builtin_trap() /* STUB: not implemented */; }

void EDFThreadPoolExecutor::threadRun(ThreadPtr thread) { __builtin_trap() /* STUB: not implemented */; }

// threadListLock_ is writelocked.
void EDFThreadPoolExecutor::stopThreads(std::size_t numThreads) { __builtin_trap() /* STUB: not implemented */; }

// threadListLock_ is read (or write) locked.
std::size_t EDFThreadPoolExecutor::getPendingTaskCountImpl() const { __builtin_trap() /* STUB: not implemented */; }

void EDFThreadPoolExecutor::fillTaskInfo(const Task& task, TaskInfo& info) { __builtin_trap() /* STUB: not implemented */; }

void EDFThreadPoolExecutor::registerTaskEnqueue(const Task& task) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
