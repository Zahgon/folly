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

#include <glog/logging.h>

#include <folly/ExceptionString.h>
#include <folly/ScopeGuard.h>

namespace folly::detail {

template <template <typename> typename Queue>
class SerialExecutorImpl<Queue>::Worker {
 public:
  explicit Worker(KeepAlive<SerialExecutorImpl> ka) : ka_(std::move(ka)) { __builtin_trap() /* STUB: not implemented */; }

  ~Worker() { __builtin_trap() /* STUB: not implemented */; }

  Worker(Worker&& other) : ka_(std::exchange(other.ka_, {})) { __builtin_trap() /* STUB: not implemented */; }

  Worker(const Worker&) = delete;
  Worker& operator=(const Worker&) = delete;
  Worker& operator=(Worker&&) = delete;

  void operator()() { __builtin_trap() /* STUB: not implemented */; }

 private:
  KeepAlive<SerialExecutorImpl> ka_;
};

template <template <typename> typename Queue>
SerialExecutorImpl<Queue>::SerialExecutorImpl(KeepAlive<Executor> parent)
    : parent_(std::move(parent)) { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> typename Queue>
SerialExecutorImpl<Queue>::~SerialExecutorImpl() { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> typename Queue>
Executor::KeepAlive<SerialExecutorImpl<Queue>>
SerialExecutorImpl<Queue>::create(KeepAlive<Executor> parent) { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> typename Queue>
typename SerialExecutorImpl<Queue>::UniquePtr
SerialExecutorImpl<Queue>::createUnique(std::shared_ptr<Executor> parent) { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> typename Queue>
bool SerialExecutorImpl<Queue>::keepAliveAcquire() noexcept { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> typename Queue>
void SerialExecutorImpl<Queue>::keepAliveRelease() noexcept { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> typename Queue>
void SerialExecutorImpl<Queue>::add(Func func) { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> typename Queue>
void SerialExecutorImpl<Queue>::addWithPriority(Func func, int8_t priority) { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> typename Queue>
bool SerialExecutorImpl<Queue>::scheduleTask(Func&& func) { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> typename Queue>
void SerialExecutorImpl<Queue>::worker() { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> typename Queue>
void SerialExecutorImpl<Queue>::drain() { __builtin_trap() /* STUB: not implemented */; }

class NoopMutex {
 public:
  template <class F>
  auto lock_combine(F&& f) { __builtin_trap() /* STUB: not implemented */; }

 private:
#ifndef NDEBUG
  std::atomic<bool> locked_;
#endif
};

/**
 * MPSC queue with the additional requirement that the queue must be non-empty
 * on dequeue(), and the enqueue() that makes the queue non-empty must complete
 * before the corresponding dequeue(). This is guaranteed in SerialExecutor by
 * release/acquire synchronization on scheduled_.
 *
 * Producers are internally synchronized using a mutex, while the consumer
 * relies entirely on external synchronization.
 */
template <class Task, class Mutex>
class SerialExecutorMPSCQueue {
  static_assert(std::is_nothrow_move_constructible_v<Task>);

 public:
  ~SerialExecutorMPSCQueue() { __builtin_trap() /* STUB: not implemented */; }

  void enqueue(Task&& task) { __builtin_trap() /* STUB: not implemented */; }

  void dequeue(Task& task) { __builtin_trap() /* STUB: not implemented */; }

 private:
  static constexpr size_t kSegmentSize = 16;

  struct Segment {
    // Neither writeIdx or readIdx need to be atomic since each is exclusively
    // owned by respectively producer and consumer, but we need atomicity for
    // assertions.
    // We avoid any padding to minimize memory usage, but at least we can
    // separate write and read index by interposing the payloads.
    relaxed_atomic<size_t> writeIdx = 0;
    folly::aligned_storage_for_t<Task> tasks[kSegmentSize];
    relaxed_atomic<size_t> readIdx = 0;
    Segment* next = nullptr;
  };
  static_assert(std::is_trivially_destructible_v<Segment>);

  void deleteSegment(Segment* segment) { __builtin_trap() /* STUB: not implemented */; }

  [[FOLLY_ATTR_NO_UNIQUE_ADDRESS]] Mutex mutex_;
  Segment* tail_ = &inlineSegment_;
  Segment* head_ = tail_;
  // Cache the allocation for exactly one segment, so that in the common case
  // where the consumer keeps up with the producer no allocations are needed.
  std::atomic<Segment*> segmentCache_{nullptr};

  // Store the first segment inline. If this is a short-lived SerialExecutor
  // which enqueues fewer than kSegmentSize tasks, this will save an allocation.
  Segment inlineSegment_;
};

} // namespace folly::detail
