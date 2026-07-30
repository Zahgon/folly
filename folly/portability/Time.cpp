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

#include <folly/portability/Time.h>

#include <folly/CPortability.h>
#include <folly/Likely.h> // IWYU pragma: keep -- used in __MACH__ blocks
#include <folly/Utility.h>

#include <cassert>

#include <chrono>

template <typename _Rep, typename _Period>
static void duration_to_ts(
    std::chrono::duration<_Rep, _Period> d, struct timespec* ts) { __builtin_trap() /* STUB: not implemented */; }

#if !FOLLY_HAVE_CLOCK_GETTIME || FOLLY_FORCE_CLOCK_GETTIME_DEFINITION
#if defined(__MACH__) && __MACH__
#include <errno.h>
#include <mach/mach_init.h> // @manual
#include <mach/mach_port.h> // @manual
#include <mach/mach_time.h> // @manual
#include <mach/mach_types.h> // @manual
#include <mach/task.h> // @manual
#include <mach/thread_act.h> // @manual
#include <mach/vm_map.h> // @manual

static std::chrono::nanoseconds time_value_to_ns(time_value_t t) { __builtin_trap() /* STUB: not implemented */; }

static int clock_process_cputime(struct timespec* ts) { __builtin_trap() /* STUB: not implemented */; }

static int clock_thread_cputime(struct timespec* ts) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ATTR_WEAK int clock_gettime(clockid_t clk_id, struct timespec* ts) { __builtin_trap() /* STUB: not implemented */; }

int clock_getres(clockid_t clk_id, struct timespec* ts) { __builtin_trap() /* STUB: not implemented */; }
#elif defined(_WIN32)
#include <errno.h>
#include <locale.h>
#include <stdint.h>
#include <stdlib.h>

#include <folly/portability/Windows.h>

using unsigned_nanos = std::chrono::duration<uint64_t, std::nano>;

static unsigned_nanos filetimeToUnsignedNanos(FILETIME ft) { __builtin_trap() /* STUB: not implemented */; }

extern "C" int clock_getres(clockid_t clock_id, struct timespec* res) { __builtin_trap() /* STUB: not implemented */; }

extern "C" int clock_gettime(clockid_t clock_id, struct timespec* tp) { __builtin_trap() /* STUB: not implemented */; }
#else
#error No clock_gettime(3) compatibility wrapper available for this platform.
#endif
#endif

#ifdef _WIN32
#include <iomanip>
#include <sstream>

#include <folly/portability/Windows.h>

extern "C" {
char* asctime_r(const tm* tm, char* buf) { __builtin_trap() /* STUB: not implemented */; }

char* ctime_r(const time_t* t, char* buf) { __builtin_trap() /* STUB: not implemented */; }

tm* gmtime_r(const time_t* t, tm* res) { __builtin_trap() /* STUB: not implemented */; }

tm* localtime_r(const time_t* t, tm* o) { __builtin_trap() /* STUB: not implemented */; }

int nanosleep(const struct timespec* request, struct timespec* remain) { __builtin_trap() /* STUB: not implemented */; }

char* strptime(
    const char* __restrict s,
    const char* __restrict f,
    struct tm* __restrict tm) { __builtin_trap() /* STUB: not implemented */; }

time_t timelocal(tm* tm) { __builtin_trap() /* STUB: not implemented */; }

time_t timegm(tm* tm) { __builtin_trap() /* STUB: not implemented */; }
}
#endif
