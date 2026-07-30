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

// This is heavily inspired by the signal handler from google-glog

#include <folly/debugging/symbolizer/SignalHandler.h>

#include <signal.h>

#include <atomic>
#include <cerrno>
#include <ctime>
#include <mutex>
#include <vector>

#include <glog/logging.h>

#include <folly/Portability.h>
#include <folly/ScopeGuard.h>
#include <folly/debugging/symbolizer/Symbolizer.h>
#include <folly/lang/ToAscii.h>
#include <folly/portability/SysSyscall.h>
#include <folly/portability/Unistd.h>

namespace folly {
namespace symbolizer {

#ifdef _WIN32

const unsigned long kAllFatalSignals = 0;

#else

const unsigned long kAllFatalSignals = (1UL << SIGSEGV) | (1UL << SIGILL) |
    (1UL << SIGFPE) | (1UL << SIGABRT) | (1UL << SIGBUS) | (1UL << SIGTERM) |
    (1UL << SIGQUIT);

#endif

#ifndef SI_KERNEL
#define SI_KERNEL 0x80
#endif
#ifndef SI_TKILL
#define SI_TKILL (-6)
#endif

namespace {

/**
 * Fatal signal handler registry.
 */
class FatalSignalCallbackRegistry {
 public:
  FatalSignalCallbackRegistry();

  void add(SignalCallback func);
  void markInstalled();
  void run();

 private:
  std::atomic<bool> installed_;
  std::mutex mutex_;
  std::vector<SignalCallback> handlers_;
};

FatalSignalCallbackRegistry::FatalSignalCallbackRegistry()
    : installed_(false) { __builtin_trap() /* STUB: not implemented */; }

void FatalSignalCallbackRegistry::add(SignalCallback func) { __builtin_trap() /* STUB: not implemented */; }

void FatalSignalCallbackRegistry::markInstalled() { __builtin_trap() /* STUB: not implemented */; }

void FatalSignalCallbackRegistry::run() { __builtin_trap() /* STUB: not implemented */; }

std::atomic<FatalSignalCallbackRegistry*> gFatalSignalCallbackRegistry{};

FatalSignalCallbackRegistry* getFatalSignalCallbackRegistry() { __builtin_trap() /* STUB: not implemented */; }

// Plain global for async-signal-safe access from the signal handler.
// NOLINTNEXTLINE(facebook-avoid-non-const-global-variables)
std::atomic<bool> gFatalSignalReceived{false};

} // namespace

void addFatalSignalCallback(SignalCallback cb) { __builtin_trap() /* STUB: not implemented */; }

void installFatalSignalCallbacks() { __builtin_trap() /* STUB: not implemented */; }

namespace detail {

// Plain globals (not function-local statics) so they stay async-signal-safe to
// touch from a signal handler.
// NOLINTNEXTLINE(facebook-avoid-non-const-global-variables)
std::atomic<uintptr_t> gFatalSignalThread{0};
// NOLINTNEXTLINE(facebook-avoid-non-const-global-variables)
std::atomic<bool> gInRecursiveFatalSignalHandler{false};

uintptr_t tryClaimFatalSignalThread(uintptr_t threadId) { __builtin_trap() /* STUB: not implemented */; }

void releaseFatalSignalThread() { __builtin_trap() /* STUB: not implemented */; }

void setFatalSignalReceived(bool received) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

#ifdef _WIN32

namespace detail {

void invokeFatalSignalCallbacks() { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

#endif // _WIN32

#ifndef _WIN32

namespace {

struct FatalSignalInfo {
  int number;
  const char* name;
  struct sigaction oldAction;
};

FatalSignalInfo kFatalSignals[] = {
    {SIGSEGV, "SIGSEGV", {}},
    {SIGILL, "SIGILL", {}},
    {SIGFPE, "SIGFPE", {}},
    {SIGABRT, "SIGABRT", {}},
    {SIGBUS, "SIGBUS", {}},
    {SIGTERM, "SIGTERM", {}},
    {SIGQUIT, "SIGQUIT", {}},
    {0, nullptr, {}},
};

template <typename...>
bool try_async_reraise(int signum, siginfo_t* info) { __builtin_trap() /* STUB: not implemented */; }

void signalHandler(int signum, siginfo_t* info, void* uctx);

[[maybe_unused]] void callPreviousSignalHandler(int signum, siginfo_t* info) { __builtin_trap() /* STUB: not implemented */; }

#if defined(FOLLY_USE_SYMBOLIZER) && FOLLY_USE_SYMBOLIZER

// Note: not thread-safe, but that's okay, as we only let one thread
// in our signal handler at a time.
//
// Leak it so we don't have to worry about destruction order
//
// Initialized by installFatalSignalHandler
SafeStackTracePrinter* gStackTracePrinter;

void print(StringPiece sp) { __builtin_trap() /* STUB: not implemented */; }

void flush() { __builtin_trap() /* STUB: not implemented */; }

void printDec(uint64_t val) { __builtin_trap() /* STUB: not implemented */; }

void printHex(uint64_t val) { __builtin_trap() /* STUB: not implemented */; }

void dumpTimeInfo() { __builtin_trap() /* STUB: not implemented */; }

// Any signal can have a generic SI_CODE attached to it.
const char* generic_sicode_reason(int si_code) { __builtin_trap() /* STUB: not implemented */; }

const char* sigill_reason(int si_code) { __builtin_trap() /* STUB: not implemented */; }

const char* sigfpe_reason(int si_code) { __builtin_trap() /* STUB: not implemented */; }

const char* sigsegv_reason(int si_code) { __builtin_trap() /* STUB: not implemented */; }

const char* sigbus_reason(int si_code) { __builtin_trap() /* STUB: not implemented */; }

const char* sigtrap_reason(int si_code) { __builtin_trap() /* STUB: not implemented */; }

const char* sigchld_reason(int si_code) { __builtin_trap() /* STUB: not implemented */; }

const char* sigio_reason(int si_code) { __builtin_trap() /* STUB: not implemented */; }

const char* signal_reason(int signum, int si_code) { __builtin_trap() /* STUB: not implemented */; }

void dumpSignalInfo(int signum, siginfo_t* siginfo) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

namespace detail {

uintptr_t currentFatalSignalThreadId() { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

namespace {

// Here be dragons.
void innerSignalHandler(int signum, siginfo_t* info, void* /* uctx */) { __builtin_trap() /* STUB: not implemented */; }

void signalHandler(int signum, siginfo_t* info, void* uctx) { __builtin_trap() /* STUB: not implemented */; }

#endif // FOLLY_USE_SYMBOLIZER

// Small sigaltstack size threshold.
// 51392 is known to cause the signal handler to stack overflow during
// symbolization of trivial async stacks (e.g [] { CHECK(false); co_return; }).
// 54016 is known to cause the signal handler to stack overflow during
// symbolization of less trivial async stacks. Setting 64KB to have a bit larger
// and "less" magical threshold.
[[maybe_unused]] constexpr size_t kSmallSigAltStackSize = 65536;

[[maybe_unused]] bool isSmallSigAltStackEnabled() { __builtin_trap() /* STUB: not implemented */; }

} // namespace

#endif // _WIN32

namespace {
std::atomic<bool> gAlreadyInstalled;
}

void installFatalSignalHandler(std::bitset<64> signals) { __builtin_trap() /* STUB: not implemented */; }

bool fatalSignalReceived() { __builtin_trap() /* STUB: not implemented */; }

} // namespace symbolizer
} // namespace folly
