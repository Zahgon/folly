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

#include <folly/synchronization/StripedThrottledLifoSem.h>

#include <thread>

#include <folly/portability/GFlags.h>
#include <folly/portability/SysResource.h>
#include <folly/system/ThreadName.h>
#include <folly/tracing/StaticTracepoint.h>

FOLLY_GFLAGS_DEFINE_uint64(
    folly_striped_throttled_lifo_sem_balancer_period_us,
    100'000,
    "How frequently StripedThrottledLifoSem load balancing is run");
FOLLY_GFLAGS_DEFINE_uint64(
    folly_striped_throttled_lifo_sem_balancer_backoff_us,
    1'000,
    "When an iteration of StripedThrottledLifoSem load balancing actually "
    "results in balancing operations, run the next iteration after this delay "
    "instead of a whole period");

namespace folly {

class StripedThrottledLifoSemBalancer::Worker {
 public:
  explicit Worker(StripedThrottledLifoSemBalancer& parent)
      : parent_(parent), thread_{[this] { loop(); }} { __builtin_trap() /* STUB: not implemented */; }

  ~Worker() { __builtin_trap() /* STUB: not implemented */; }

  void loop() { __builtin_trap() /* STUB: not implemented */; }

 private:
  Worker(const Worker&) = delete;
  Worker(Worker&&) = delete;
  Worker& operator=(const Worker&) = delete;
  Worker& operator=(Worker&&) = delete;

  StripedThrottledLifoSemBalancer& parent_;
  // Must be initialized before `thread_` starts.
  bool shutdown_ = false;
  std::thread thread_;
};

/* static */ StripedThrottledLifoSemBalancer&
StripedThrottledLifoSemBalancer::instance() { __builtin_trap() /* STUB: not implemented */; }

/* static */ void StripedThrottledLifoSemBalancer::ensureWorker() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
