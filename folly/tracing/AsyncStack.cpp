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

#include <folly/tracing/AsyncStack.h>

#include <atomic>
#include <cassert>
#include <exception>
#include <mutex>
#include <typeindex>
#include <unordered_set>

#include <glog/logging.h>
#include <glog/raw_logging.h>

#include <folly/Indestructible.h>
#include <folly/Likely.h>
#include <folly/Synchronized.h>
#include <folly/lang/Hint.h>

#if defined(__linux__)
#define FOLLY_ASYNC_STACK_ROOT_USE_PTHREAD 1
#else
#define FOLLY_ASYNC_STACK_ROOT_USE_PTHREAD 0
#endif

#if FOLLY_ASYNC_STACK_ROOT_USE_PTHREAD

#include <folly/portability/PThread.h>

// Use a global TLS key variable to make it easier for profilers/debuggers
// to lookup the current thread's AsyncStackRoot by walking the pthread
// TLS structures.
extern "C" {
// Current pthread implementation has valid keys in range 0 .. 1023.
// Initialise to some value that will be interpreted as an invalid key.
inline pthread_key_t folly_async_stack_root_tls_key = 0xFFFF'FFFFu;
}

#endif // FOLLY_ASYNC_STACK_ROOT_USE_PTHREAD

namespace {
struct SuspendedFrameTag {};
} // namespace

extern "C" {
// AsyncFrames whose stackRoot is set to this value are considered to be
// "suspended" leaves. Debuggers may look up this symbol to
// identify suspended leaves
volatile uintptr_t __folly_suspended_frame_cookie{
    std::hash<std::type_index>{}(std::type_index(typeid(SuspendedFrameTag)))};

volatile bool __folly_instrumented_frame_tracking_enabled = folly::kIsDebug;

volatile std::unordered_set<folly::AsyncStackFrame*>* __folly_leaf_frame_store{
    nullptr};
}

namespace folly {

namespace {

#if FOLLY_ASYNC_STACK_ROOT_USE_PTHREAD
static pthread_once_t initialiseTlsKeyFlag = PTHREAD_ONCE_INIT;

static void ensureAsyncRootTlsKeyIsInitialised() noexcept { __builtin_trap() /* STUB: not implemented */; }

#endif

struct AsyncStackRootHolder {
#if FOLLY_ASYNC_STACK_ROOT_USE_PTHREAD
  AsyncStackRootHolder() noexcept { __builtin_trap() /* STUB: not implemented */; }
#endif

  AsyncStackRoot* get() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  void set(AsyncStackRoot* root) noexcept { __builtin_trap() /* STUB: not implemented */; }

  void set_relaxed(AsyncStackRoot* root) noexcept { __builtin_trap() /* STUB: not implemented */; }

  std::atomic<AsyncStackRoot*> value{nullptr};
};

static thread_local AsyncStackRootHolder currentThreadAsyncStackRoot;

} // namespace

AsyncStackRoot* tryGetCurrentAsyncStackRoot() noexcept { __builtin_trap() /* STUB: not implemented */; }

AsyncStackRoot* exchangeCurrentAsyncStackRoot(
    AsyncStackRoot* newRoot) noexcept { __builtin_trap() /* STUB: not implemented */; }

namespace detail {

ScopedAsyncStackRoot::ScopedAsyncStackRoot(
    void* framePointer, void* returnAddress) noexcept { __builtin_trap() /* STUB: not implemented */; }

ScopedAsyncStackRoot::~ScopedAsyncStackRoot() { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail
} // namespace folly

namespace folly {

FOLLY_NOINLINE static void* get_return_address() noexcept { __builtin_trap() /* STUB: not implemented */; }

// This function is a special function that returns an address
// that can be used as a return-address and that will resolve
// debug-info to itself.
FOLLY_NOINLINE static void* detached_task() noexcept { __builtin_trap() /* STUB: not implemented */; }

AsyncStackRoot& getCurrentAsyncStackRoot() noexcept { __builtin_trap() /* STUB: not implemented */; }

AsyncStackFrame::AsyncStackFrame(MakeDetachedRootFrame) noexcept { __builtin_trap() /* STUB: not implemented */; }

AsyncStackFrame& getDetachedRootAsyncStackFrame() noexcept { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_HAS_COROUTINES

FOLLY_NOINLINE void resumeCoroutineWithNewAsyncStackRoot(
    coro::coroutine_handle<> h, folly::AsyncStackFrame& frame) noexcept { __builtin_trap() /* STUB: not implemented */; }

#endif // FOLLY_HAS_COROUTINES

namespace {
auto& suspendedLeafFrames() { __builtin_trap() /* STUB: not implemented */; }
} // namespace

void activateSuspendedLeaf(AsyncStackFrame& leafFrame) noexcept { __builtin_trap() /* STUB: not implemented */; }

bool isSuspendedLeafActive(AsyncStackFrame& leafFrame) noexcept { __builtin_trap() /* STUB: not implemented */; }

void deactivateSuspendedLeaf(AsyncStackFrame& leafFrame) noexcept { __builtin_trap() /* STUB: not implemented */; }

void sweepSuspendedLeafFrames(folly::FunctionRef<void(AsyncStackFrame*)> fn) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
