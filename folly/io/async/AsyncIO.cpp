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

#include <folly/io/async/AsyncIO.h>

#include <cerrno>
#include <ostream>
#include <stdexcept>
#include <string>

#include <boost/intrusive/parent_from_member.hpp>
#include <fmt/ostream.h>
#include <glog/logging.h>

#include <folly/Exception.h>
#include <folly/Likely.h>
#include <folly/String.h>
#include <folly/portability/Unistd.h>
#include <folly/small_vector.h>

#if __has_include(<sys/eventfd.h>)
#include <sys/eventfd.h>
#endif

#if __has_include(<libaio.h>)

// debugging helpers
namespace {
#define X(c) \
  case c:    \
    return #c

const char* iocbCmdToString(short int cmd_short) { __builtin_trap() /* STUB: not implemented */; }

#undef X

void toStream(std::ostream& os, const iocb& cb) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

namespace folly {

AsyncIOOp::AsyncIOOp(NotificationCallback cb) : AsyncBaseOp(std::move(cb)) { __builtin_trap() /* STUB: not implemented */; }

void AsyncIOOp::reset(NotificationCallback cb) { __builtin_trap() /* STUB: not implemented */; }

AsyncIOOp::~AsyncIOOp() = default;

void AsyncIOOp::pread(int fd, void* buf, size_t size, off_t start) { __builtin_trap() /* STUB: not implemented */; }

void AsyncIOOp::preadv(int fd, const iovec* iov, int iovcnt, off_t start) { __builtin_trap() /* STUB: not implemented */; }

void AsyncIOOp::pwrite(int fd, const void* buf, size_t size, off_t start) { __builtin_trap() /* STUB: not implemented */; }

void AsyncIOOp::pwritev(int fd, const iovec* iov, int iovcnt, off_t start) { __builtin_trap() /* STUB: not implemented */; }

void AsyncIOOp::toStream(std::ostream& os) const { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const AsyncIOOp& op) { __builtin_trap() /* STUB: not implemented */; }

AsyncIO::AsyncIO(size_t capacity, PollMode pollMode)
    : AsyncBase(capacity, pollMode) { __builtin_trap() /* STUB: not implemented */; }

AsyncIO::~AsyncIO() { __builtin_trap() /* STUB: not implemented */; }

void AsyncIO::initializeContext() { __builtin_trap() /* STUB: not implemented */; }

int AsyncIO::drainPollFd() { __builtin_trap() /* STUB: not implemented */; }

int AsyncIO::submitOne(AsyncBase::Op* op) { __builtin_trap() /* STUB: not implemented */; }

int AsyncIO::submitRange(Range<AsyncBase::Op**> ops) { __builtin_trap() /* STUB: not implemented */; }

Range<AsyncBase::Op**> AsyncIO::doWait(
    WaitType type,
    size_t minRequests,
    size_t maxRequests,
    std::vector<AsyncBase::Op*>& result) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly

#endif
