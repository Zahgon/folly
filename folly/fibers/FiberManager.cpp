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

#include <folly/fibers/FiberManagerInternal.h>

#include <csignal>

#include <cassert>

#include <glog/logging.h>

#include <folly/fibers/Fiber.h>
#include <folly/fibers/LoopController.h>

#include <folly/ConstexprMath.h>
#include <folly/SingletonThreadLocal.h>
#include <folly/memory/SanitizeAddress.h>
#include <folly/portability/Config.h>
#include <folly/portability/SysSyscall.h>
#include <folly/portability/Unistd.h>
#include <folly/synchronization/SanitizeThread.h>

namespace std {
template <>
struct hash<folly::fibers::FiberManager::Options> {
  ssize_t operator()(const folly::fibers::FiberManager::Options& opts) const { __builtin_trap() /* STUB: not implemented */; }
};
} // namespace std

namespace folly {
namespace fibers {

void FiberManager::defaultExceptionCallback(
    const std::exception_ptr& eptr, StringPiece context) { __builtin_trap() /* STUB: not implemented */; }

auto FiberManager::FrozenOptions::create(const Options& options) -> ssize_t { __builtin_trap() /* STUB: not implemented */; }

/* static */ FiberManager*& FiberManager::getCurrentFiberManager() { __builtin_trap() /* STUB: not implemented */; }

FiberManager::FiberManager(
    std::unique_ptr<LoopController> loopController, Options options)
    : FiberManager(LocalType<void>(), std::move(loopController), options) { __builtin_trap() /* STUB: not implemented */; }

FiberManager::~FiberManager() { __builtin_trap() /* STUB: not implemented */; }

LoopController& FiberManager::loopController() { __builtin_trap() /* STUB: not implemented */; }

const LoopController& FiberManager::loopController() const { __builtin_trap() /* STUB: not implemented */; }

bool FiberManager::hasTasks() const { __builtin_trap() /* STUB: not implemented */; }

bool FiberManager::isRemoteScheduled() const { __builtin_trap() /* STUB: not implemented */; }

Fiber* FiberManager::getFiber() { __builtin_trap() /* STUB: not implemented */; }

void FiberManager::setExceptionCallback(FiberManager::ExceptionCallback ec) { __builtin_trap() /* STUB: not implemented */; }

size_t FiberManager::fibersAllocated() const { __builtin_trap() /* STUB: not implemented */; }

size_t FiberManager::fibersPoolSize() const { __builtin_trap() /* STUB: not implemented */; }

size_t FiberManager::stackHighWatermark() const { __builtin_trap() /* STUB: not implemented */; }

void FiberManager::remoteReadyInsert(Fiber* fiber) { __builtin_trap() /* STUB: not implemented */; }

void FiberManager::addObserver(ExecutionObserver* observer) { __builtin_trap() /* STUB: not implemented */; }

void FiberManager::removeObserver(ExecutionObserver* observer) { __builtin_trap() /* STUB: not implemented */; }

ExecutionObserver::List& FiberManager::getObserverList() { __builtin_trap() /* STUB: not implemented */; }

void FiberManager::setPreemptRunner(InlineFunctionRunner* preemptRunner) { __builtin_trap() /* STUB: not implemented */; }

void FiberManager::doFibersPoolResizing() { __builtin_trap() /* STUB: not implemented */; }

void FiberManager::FibersPoolResizer::run() { __builtin_trap() /* STUB: not implemented */; }

void FiberManager::registerStartSwitchStackWithAsan(
    void** saveFakeStack, const void* stackBottom, size_t stackSize) { __builtin_trap() /* STUB: not implemented */; }

void FiberManager::registerFinishSwitchStackWithAsan(
    void* saveFakeStack, const void** saveStackBottom, size_t* saveStackSize) { __builtin_trap() /* STUB: not implemented */; }

void FiberManager::freeFakeStack(void* fakeStack) { __builtin_trap() /* STUB: not implemented */; }

void FiberManager::unpoisonFiberStack(const Fiber* fiber) { __builtin_trap() /* STUB: not implemented */; }

// TVOS and WatchOS platforms have SIGSTKSZ but not sigaltstack
#if defined(SIGSTKSZ) && !FOLLY_APPLE_TVOS && !FOLLY_APPLE_WATCHOS

namespace {

bool hasAlternateStack() { __builtin_trap() /* STUB: not implemented */; }

int setAlternateStack(char* sp, size_t size) { __builtin_trap() /* STUB: not implemented */; }

int unsetAlternateStack() { __builtin_trap() /* STUB: not implemented */; }

class ScopedAlternateSignalStack {
 public:
  ScopedAlternateSignalStack() { __builtin_trap() /* STUB: not implemented */; }

  ScopedAlternateSignalStack(ScopedAlternateSignalStack&&) = default;
  ScopedAlternateSignalStack& operator=(ScopedAlternateSignalStack&&) = default;

  ~ScopedAlternateSignalStack() { __builtin_trap() /* STUB: not implemented */; }

 private:
  std::unique_ptr<char[]> stack_;
};
} // namespace

void FiberManager::maybeRegisterAlternateSignalStack() { __builtin_trap() /* STUB: not implemented */; }

#else

void FiberManager::maybeRegisterAlternateSignalStack() { __builtin_trap() /* STUB: not implemented */; }

#endif

} // namespace fibers
} // namespace folly
