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

#include <folly/executors/Codel.h>

#include <algorithm>
#include <stdexcept>

#include <folly/portability/GFlags.h>

FOLLY_GFLAGS_DEFINE_int32(
    codel_interval, 100, "Codel default interval time in ms");
FOLLY_GFLAGS_DEFINE_int32(
    codel_target_delay, 5, "Target codel queueing delay in ms");

using namespace std::chrono;

namespace folly {

Codel::Codel()
    : Codel(
          Codel::Options()
              .setInterval(milliseconds(FLAGS_codel_interval))
              .setTargetDelay(milliseconds(FLAGS_codel_target_delay))) { __builtin_trap() /* STUB: not implemented */; }

Codel::Codel(const Options& options)
    : codelMinDelayNs_(0),
      codelIntervalTimeNs_(
          duration_cast<nanoseconds>(steady_clock::now().time_since_epoch())
              .count()),
      targetDelay_(options.targetDelay()),
      interval_(options.interval()),
      codelResetDelay_(true),
      overloaded_(false) { __builtin_trap() /* STUB: not implemented */; }

bool Codel::overloaded_explicit_now(
    nanoseconds delay, steady_clock::time_point now) { __builtin_trap() /* STUB: not implemented */; }

int Codel::getLoad() { __builtin_trap() /* STUB: not implemented */; }

void Codel::setOptions(Options const& options) { __builtin_trap() /* STUB: not implemented */; }

const Codel::Options Codel::getOptions() const { __builtin_trap() /* STUB: not implemented */; }

nanoseconds Codel::getMinDelay() { __builtin_trap() /* STUB: not implemented */; }

steady_clock::time_point Codel::getIntervalTime() { __builtin_trap() /* STUB: not implemented */; }

milliseconds Codel::getSloughTimeout(milliseconds delay) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
