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

#include <folly/system/ThreadName.h>

#include <type_traits>

#include <folly/Portability.h>
#include <folly/ScopeGuard.h>
#include <folly/Traits.h>
#include <folly/portability/PThread.h>
#include <folly/portability/Windows.h>

#ifdef _WIN32
#include <strsafe.h> // @manual
#endif

// Android only, prctl is only used when pthread_setname_np
// and pthread_getname_np are not avilable.
#if defined(__linux__)
#define FOLLY_DETAIL_HAS_PRCTL_PR_SET_NAME 1
#else
#define FOLLY_DETAIL_HAS_PRCTL_PR_SET_NAME 0
#endif

#if FOLLY_DETAIL_HAS_PRCTL_PR_SET_NAME
#include <sys/prctl.h>
#endif

// This looks a bit weird, but it's necessary to avoid
// having an undefined compiler function called.
#if defined(__GLIBC__) && !defined(__APPLE__) && !defined(__ANDROID__)
// has pthread_setname_np(pthread_t, const char*) (2 params)
#define FOLLY_HAS_PTHREAD_SETNAME_NP_THREAD_NAME 1
// pthread_setname_np was introduced in Android NDK version 9
#elif defined(__ANDROID__) && __ANDROID_API__ >= 9
#define FOLLY_HAS_PTHREAD_SETNAME_NP_THREAD_NAME 1
#else
#define FOLLY_HAS_PTHREAD_SETNAME_NP_THREAD_NAME 0
#endif

#if defined(__APPLE__)
#define FOLLY_HAS_PTHREAD_SETNAME_NP_NAME 1
#else
#define FOLLY_HAS_PTHREAD_SETNAME_NP_NAME 0
#endif // defined(__APPLE__)

namespace folly {

namespace {

#if FOLLY_HAVE_PTHREAD && !defined(_WIN32)
pthread_t stdTidToPthreadId(std::thread::id tid) { __builtin_trap() /* STUB: not implemented */; }
#endif

} // namespace

bool canSetCurrentThreadName() { __builtin_trap() /* STUB: not implemented */; }

bool canSetOtherThreadName() { __builtin_trap() /* STUB: not implemented */; }

static constexpr size_t kMaxThreadNameLength = 16;

#if FOLLY_HAVE_PTHREAD
static Optional<std::string> getPThreadName(pthread_t pid) { __builtin_trap() /* STUB: not implemented */; }
#endif

Optional<std::string> getThreadName(std::thread::id id) { __builtin_trap() /* STUB: not implemented */; } // namespace folly

Optional<std::string> getCurrentThreadName() { __builtin_trap() /* STUB: not implemented */; }

namespace {
#ifdef _WIN32

typedef HRESULT(__stdcall* SetThreadDescriptionFn)(HANDLE, PCWSTR);

SetThreadDescriptionFn getSetThreadDescription() { __builtin_trap() /* STUB: not implemented */; }

bool setThreadNameWindowsViaDescription(DWORD id, StringPiece name) noexcept { __builtin_trap() /* STUB: not implemented */; }
bool setThreadNameWindowsViaDebugger(DWORD id, StringPiece name) noexcept { __builtin_trap() /* STUB: not implemented */; }

bool setThreadNameWindows(std::thread::id tid, StringPiece name) { __builtin_trap() /* STUB: not implemented */; }

#endif
} // namespace

bool setThreadName(std::thread::id tid, StringPiece name) { __builtin_trap() /* STUB: not implemented */; }

bool setThreadName(pthread_t pid, StringPiece name) { __builtin_trap() /* STUB: not implemented */; }

bool setThreadName(StringPiece name) { __builtin_trap() /* STUB: not implemented */; }
} // namespace folly
