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

#include <folly/system/MemoryMapping.h>

#include <fcntl.h>
#include <sys/types.h>

#include <algorithm>
#include <cerrno>
#include <utility>

#include <fmt/core.h>
#include <glog/logging.h>

#include <folly/Portability.h>
#include <folly/io/HugePages.h>
#include <folly/portability/GFlags.h>
#include <folly/portability/SysMman.h>
#include <folly/portability/SysSyscall.h>
#include <folly/portability/Unistd.h>

#ifdef __ANDROID__
#include <dlfcn.h>
#include <sys/ioctl.h>
#endif

static constexpr ssize_t kDefaultMlockChunkSize = !folly::kMscVer
    // Linux implementations of unmap/mlock/munlock take a kernel
    // semaphore and block other threads from doing other memory
    // operations. Split the operations in chunks.
    ? (2 << 20) // 2MiB - match x86 PMD size for THP compatibility.
    // MSVC doesn't have this problem, and calling munmap many times
    // with the same address is a bad idea with the windows implementation.
    : (-1);

FOLLY_GFLAGS_DEFINE_int64(
    mlock_chunk_size,
    kDefaultMlockChunkSize,
    "Maximum bytes to mlock/munlock/munmap at once "
    "(will be rounded up to PAGESIZE). Ignored if negative.");

namespace folly {

namespace {

enum mmap_flags : int {
#ifdef MAP_POPULATE
  populate = MAP_POPULATE,
#else
  populate = 0,
#endif
};

#ifdef __ANDROID__
constexpr unsigned long kAshmemGetSizeIoctl = 0x00007704; // _IO(0x77, 4)

off64_t getAndroidSharedMemorySize(int fd) { __builtin_trap() /* STUB: not implemented */; }
#endif

} // namespace

MemoryMapping::MemoryMapping(MemoryMapping&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

MemoryMapping::MemoryMapping(
    File file, off64_t offset, off64_t length, Options options)
    : file_(std::move(file)), options_(options) { __builtin_trap() /* STUB: not implemented */; }

MemoryMapping::MemoryMapping(
    const char* name, off64_t offset, off64_t length, Options options)
    : MemoryMapping(
          File(name, options.writable ? O_RDWR : O_RDONLY),
          offset,
          length,
          options) { __builtin_trap() /* STUB: not implemented */; }

MemoryMapping::MemoryMapping(
    int fd, off64_t offset, off64_t length, Options options)
    : MemoryMapping(File(fd), offset, length, options) { __builtin_trap() /* STUB: not implemented */; }

MemoryMapping::MemoryMapping(AnonymousType, off64_t length, Options options)
    : options_(options) { __builtin_trap() /* STUB: not implemented */; }

namespace {

void getDeviceOptions(dev_t device, off64_t& pageSize, bool& autoExtend) { __builtin_trap() /* STUB: not implemented */; }

off64_t getFileSize(File const& file, off64_t& pageSize, bool& autoExtend) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

void MemoryMapping::init(off64_t offset, off64_t length) { __builtin_trap() /* STUB: not implemented */; }

namespace {

off64_t memOpChunkSize(off64_t length, off64_t pageSize) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Run @op in chunks over the buffer @mem of @bufSize length.
 *
 * Return:
 * - success: true + amountSucceeded == bufSize (op success on whole buffer)
 * - failure: false + amountSucceeded == nr bytes on which op succeeded.
 */
template <typename Op>
bool memOpInChunks(
    Op op,
    void* mem,
    size_t bufSize,
    off64_t pageSize,
    size_t& amountSucceeded) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

int mlock2wrapper(
    [[maybe_unused]] const void* addr,
    [[maybe_unused]] size_t len,
    MemoryMapping::LockFlags flags) { __builtin_trap() /* STUB: not implemented */; }

bool MemoryMapping::mlock(LockMode mode, LockFlags flags) { __builtin_trap() /* STUB: not implemented */; }

void MemoryMapping::munlock(bool dontneed) { __builtin_trap() /* STUB: not implemented */; }

void MemoryMapping::hintLinearScan() { __builtin_trap() /* STUB: not implemented */; }

MemoryMapping::~MemoryMapping() { __builtin_trap() /* STUB: not implemented */; }

void MemoryMapping::advise(int advice) const { __builtin_trap() /* STUB: not implemented */; }

void MemoryMapping::advise(int advice, size_t offset, size_t length) const { __builtin_trap() /* STUB: not implemented */; }

MemoryMapping& MemoryMapping::operator=(MemoryMapping&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

void MemoryMapping::swap(MemoryMapping& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

void swap(MemoryMapping& a, MemoryMapping& b) noexcept { __builtin_trap() /* STUB: not implemented */; }

void alignedForwardMemcpy(void* dst, const void* src, size_t size) { __builtin_trap() /* STUB: not implemented */; }

void mmapFileCopy(const char* src, const char* dest, mode_t mode) { __builtin_trap() /* STUB: not implemented */; }
} // namespace folly
