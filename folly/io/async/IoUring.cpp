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

#include <folly/io/async/IoUring.h>

#include <cerrno>
#include <ostream>
#include <string>

#include <fmt/ostream.h>
#include <glog/logging.h>

#include <folly/Exception.h>
#include <folly/String.h>
#include <folly/portability/Unistd.h>

#if FOLLY_HAS_LIBURING

// helpers
namespace {
// http://graphics.stanford.edu/~seander/bithacks.html#RoundUpPowerOf2
uint32_t roundUpToNextPowerOfTwo(uint32_t num) { __builtin_trap() /* STUB: not implemented */; }

#define X(c) \
  case c:    \
    return #c

const char* ioUringOpToString(unsigned char op) { __builtin_trap() /* STUB: not implemented */; }

#undef X

void toStream(std::ostream& os, const struct io_uring_sqe& sqe) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

namespace folly {

IoUringOp::IoUringOp(NotificationCallback cb, Options options)
    : AsyncBaseOp(std::move(cb)), options_(options) { __builtin_trap() /* STUB: not implemented */; }

void IoUringOp::reset(NotificationCallback cb) { __builtin_trap() /* STUB: not implemented */; }

IoUringOp::~IoUringOp() { __builtin_trap() /* STUB: not implemented */; }

void IoUringOp::pread(int fd, void* buf, size_t size, off_t start) { __builtin_trap() /* STUB: not implemented */; }

void IoUringOp::preadv(int fd, const iovec* iov, int iovcnt, off_t start) { __builtin_trap() /* STUB: not implemented */; }

void IoUringOp::pread(
    int fd, void* buf, size_t size, off_t start, int buf_index) { __builtin_trap() /* STUB: not implemented */; }

void IoUringOp::pwrite(int fd, const void* buf, size_t size, off_t start) { __builtin_trap() /* STUB: not implemented */; }

void IoUringOp::pwritev(int fd, const iovec* iov, int iovcnt, off_t start) { __builtin_trap() /* STUB: not implemented */; }

void IoUringOp::pwrite(
    int fd, const void* buf, size_t size, off_t start, int buf_index) { __builtin_trap() /* STUB: not implemented */; }

void IoUringOp::toStream(std::ostream& os) const { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const IoUringOp& op) { __builtin_trap() /* STUB: not implemented */; }

IoUring::IoUring(
    size_t capacity,
    PollMode pollMode,
    size_t maxSubmit,
    IoUringOp::Options options)
    : AsyncBase(capacity, pollMode),
      maxSubmit_((maxSubmit <= capacity) ? maxSubmit : capacity),
      options_(options) { __builtin_trap() /* STUB: not implemented */; }

IoUring::~IoUring() { __builtin_trap() /* STUB: not implemented */; }

bool IoUring::isAvailable() { __builtin_trap() /* STUB: not implemented */; }

int IoUring::register_buffers(
    const struct iovec* iovecs, unsigned int nr_iovecs) { __builtin_trap() /* STUB: not implemented */; }

int IoUring::unregister_buffers() { __builtin_trap() /* STUB: not implemented */; }

void IoUring::initializeContext() { __builtin_trap() /* STUB: not implemented */; }

int IoUring::drainPollFd() { __builtin_trap() /* STUB: not implemented */; }

int IoUring::submitOne(AsyncBase::Op* op) { __builtin_trap() /* STUB: not implemented */; }

int IoUring::submitRange(Range<AsyncBase::Op**> ops) { __builtin_trap() /* STUB: not implemented */; }

Range<AsyncBase::Op**> IoUring::doWait(
    WaitType type,
    size_t minRequests,
    size_t maxRequests,
    std::vector<AsyncBase::Op*>& result) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly

#endif
