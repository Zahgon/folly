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

#include <folly/Chrono.h>
#include <folly/ExceptionString.h>
#include <folly/Function.h>
#include <folly/executors/DrivableExecutor.h>
#include <folly/executors/SequencedExecutor.h>
#include <folly/io/async/NotificationQueue.h>
#include <folly/portability/GFlags.h>
#include <folly/python/Weak.h>

FOLLY_GFLAGS_DECLARE_uint32(folly_asyncio_executor_drive_time_slice_ms);

namespace folly {
namespace python {

class AsyncioExecutor : public DrivableExecutor {
 public:
  ~AsyncioExecutor() override { __builtin_trap() /* STUB: not implemented */; }

 protected:
  /**
   * This function must be called before the parent python loop is closed. It
   * takes care of draining any pending callbacks and destroying the executor
   * instance.
   */
  void drop() noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool keepAliveAcquire() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void keepAliveRelease() noexcept override { __builtin_trap() /* STUB: not implemented */; }

 private:
  std::atomic<size_t> keepAliveCounter_{1};
};

// Helper to ensure that `drop` is called reliably
template <typename Derived>
class DroppableAsyncioExecutor : public AsyncioExecutor {
 public:
  struct Deleter {
    void operator()(Derived* ptr) { __builtin_trap() /* STUB: not implemented */; }
  };

  using PtrType = std::unique_ptr<Derived, Deleter>;

  template <typename... Args>
  static PtrType create(Args&&... args) noexcept { __builtin_trap() /* STUB: not implemented */; }
};

class NotificationQueueAsyncioExecutor
    : public DroppableAsyncioExecutor<NotificationQueueAsyncioExecutor>,
      public SequencedExecutor {
 public:
  using Func = folly::Func;
  using Clock = folly::chrono::coarse_steady_clock;

  NotificationQueueAsyncioExecutor() noexcept
      : driveTimeSlice_(getDefaultTimeSlice()) { __builtin_trap() /* STUB: not implemented */; }
  explicit NotificationQueueAsyncioExecutor(
      std::chrono::milliseconds driveTimeSlice) noexcept
      : driveTimeSlice_(driveTimeSlice) { __builtin_trap() /* STUB: not implemented */; }

  struct Stats {
    size_t driveCount{0};
  };

  void add(Func func) override { __builtin_trap() /* STUB: not implemented */; }

  int fileno() const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Drive does work while messages remain in the queue
   * for time slice duration.
   *
   * This ensures a healthy compromise between spending too many resources
   * going back and forth between Python EventLoop & AsyncioExecutor,
   * while still ensuring that we are properly interleaving Native & Python
   * work.
   *
   * This is inspired from the same logic in EventBase
   * (see setLoopCallbacksTimeslice)
   */
  void drive() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  const Stats& stats() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  folly::NotificationQueue<Func> queue_;
  folly::NotificationQueue<Func>::SimpleConsumer consumer_{queue_};

  static std::chrono::milliseconds getDefaultTimeSlice();
  std::chrono::milliseconds driveTimeSlice_{0};

  Stats stats_;
}; // NotificationQueueAsyncioExecutor

} // namespace python
} // namespace folly
