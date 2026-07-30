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

#include <folly/debugging/symbolizer/StackTrace.h>
#include <folly/tracing/AsyncStack.h>

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <memory>
#include <optional>

#include <folly/Portability.h>
#include <folly/portability/Config.h>

#if defined(FOLLY_HAVE_LIBUNWIND) && FOLLY_HAVE_LIBUNWIND
// Must be first to ensure that UNW_LOCAL_ONLY is defined
#define UNW_LOCAL_ONLY 1
#include <folly/portability/Libunwind.h>
#endif

#if defined(FOLLY_HAVE_BACKTRACE) && FOLLY_HAVE_BACKTRACE
#include <execinfo.h> // @donotremove
#endif

// Weak symbols for frame-pointer unwinder integration.
// A bridge library in folly/facebook/ provides strong definitions that
// delegate to services_efficiency/backtrace. If the bridge is not linked,
// these remain nullptr and the code falls back to libunwind/DWARF.
// When the backtrace library becomes public/OSS, folly can take a direct
// dependency and these weak symbols can be removed.
#if FOLLY_HAVE_WEAK_SYMBOLS
extern "C" FOLLY_ATTR_WEAK bool folly_debugging_have_proc_map_query();
extern "C" FOLLY_ATTR_WEAK void folly_debugging_backtrace_raw(
    void** vec, unsigned* len, unsigned max_len);
#else
static bool (*folly_debugging_have_proc_map_query)() = nullptr;
static void (*folly_debugging_backtrace_raw)(
    void** vec, unsigned* len, unsigned max_len) = nullptr;
#endif

namespace folly {
namespace symbolizer {

namespace {
// force a getStackTrace to work around a race condition in the
// libunwind tdep_init
static uintptr_t sAddr = 0;
static ssize_t sInit = getStackTrace(&sAddr, 0);

// Uses the C++11 "magic static" pattern: `available` is initialized once on
// first call, with thread-safety guaranteed by the C++ standard.
static bool isProcMapQueryAvailable() noexcept { __builtin_trap() /* STUB: not implemented */; }

// Eagerly run this TU's magic-static during the static-init phase (before
// main) so have_proc_map_query()'s pthread_once is completed ahead of normal
// first use in signal handlers. This ordering is only guaranteed within this
// translation unit; cross-TU dynamic-init order is unspecified.
static const bool sProcMapQueryInit = isProcMapQueryAvailable();

// Runtime opt-in check via environment variable.
// The frame-pointer unwinder is enabled only when FOLLY_FB_UNWINDER_ENABLED is
// set to exactly "1"; any other value (or unset) leaves it disabled.
static bool isFramePointerUnwinderEnabled() noexcept { __builtin_trap() /* STUB: not implemented */; }

// Force initialization of enable flag during static init phase.
static const bool sFramePointerUnwinderEnabledInit =
    isFramePointerUnwinderEnabled();

// Returns frame count (>= 0) when the frame-pointer unwinder is enabled,
// available, and produced at least one frame; returns -1 otherwise (caller
// should fall through to the next unwinder). Mirrors the ssize_t/-1
// convention used by getStackTraceInPlace and the public stack-trace APIs.
FOLLY_ALWAYS_INLINE ssize_t
tryFramePointerUnwind(uintptr_t* addresses, size_t maxAddresses) noexcept { __builtin_trap() /* STUB: not implemented */; }
} // namespace

ssize_t getStackTrace(
    [[maybe_unused]] uintptr_t* addresses,
    [[maybe_unused]] size_t maxAddresses) { __builtin_trap() /* STUB: not implemented */; }

namespace {

// Heuristic for guessing the maximum stack frame size. This is needed to ensure
// we do not have stack corruption while walking the stack.
constexpr size_t kMaxExpectedStackFrameSizeLg2 = sizeof(size_t) == 8
    ? 36 // 64GB
    : 28 // 256MB
    ;
constexpr size_t kMaxExpectedStackFrameSize //
    = size_t(1) << kMaxExpectedStackFrameSizeLg2;

#if defined(FOLLY_HAVE_LIBUNWIND) && FOLLY_HAVE_LIBUNWIND

struct FrameInfo {
  /// The instruction pointer (ip) of the frame.
  uintptr_t uip;
  bool isSignalFrame;

  inline uintptr_t getAdjustedInstructionPointer(
      std::optional<FrameInfo> frameInfoPrev) const { __builtin_trap() /* STUB: not implemented */; }
};

/// Gets the `FrameInfo` from libunwind and stores it in the out ref parameter.
///
/// @return true on success and false on error.
inline bool getFrameInfo(unw_cursor_t* cursor, FrameInfo& frameInfo) { __builtin_trap() /* STUB: not implemented */; }

// on ppc64le, fails with
// function can never be inlined because it uses setjmp
#if FOLLY_PPC64 == 0
FOLLY_ALWAYS_INLINE
#endif
ssize_t getStackTraceInPlace(
    unw_context_t& context,
    unw_cursor_t& cursor,
    uintptr_t* addresses,
    size_t maxAddresses) { __builtin_trap() /* STUB: not implemented */; }

#endif // FOLLY_HAVE_LIBUNWIND
} // namespace

ssize_t getStackTraceSafe(
    [[maybe_unused]] uintptr_t* addresses,
    [[maybe_unused]] size_t maxAddresses) { __builtin_trap() /* STUB: not implemented */; }

ssize_t getStackTraceHeap(
    [[maybe_unused]] uintptr_t* addresses,
    [[maybe_unused]] size_t maxAddresses) { __builtin_trap() /* STUB: not implemented */; }

namespace {
// Helper struct for manually walking the stack using stack frame pointers
struct StackFrame {
  StackFrame* parentFrame;
  void* returnAddress;
};

FOLLY_DISABLE_THREAD_SANITIZER size_t walkNormalStack(
    uintptr_t* addresses,
    size_t maxAddresses,
    StackFrame* normalStackFrame,
    StackFrame* normalStackFrameStop) { __builtin_trap() /* STUB: not implemented */; }

struct WalkAsyncStackResult {
  // Number of frames added in this walk
  size_t numFrames{0};
  // Normal stack frame to start the next normal stack walk
  StackFrame* normalStackFrame{nullptr};
  StackFrame* normalStackFrameStop{nullptr};
  // Async stack frame to start the next async stack walk after the next
  // normal stack walk
  AsyncStackFrame* asyncStackFrame{nullptr};
};

WalkAsyncStackResult walkAsyncStack(
    uintptr_t* addresses,
    size_t maxAddresses,
    AsyncStackFrame* asyncStackFrame) { __builtin_trap() /* STUB: not implemented */; }
} // namespace

FOLLY_NOINLINE ssize_t
getAsyncStackTraceSafe(uintptr_t* addresses, size_t maxAddresses) { __builtin_trap() /* STUB: not implemented */; }

} // namespace symbolizer
} // namespace folly
