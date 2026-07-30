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

#include <folly/FileUtil.h>

#include <cerrno>
#include <string>
#include <system_error>

#include <folly/detail/FileUtilDetail.h>
#include <folly/detail/FileUtilVectorDetail.h>
#include <folly/net/NetOps.h>
#include <folly/portability/Fcntl.h>
#include <folly/portability/Sockets.h>
#include <folly/portability/Stdlib.h>
#include <folly/portability/SysFile.h>
#include <folly/portability/SysStat.h>

namespace folly {
namespace {
iovec getIOVecFor(ByteRange);
} // namespace

using namespace fileutil_detail;

int openNoInt(const char* name, int flags, mode_t mode) { __builtin_trap() /* STUB: not implemented */; }

static int filterCloseReturn(int r) { __builtin_trap() /* STUB: not implemented */; }

int closeNoInt(int fd) { __builtin_trap() /* STUB: not implemented */; }

int closeNoInt(NetworkSocket fd) { __builtin_trap() /* STUB: not implemented */; }

int fsyncNoInt(int fd) { __builtin_trap() /* STUB: not implemented */; }

int dupNoInt(int fd) { __builtin_trap() /* STUB: not implemented */; }

int dup2NoInt(int oldFd, int newFd) { __builtin_trap() /* STUB: not implemented */; }

int fdatasyncNoInt(int fd) { __builtin_trap() /* STUB: not implemented */; }

int ftruncateNoInt(int fd, off_t len) { __builtin_trap() /* STUB: not implemented */; }

int truncateNoInt(const char* path, off_t len) { __builtin_trap() /* STUB: not implemented */; }

int flockNoInt(int fd, int operation) { __builtin_trap() /* STUB: not implemented */; }

int shutdownNoInt(NetworkSocket fd, int how) { __builtin_trap() /* STUB: not implemented */; }

ssize_t readNoInt(int fd, void* buf, size_t count) { __builtin_trap() /* STUB: not implemented */; }

ssize_t preadNoInt(int fd, void* buf, size_t count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

ssize_t readvNoInt(int fd, const iovec* iov, int count) { __builtin_trap() /* STUB: not implemented */; }

ssize_t preadvNoInt(int fd, const iovec* iov, int count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

ssize_t writeNoInt(int fd, const void* buf, size_t count) { __builtin_trap() /* STUB: not implemented */; }

ssize_t pwriteNoInt(int fd, const void* buf, size_t count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

ssize_t writevNoInt(int fd, const iovec* iov, int count) { __builtin_trap() /* STUB: not implemented */; }

ssize_t pwritevNoInt(int fd, const iovec* iov, int count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

ssize_t readFull(int fd, void* buf, size_t count) { __builtin_trap() /* STUB: not implemented */; }

ssize_t preadFull(int fd, void* buf, size_t count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

ssize_t writeFull(int fd, const void* buf, size_t count) { __builtin_trap() /* STUB: not implemented */; }

ssize_t pwriteFull(int fd, const void* buf, size_t count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

#ifndef _WIN32
ssize_t readvFull(int fd, iovec* iov, int count) { __builtin_trap() /* STUB: not implemented */; }

ssize_t preadvFull(int fd, iovec* iov, int count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

ssize_t writevFull(int fd, iovec* iov, int count) { __builtin_trap() /* STUB: not implemented */; }

ssize_t pwritevFull(int fd, iovec* iov, int count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }
#else // _WIN32

// On Windows, the *vFull() functions wrap the simple read/pread/write/pwrite
// functions.  While folly/portability/SysUio.cpp does define readv() and
// writev() implementations for Windows, these attempt to lock the file to
// provide atomicity.  The *vFull() functions do not provide any atomicity
// guarantees, so we can avoid the locking logic.

ssize_t readvFull(int fd, iovec* iov, int count) { __builtin_trap() /* STUB: not implemented */; }

ssize_t preadvFull(int fd, iovec* iov, int count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

ssize_t writevFull(int fd, iovec* iov, int count) { __builtin_trap() /* STUB: not implemented */; }

ssize_t pwritevFull(int fd, iovec* iov, int count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }
#endif // _WIN32

WriteFileAtomicOptions& WriteFileAtomicOptions::setPermissions(
    mode_t _permissions) { __builtin_trap() /* STUB: not implemented */; }

WriteFileAtomicOptions& WriteFileAtomicOptions::setSyncType(
    SyncType _syncType) { __builtin_trap() /* STUB: not implemented */; }

WriteFileAtomicOptions& WriteFileAtomicOptions::setTemporaryDirectory(
    std::string _temporaryDirectory) { __builtin_trap() /* STUB: not implemented */; }

namespace {
void throwIfWriteFileAtomicFailed(
    StringPiece function, StringPiece filename, std::int64_t rc) { __builtin_trap() /* STUB: not implemented */; }

// We write the data to a temporary file name first, then atomically rename
// it into place.
//
// If SyncType::WITH_SYNC is used, this ensures that the file contents will
// always be valid, even if we crash or are killed partway through writing out
// data.
int writeFileAtomicNoThrowImpl(
    StringPiece filename,
    iovec* iov,
    int count,
    const WriteFileAtomicOptions& options) { __builtin_trap() /* STUB: not implemented */; }
} // namespace

int writeFileAtomicNoThrow(
    StringPiece filename,
    iovec* iov,
    int count,
    mode_t permissions,
    SyncType syncType) { __builtin_trap() /* STUB: not implemented */; }

int writeFileAtomicNoThrow(
    StringPiece filename,
    StringPiece data,
    const WriteFileAtomicOptions& options) { __builtin_trap() /* STUB: not implemented */; }

void writeFileAtomic(
    StringPiece filename,
    iovec* iov,
    int count,
    mode_t permissions,
    SyncType syncType) { __builtin_trap() /* STUB: not implemented */; }

void writeFileAtomic(
    StringPiece filename,
    ByteRange data,
    mode_t permissions,
    SyncType syncType) { __builtin_trap() /* STUB: not implemented */; }

void writeFileAtomic(
    StringPiece filename,
    StringPiece data,
    mode_t permissions,
    SyncType syncType) { __builtin_trap() /* STUB: not implemented */; }

void writeFileAtomic(
    StringPiece filename,
    StringPiece data,
    const WriteFileAtomicOptions& options) { __builtin_trap() /* STUB: not implemented */; }

namespace {
iovec getIOVecFor(ByteRange byteRange) { __builtin_trap() /* STUB: not implemented */; }
} // namespace
} // namespace folly
