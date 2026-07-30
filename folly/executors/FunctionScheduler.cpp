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

#include <folly/executors/FunctionScheduler.h>

#include <random>

#include <glog/logging.h>

#include <folly/Conv.h>
#include <folly/Random.h>
#include <folly/String.h>
#include <folly/system/ThreadName.h>

using std::chrono::microseconds;
using std::chrono::steady_clock;

namespace folly {

namespace {

struct ConsistentDelayFunctor {
  const microseconds constInterval;

  explicit ConsistentDelayFunctor(microseconds interval)
      : constInterval(interval) { __builtin_trap() /* STUB: not implemented */; }

  steady_clock::time_point operator()(
      steady_clock::time_point curNextRunTime,
      steady_clock::time_point curTime) const { __builtin_trap() /* STUB: not implemented */; }
};

struct ConstIntervalFunctor {
  const microseconds constInterval;

  explicit ConstIntervalFunctor(microseconds interval)
      : constInterval(interval) { __builtin_trap() /* STUB: not implemented */; }

  microseconds operator()() const { __builtin_trap() /* STUB: not implemented */; }
};

struct PoissonDistributionFunctor {
  std::default_random_engine generator;
  std::poisson_distribution<microseconds::rep> poissonRandom;

  explicit PoissonDistributionFunctor(microseconds meanPoissonUsec)
      : poissonRandom(meanPoissonUsec.count()) { __builtin_trap() /* STUB: not implemented */; }

  microseconds operator()() { __builtin_trap() /* STUB: not implemented */; }
};

struct UniformDistributionFunctor {
  std::default_random_engine generator;
  std::uniform_int_distribution<microseconds::rep> dist;

  UniformDistributionFunctor(microseconds minInterval, microseconds maxInterval)
      : generator(Random::rand32()),
        dist(minInterval.count(), maxInterval.count()) { __builtin_trap() /* STUB: not implemented */; }

  microseconds operator()() { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace

FunctionScheduler::FunctionScheduler() = default;

FunctionScheduler::~FunctionScheduler() { __builtin_trap() /* STUB: not implemented */; }

void FunctionScheduler::addFunction(
    Function<void()>&& cb,
    microseconds interval,
    StringPiece nameID,
    microseconds startDelay) { __builtin_trap() /* STUB: not implemented */; }

void FunctionScheduler::addFunction(
    Function<void()>&& cb,
    microseconds interval,
    const LatencyDistribution& latencyDistr,
    StringPiece nameID,
    microseconds startDelay) { __builtin_trap() /* STUB: not implemented */; }

void FunctionScheduler::addFunctionOnce(
    Function<void()>&& cb, StringPiece nameID, microseconds startDelay) { __builtin_trap() /* STUB: not implemented */; }

void FunctionScheduler::addFunctionUniformDistribution(
    Function<void()>&& cb,
    microseconds minInterval,
    microseconds maxInterval,
    StringPiece nameID,
    microseconds startDelay) { __builtin_trap() /* STUB: not implemented */; }

void FunctionScheduler::addFunctionConsistentDelay(
    Function<void()>&& cb,
    microseconds interval,
    StringPiece nameID,
    microseconds startDelay) { __builtin_trap() /* STUB: not implemented */; }

void FunctionScheduler::addFunctionGenericDistribution(
    Function<void()>&& cb,
    IntervalDistributionFunc&& intervalFunc,
    const std::string& nameID,
    const std::string& intervalDescr,
    microseconds startDelay) { __builtin_trap() /* STUB: not implemented */; }

void FunctionScheduler::addFunctionGenericNextRunTimeFunctor(
    Function<void()>&& cb,
    NextRunTimeFunc&& fn,
    const std::string& nameID,
    const std::string& intervalDescr,
    microseconds startDelay) { __builtin_trap() /* STUB: not implemented */; }

template <typename RepeatFuncNextRunTimeFunc>
void FunctionScheduler::addFunctionToHeapChecked(
    Function<void()>&& cb,
    RepeatFuncNextRunTimeFunc&& fn,
    const std::string& nameID,
    const std::string& intervalDescr,
    microseconds startDelay,
    bool runOnce) { __builtin_trap() /* STUB: not implemented */; }

void FunctionScheduler::addFunctionInternal(
    Function<void()>&& cb,
    NextRunTimeFunc&& fn,
    const std::string& nameID,
    const std::string& intervalDescr,
    microseconds startDelay,
    bool runOnce) { __builtin_trap() /* STUB: not implemented */; }

void FunctionScheduler::addFunctionInternal(
    Function<void()>&& cb,
    IntervalDistributionFunc&& fn,
    const std::string& nameID,
    const std::string& intervalDescr,
    microseconds startDelay,
    bool runOnce) { __builtin_trap() /* STUB: not implemented */; }

bool FunctionScheduler::cancelFunctionWithLock(
    std::unique_lock<std::mutex>& lock, StringPiece nameID) { __builtin_trap() /* STUB: not implemented */; }

bool FunctionScheduler::cancelFunction(StringPiece nameID) { __builtin_trap() /* STUB: not implemented */; }

bool FunctionScheduler::cancelFunctionAndWait(StringPiece nameID) { __builtin_trap() /* STUB: not implemented */; }

void FunctionScheduler::cancelFunction(
    const std::unique_lock<std::mutex>& l, RepeatFunc* it) { __builtin_trap() /* STUB: not implemented */; }

bool FunctionScheduler::cancelAllFunctionsWithLock(
    std::unique_lock<std::mutex>& lock) { __builtin_trap() /* STUB: not implemented */; }

void FunctionScheduler::cancelAllFunctions() { __builtin_trap() /* STUB: not implemented */; }

void FunctionScheduler::cancelAllFunctionsAndWait() { __builtin_trap() /* STUB: not implemented */; }

bool FunctionScheduler::resetFunctionTimer(StringPiece nameID) { __builtin_trap() /* STUB: not implemented */; }

bool FunctionScheduler::start() { __builtin_trap() /* STUB: not implemented */; }

bool FunctionScheduler::shutdown() { __builtin_trap() /* STUB: not implemented */; }

// Use a dedicated method for sleeping in the main loop, so it can be identified
// easily in profiles and traces.
FOLLY_NOINLINE void FunctionScheduler::waitForWork(
    std::unique_lock<std::mutex>& lock) { __builtin_trap() /* STUB: not implemented */; }
FOLLY_NOINLINE void FunctionScheduler::waitForWork(
    std::unique_lock<std::mutex>& lock,
    std::chrono::steady_clock::duration timeout) { __builtin_trap() /* STUB: not implemented */; }

void FunctionScheduler::run() { __builtin_trap() /* STUB: not implemented */; }

void FunctionScheduler::runOneFunction(
    std::unique_lock<std::mutex>& lock, steady_clock::time_point now) { __builtin_trap() /* STUB: not implemented */; }

void FunctionScheduler::addFunctionToHeap(
    const std::unique_lock<std::mutex>& lock,
    std::unique_ptr<RepeatFunc> func) { __builtin_trap() /* STUB: not implemented */; }

void FunctionScheduler::setThreadName(StringPiece threadName) { __builtin_trap() /* STUB: not implemented */; }

void FunctionScheduler::clearHeap() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
