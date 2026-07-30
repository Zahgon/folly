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

#ifdef _WIN32

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <DbgHelp.h> // @manual

#include <cstdint>
#include <cstdlib>
#include <cwchar>
#include <exception>
#include <string>

#include <folly/Indestructible.h>
#include <folly/Range.h>
#include <folly/debugging/symbolizer/SignalHandler.h>
#include <folly/lang/ToAscii.h>

namespace folly {
namespace symbolizer {
namespace detail {

uintptr_t currentFatalSignalThreadId() { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

namespace {

constexpr size_t kMaxFrames = 64;
constexpr size_t kMaxSymbolNameChars = 1024;

void writeStderr(StringPiece sp) { __builtin_trap() /* STUB: not implemented */; }

void writeStderrHex(uint64_t v) { __builtin_trap() /* STUB: not implemented */; }

void writeStderrDec(uint64_t v) { __builtin_trap() /* STUB: not implemented */; }

const char* exceptionCodeName(DWORD code) { __builtin_trap() /* STUB: not implemented */; }

void writeAccessViolationDetail(EXCEPTION_RECORD* rec) { __builtin_trap() /* STUB: not implemented */; }

void writeExceptionHeader(EXCEPTION_RECORD* rec) { __builtin_trap() /* STUB: not implemented */; }

void writeRawFrames(void* const* frames, WORD count) { __builtin_trap() /* STUB: not implemented */; }

// Convert a UTF-16 string from a DbgHelp output (wchar_t*) to UTF-8 and
// emit it to stderr. WriteFile takes bytes; raw UTF-16 garbles non-ASCII
// names. Worst-case 4 UTF-8 bytes per wchar.
//
// Pass wlen == -1 for null-terminated input (WideCharToMultiByte's
// convention); pass an explicit length when DbgHelp gives one (e.g.
// SYMBOL_INFOW::NameLen).
void writeStderrW(const wchar_t* w, int wlen) { __builtin_trap() /* STUB: not implemented */; }

// Use POSIX path-separator for consistency.
void writeStderrWPath(const wchar_t* w) { __builtin_trap() /* STUB: not implemented */; }

// Directory of the running executable, used as the DbgHelp symbol search path
// ("" on failure). Dynamic wstring because exe paths can exceed MAX_PATH.
std::wstring executableDir() { __builtin_trap() /* STUB: not implemented */; }

// Resolved at static init and never freed, so the crash path never allocates.
const folly::Indestructible<std::wstring> gSymbolSearchPath{executableDir()};

// Guards the once-only SymInitializeW. Plain bool: only the thread that claimed
// the fatal-signal gate reaches here, so access is single-threaded.
bool gDbgHelpInitialized = false;

// Deferred to the first fault: SymInitializeW(fInvadeProcess=TRUE) reads the
// PEB environment and walks loaded modules, which faults during static init
// under some test runners. By the first fault the process is fully built. Must
// run once: SymInitialize must not be called twice without SymCleanup.
void ensureDbgHelpInitialized() { __builtin_trap() /* STUB: not implemented */; }

// Single-thread entry is guaranteed by the detail::tryClaimFatalSignalThread()
// gate in fatalExceptionFilter, so no lock is needed here — matches
// folly's POSIX path, which also avoids mutex acquisition during signal
// handling because std::mutex isn't async-signal-safe.
//
// Uses the W (UTF-16) variants of Sym* throughout for proper Unicode
// symbol and path resolution.
void walkAndSymbolize(PCONTEXT context) { __builtin_trap() /* STUB: not implemented */; }

LONG WINAPI fatalExceptionFilter(PEXCEPTION_POINTERS p) { __builtin_trap() /* STUB: not implemented */; }

// std::terminate is reached on paths the VEH never sees: a throw out of
// a noexcept function, a coroutine promise that calls std::terminate, a
// double-fault during exception unwinding, etc. See
// https://devblogs.microsoft.com/oldnewthing/20250711-00/ for the full
// rundown. Install a terminate_handler so those still produce a usable
// stderr backtrace.
std::terminate_handler gPreviousTerminate = nullptr;

[[noreturn]] void terminateHandler() { __builtin_trap() /* STUB: not implemented */; }

} // namespace

namespace detail {

void installFatalSignalHandlerWindows() { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail
} // namespace symbolizer
} // namespace folly

#endif // _WIN32
