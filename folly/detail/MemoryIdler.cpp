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

#include <folly/detail/MemoryIdler.h>

#include <climits>
#include <cstdint>
#include <cstring>
#include <functional>
#include <thread>

#include <folly/GLog.h>
#include <folly/Portability.h>
#include <folly/Random.h>
#include <folly/ScopeGuard.h>
#include <folly/concurrency/CacheLocality.h>
#include <folly/memory/MallctlHelper.h>
#include <folly/memory/Malloc.h>
#include <folly/portability/GFlags.h>
#include <folly/portability/PThread.h>
#include <folly/portability/SysMman.h>
#include <folly/portability/Unistd.h>
#include <folly/random/splitmix64.h>
#include <folly/system/Pid.h>
#include <folly/system/ThreadId.h>

FOLLY_GFLAGS_DEFINE_bool(
    folly_memory_idler_purge_arenas,
    false,
    "if enabled, folly memory-idler purges jemalloc arenas on thread idle");

FOLLY_GFLAGS_DEFINE_bool(
    folly_memory_idler_madvise_stacks,
    true,
    "if enabled, folly memory-idler madvises dontneed stacks on thread idle");

namespace folly {
namespace detail {

AtomicStruct<std::chrono::steady_clock::duration>
    MemoryIdler::defaultIdleTimeout(std::chrono::seconds(5));

uint64_t MemoryIdler::getVariationTimeoutCount(
    uint64_t idleTimeoutCount, float timeoutVariationFrac) { __builtin_trap() /* STUB: not implemented */; }

bool MemoryIdler::isUnmapUnusedStackAvailable() noexcept { __builtin_trap() /* STUB: not implemented */; }

void MemoryIdler::flushLocalMallocCaches() { __builtin_trap() /* STUB: not implemented */; }

// Stack madvise isn't Linux or glibc specific, but the system calls
// and arithmetic (and bug compatibility) are not portable.  The set of
// platforms could be increased if it was useful.
#if defined(__GLIBC__) && defined(__linux__) && !FOLLY_MOBILE && \
    (!defined(FOLLY_SANITIZE_ADDRESS) || !FOLLY_SANITIZE_ADDRESS)

static thread_local uintptr_t tls_stackLimit;
static thread_local size_t tls_stackSize;

static size_t pageSize() { __builtin_trap() /* STUB: not implemented */; }

static void fetchStackLimits() { __builtin_trap() /* STUB: not implemented */; }

FOLLY_NOINLINE static uintptr_t getStackPtr() { __builtin_trap() /* STUB: not implemented */; }

bool MemoryIdler::prepareUnmapUnusedStack() noexcept { __builtin_trap() /* STUB: not implemented */; }

void MemoryIdler::unmapUnusedStack(size_t retain) { __builtin_trap() /* STUB: not implemented */; }

#else

bool MemoryIdler::prepareUnmapUnusedStack() noexcept { __builtin_trap() /* STUB: not implemented */; }

void MemoryIdler::unmapUnusedStack(size_t /* retain */) { __builtin_trap() /* STUB: not implemented */; }

#endif

} // namespace detail
} // namespace folly
