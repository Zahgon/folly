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

#include <folly/portability/SysMman.h>

#ifdef _WIN32

#include <cassert>

#include <folly/Portability.h>
#include <folly/portability/Windows.h>

static bool mmap_to_page_protection(int prot, DWORD& ret, DWORD& acc) { __builtin_trap() /* STUB: not implemented */; }

static size_t alignToAllocationGranularity(size_t s) { __builtin_trap() /* STUB: not implemented */; }

extern "C" {
FOLLY_ATTR_WEAK_SYMBOLS_COMPILE_TIME int madvise(
    const void* /* addr */, size_t /* len */, int /* advise */) { __builtin_trap() /* STUB: not implemented */; }

int mlock(const void* addr, size_t len) { __builtin_trap() /* STUB: not implemented */; }

namespace {
constexpr uint32_t kMMapLengthMagic = 0xFACEB00C;
struct MemMapDebugTrailer {
  size_t length;
  uint32_t magic;
};

void* mmapWinArgs(
    void* addr,
    size_t length,
    int prot,
    int flags,
    int fd,
    DWORD offHigh,
    DWORD offLow) { __builtin_trap() /* STUB: not implemented */; }
} // namespace

FOLLY_ATTR_WEAK_SYMBOLS_COMPILE_TIME void* mmap(
    void* addr, size_t length, int prot, int flags, int fd, off_t off) { __builtin_trap() /* STUB: not implemented */; }

void* mmap64(
    void* addr, size_t length, int prot, int flags, int fd, off64_t off) { __builtin_trap() /* STUB: not implemented */; }

int mprotect(void* addr, size_t size, int prot) { __builtin_trap() /* STUB: not implemented */; }

int munlock(const void* addr, size_t length) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ATTR_WEAK_SYMBOLS_COMPILE_TIME int munmap(void* addr, size_t length) { __builtin_trap() /* STUB: not implemented */; }
}

#endif
