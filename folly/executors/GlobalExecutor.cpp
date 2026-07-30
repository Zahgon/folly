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

#include <memory>
#include <thread>
#include <folly/executors/GlobalExecutor.h>

#include <folly/Function.h>
#include <folly/SharedMutex.h>
#include <folly/Singleton.h>
#include <folly/detail/AsyncTrace.h>
#include <folly/executors/CPUThreadPoolExecutor.h>
#include <folly/executors/IOExecutor.h>
#include <folly/executors/IOThreadPoolExecutor.h>
#include <folly/executors/InlineExecutor.h>
#include <folly/system/HardwareConcurrency.h>

using namespace folly;

FOLLY_GFLAGS_DEFINE_uint32(
    folly_global_io_executor_threads,
    0,
    "Number of threads global IOThreadPoolExecutor will create");

FOLLY_GFLAGS_DEFINE_uint32(
    folly_global_cpu_executor_threads,
    0,
    "Number of threads global CPUThreadPoolExecutor will create");

namespace {

using ImmutableGlobalCPUExecutor = CPUThreadPoolExecutor;

class GlobalTag {};

// aka InlineExecutor
class DefaultCPUExecutor : public InlineLikeExecutor {
 public:
  FOLLY_NOINLINE void add(Func f) override { __builtin_trap() /* STUB: not implemented */; }
};

Singleton<std::shared_ptr<DefaultCPUExecutor>> gDefaultGlobalCPUExecutor([] {
  return new std::shared_ptr<DefaultCPUExecutor>(new DefaultCPUExecutor{});
});

Singleton<std::shared_ptr<ImmutableGlobalCPUExecutor>, GlobalTag>
    gImmutableGlobalCPUExecutor([] {
      size_t nthreads = FLAGS_folly_global_cpu_executor_threads;
      nthreads = nthreads ? nthreads : folly::available_concurrency();
      return new std::shared_ptr<ImmutableGlobalCPUExecutor>(
          new ImmutableGlobalCPUExecutor(
              nthreads,
              std::make_shared<NamedThreadFactory>("GlobalCPUThreadPool")));
    });

Singleton<std::shared_ptr<IOThreadPoolExecutor>, GlobalTag>
    gImmutableGlobalIOExecutor([] {
      size_t nthreads = FLAGS_folly_global_io_executor_threads;
      nthreads = nthreads ? nthreads : folly::available_concurrency();
      return new std::shared_ptr<IOThreadPoolExecutor>(new IOThreadPoolExecutor(
          nthreads,
          std::make_shared<NamedThreadFactory>("GlobalIOThreadPool")));
    });

template <class ExecutorBase>
std::shared_ptr<ExecutorBase> getImmutable();

template <>
std::shared_ptr<Executor> getImmutable() { __builtin_trap() /* STUB: not implemented */; }

template <>
std::shared_ptr<IOExecutor> getImmutable() { __builtin_trap() /* STUB: not implemented */; }

template <class ExecutorBase>
class GlobalExecutor {
 public:
  explicit GlobalExecutor(
      Function<std::shared_ptr<ExecutorBase>()> constructDefault)
      : getDefault_(std::move(constructDefault)) { __builtin_trap() /* STUB: not implemented */; }

  std::shared_ptr<ExecutorBase> get() { __builtin_trap() /* STUB: not implemented */; }

  void set(std::weak_ptr<ExecutorBase> executor) { __builtin_trap() /* STUB: not implemented */; }

  // Replace the constructDefault function to use the immutable singleton
  // rather than the default singleton
  void setFromImmutable() { __builtin_trap() /* STUB: not implemented */; }

 private:
  mutable SharedMutex mutex_;
  std::weak_ptr<ExecutorBase> executor_;
  Function<std::shared_ptr<ExecutorBase>()> getDefault_;
};

LeakySingleton<GlobalExecutor<Executor>> gGlobalCPUExecutor([] {
  return new GlobalExecutor<Executor>(
      // Default global CPU executor is an InlineExecutor.
      [] {
        if (auto executorPtrPtr = gDefaultGlobalCPUExecutor.try_get()) {
          return *executorPtrPtr;
        }
        return std::shared_ptr<DefaultCPUExecutor>{};
      });
});

LeakySingleton<GlobalExecutor<IOExecutor>> gGlobalIOExecutor([] {
  return new GlobalExecutor<IOExecutor>(
      // Default global IO executor is an IOThreadPoolExecutor.
      [] { return getImmutable<IOExecutor>(); });
});
} // namespace

namespace folly {

namespace detail {
std::shared_ptr<Executor> tryGetImmutableCPUPtr() { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail

Executor::KeepAlive<> getGlobalCPUExecutor() { __builtin_trap() /* STUB: not implemented */; }

Executor::KeepAlive<> getGlobalCPUExecutorWeakRef() { __builtin_trap() /* STUB: not implemented */; }

GlobalCPUExecutorCounters getGlobalCPUExecutorCounters() { __builtin_trap() /* STUB: not implemented */; }

Executor::KeepAlive<IOExecutor> getGlobalIOExecutor() { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<Executor> getUnsafeMutableGlobalCPUExecutor() { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<Executor> getCPUExecutor() { __builtin_trap() /* STUB: not implemented */; }

void setUnsafeMutableGlobalCPUExecutorToGlobalCPUExecutor() { __builtin_trap() /* STUB: not implemented */; }

void setCPUExecutorToGlobalCPUExecutor() { __builtin_trap() /* STUB: not implemented */; }

void setUnsafeMutableGlobalCPUExecutor(std::weak_ptr<Executor> executor) { __builtin_trap() /* STUB: not implemented */; }

void setCPUExecutor(std::weak_ptr<Executor> executor) { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<IOExecutor> getUnsafeMutableGlobalIOExecutor() { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<IOExecutor> getIOExecutor() { __builtin_trap() /* STUB: not implemented */; }

void setUnsafeMutableGlobalIOExecutor(std::weak_ptr<IOExecutor> executor) { __builtin_trap() /* STUB: not implemented */; }

void setIOExecutor(std::weak_ptr<IOExecutor> executor) { __builtin_trap() /* STUB: not implemented */; }

EventBase* getUnsafeMutableGlobalEventBase() { __builtin_trap() /* STUB: not implemented */; }

EventBase* getEventBase() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
