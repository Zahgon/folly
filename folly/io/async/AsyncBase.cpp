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

#include <folly/io/async/AsyncBase.h>

#include <cerrno>
#include <ostream>
#include <stdexcept>
#include <string>

#include <glog/logging.h>

#include <folly/Exception.h>
#include <folly/Format.h>
#include <folly/portability/Filesystem.h>
#include <folly/portability/Unistd.h>

namespace folly {

AsyncBaseOp::AsyncBaseOp(NotificationCallback cb)
    : cb_(std::move(cb)), state_(State::UNINITIALIZED), result_(-EINVAL) { __builtin_trap() /* STUB: not implemented */; }

void AsyncBaseOp::reset(NotificationCallback cb) { __builtin_trap() /* STUB: not implemented */; }

AsyncBaseOp::~AsyncBaseOp() { __builtin_trap() /* STUB: not implemented */; }

void AsyncBaseOp::start() { __builtin_trap() /* STUB: not implemented */; }

void AsyncBaseOp::unstart() { __builtin_trap() /* STUB: not implemented */; }

void AsyncBaseOp::complete(ssize_t result) { __builtin_trap() /* STUB: not implemented */; }

void AsyncBaseOp::cancel() { __builtin_trap() /* STUB: not implemented */; }

ssize_t AsyncBaseOp::result() const { __builtin_trap() /* STUB: not implemented */; }

void AsyncBaseOp::init() { __builtin_trap() /* STUB: not implemented */; }

std::string AsyncBaseOp::fd2name(int fd) { __builtin_trap() /* STUB: not implemented */; }

AsyncBase::AsyncBase(size_t capacity, PollMode pollMode)
    : capacity_(capacity), pollMode_(pollMode) { __builtin_trap() /* STUB: not implemented */; }

AsyncBase::~AsyncBase() { __builtin_trap() /* STUB: not implemented */; }

void AsyncBase::decrementPending(size_t n) { __builtin_trap() /* STUB: not implemented */; }

void AsyncBase::submit(Op* op) { __builtin_trap() /* STUB: not implemented */; }

int AsyncBase::submit(Range<Op**> ops) { __builtin_trap() /* STUB: not implemented */; }

Range<AsyncBase::Op**> AsyncBase::wait(size_t minRequests) { __builtin_trap() /* STUB: not implemented */; }

Range<AsyncBase::Op**> AsyncBase::cancel() { __builtin_trap() /* STUB: not implemented */; }

Range<AsyncBase::Op**> AsyncBase::pollCompleted() { __builtin_trap() /* STUB: not implemented */; }

AsyncBaseQueue::AsyncBaseQueue(AsyncBase* asyncBase) : asyncBase_(asyncBase) { __builtin_trap() /* STUB: not implemented */; }

AsyncBaseQueue::~AsyncBaseQueue() { __builtin_trap() /* STUB: not implemented */; }

void AsyncBaseQueue::submit(AsyncBaseOp* op) { __builtin_trap() /* STUB: not implemented */; }

void AsyncBaseQueue::submit(OpFactory op) { __builtin_trap() /* STUB: not implemented */; }

void AsyncBaseQueue::onCompleted(AsyncBaseOp* /* op */) { __builtin_trap() /* STUB: not implemented */; }

void AsyncBaseQueue::maybeDequeue() { __builtin_trap() /* STUB: not implemented */; }

// debugging helpers:

namespace {

#define X(c) \
  case c:    \
    return #c

const char* asyncIoOpStateToString(AsyncBaseOp::State state) { __builtin_trap() /* STUB: not implemented */; }
#undef X
} // namespace

std::ostream& operator<<(std::ostream& os, const AsyncBaseOp& op) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, AsyncBaseOp::State state) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
