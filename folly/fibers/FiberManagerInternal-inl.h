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

#include <cassert>

#include <folly/CPortability.h>
#include <folly/Memory.h>
#include <folly/Optional.h>
#include <folly/Portability.h>
#include <folly/ScopeGuard.h>
#include <folly/Try.h>
#include <folly/fibers/Baton.h>
#include <folly/fibers/Fiber.h>
#include <folly/fibers/LoopController.h>
#include <folly/fibers/Promise.h>
#include <folly/tracing/AsyncStack.h>

namespace folly {
namespace fibers {

namespace {

inline FiberManager::Options preprocessOptions(FiberManager::Options opts) { __builtin_trap() /* STUB: not implemented */; }

template <class F>
FOLLY_NOINLINE invoke_result_t<F> runNoInline(F&& func) { __builtin_trap() /* STUB: not implemented */; }

template <class Result, class F>
FOLLY_NOINLINE void tryEmplaceWithNoInline(
    folly::Try<Result>& result, F&& func) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

inline void FiberManager::ensureLoopScheduled() { __builtin_trap() /* STUB: not implemented */; }

inline void FiberManager::activateFiber(Fiber* fiber) { __builtin_trap() /* STUB: not implemented */; }

inline void FiberManager::deactivateFiber(Fiber* fiber) { __builtin_trap() /* STUB: not implemented */; }

inline void FiberManager::runReadyFiber(Fiber* fiber) { __builtin_trap() /* STUB: not implemented */; }

inline void FiberManager::loopUntilNoReady() { __builtin_trap() /* STUB: not implemented */; }

template <typename LoopFunc>
void FiberManager::runFibersHelper(LoopFunc&& loopFunc) { __builtin_trap() /* STUB: not implemented */; }

inline size_t FiberManager::recordStackPosition(size_t position) { __builtin_trap() /* STUB: not implemented */; }

inline void FiberManager::loopUntilNoReadyImpl() { __builtin_trap() /* STUB: not implemented */; }

inline void FiberManager::runEagerFiber(Fiber* fiber) { __builtin_trap() /* STUB: not implemented */; }

inline void FiberManager::runEagerFiberImpl(Fiber* fiber) { __builtin_trap() /* STUB: not implemented */; }

inline bool FiberManager::shouldRunLoopRemote() { __builtin_trap() /* STUB: not implemented */; }

inline bool FiberManager::hasReadyTasks() const { __builtin_trap() /* STUB: not implemented */; }

// We need this to be in a struct, not inlined in addTask, because clang crashes
// otherwise.
template <typename F>
struct FiberManager::AddTaskHelper {
  class Func;

  static constexpr bool allocateInBuffer =
      sizeof(Func) <= Fiber::kUserBufferSize;

  class Func {
   public:
    Func(F&& func, FiberManager& fm) : func_(std::forward<F>(func)), fm_(fm) { __builtin_trap() /* STUB: not implemented */; }

    void operator()() { __builtin_trap() /* STUB: not implemented */; }

   private:
    F func_;
    FiberManager& fm_;
  };
};

template <typename F>
Fiber* FiberManager::createTask(F&& func, TaskOptions taskOptions) { __builtin_trap() /* STUB: not implemented */; }

template <typename F>
void FiberManager::addTask(F&& func, TaskOptions taskOptions) { __builtin_trap() /* STUB: not implemented */; }

template <typename F>
void FiberManager::addTaskEager(F&& func) { __builtin_trap() /* STUB: not implemented */; }

template <typename F>
void FiberManager::addTaskRemote(F&& func) { __builtin_trap() /* STUB: not implemented */; }

template <typename X>
struct IsRvalueRefTry {
  static const bool value = false;
};
template <typename T>
struct IsRvalueRefTry<folly::Try<T>&&> {
  static const bool value = true;
};

// We need this to be in a struct, not inlined in addTaskFinally, because clang
// crashes otherwise.
template <typename F, typename G>
struct FiberManager::AddTaskFinallyHelper {
  class Func;

  typedef invoke_result_t<F> Result;

  class Finally {
   public:
    Finally(G finally, FiberManager& fm)
        : finally_(std::move(finally)), fm_(fm) { __builtin_trap() /* STUB: not implemented */; }

    void operator()() { __builtin_trap() /* STUB: not implemented */; }

   private:
    friend class Func;

    G finally_;
    folly::Try<Result> result_;
    FiberManager& fm_;
  };

  class Func {
   public:
    Func(F func, Finally& finally)
        : func_(std::move(func)), result_(finally.result_) { __builtin_trap() /* STUB: not implemented */; }

    void operator()() { __builtin_trap() /* STUB: not implemented */; }

   private:
    F func_;
    folly::Try<Result>& result_;
  };

  static constexpr bool allocateInBuffer =
      sizeof(Func) + sizeof(Finally) <= Fiber::kUserBufferSize;
};

template <typename F, typename G>
Fiber* FiberManager::createTaskFinally(F&& func, G&& finally) { __builtin_trap() /* STUB: not implemented */; }

template <typename F, typename G>
void FiberManager::addTaskFinally(F&& func, G&& finally) { __builtin_trap() /* STUB: not implemented */; }

template <typename F, typename G>
void FiberManager::addTaskFinallyEager(F&& func, G&& finally) { __builtin_trap() /* STUB: not implemented */; }

template <typename F>
invoke_result_t<F> FiberManager::runInMainContext(F&& func) { __builtin_trap() /* STUB: not implemented */; }

inline FiberManager& FiberManager::getFiberManager() { __builtin_trap() /* STUB: not implemented */; }

inline FiberManager* FiberManager::getFiberManagerUnsafe() { __builtin_trap() /* STUB: not implemented */; }

inline bool FiberManager::hasActiveFiber() const { __builtin_trap() /* STUB: not implemented */; }

inline folly::Optional<std::chrono::nanoseconds>
FiberManager::getCurrentTaskRunningTime() const { __builtin_trap() /* STUB: not implemented */; }

inline void FiberManager::yield() { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
T& FiberManager::local() { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
T& FiberManager::localThread() { __builtin_trap() /* STUB: not implemented */; }

inline void FiberManager::initLocalData(Fiber& fiber) { __builtin_trap() /* STUB: not implemented */; }

template <typename LocalT>
FiberManager::FiberManager(
    LocalType<LocalT>,
    std::unique_ptr<LoopController> loopController__,
    Options options)
    : loopController_(std::move(loopController__)),
      stackAllocator_(options.guardPagesPerStack),
      options_(preprocessOptions(std::move(options))),
      exceptionCallback_(defaultExceptionCallback),
      fibersPoolResizer_(*this),
      localType_(typeid(LocalT)) { __builtin_trap() /* STUB: not implemented */; }

template <typename F>
typename FirstArgOf<F>::type::value_type inline await_async(F&& func) { __builtin_trap() /* STUB: not implemented */; }

template <typename F>
invoke_result_t<F> inline runInMainContext(F&& func) { __builtin_trap() /* STUB: not implemented */; }

} // namespace fibers
} // namespace folly
