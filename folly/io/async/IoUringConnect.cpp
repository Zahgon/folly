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

#include <folly/io/async/IoUringConnect.h>

#include <folly/io/async/EventBase.h>
#include <folly/io/async/IoUringBackend.h>

namespace folly {

#if FOLLY_HAS_LIBURING

IoUringConnectHandle::UniquePtr IoUringConnectHandle::create(
    EventBase* evb,
    NetworkSocket fd,
    IoUringConnectCallback* callback,
    std::chrono::milliseconds timeout) { __builtin_trap() /* STUB: not implemented */; }

IoUringConnectHandle::IoUringConnectHandle(
    NotPubliclyConstructible,
    EventBase* evb,
    IoUringBackend* backend,
    NetworkSocket fd,
    IoUringConnectCallback* callback)
    : IoSqeBase(IoSqeBase::Type::Connect),
      AsyncTimeout(evb),
      backend_(backend),
      fd_(fd),
      callback_(callback) { __builtin_trap() /* STUB: not implemented */; }

void IoUringConnectHandle::processSubmit(struct io_uring_sqe* sqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringConnectHandle::callback(
    const struct io_uring_cqe* /*cqe*/) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringConnectHandle::callbackCancelled(const io_uring_cqe*) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringConnectHandle::timeoutExpired() noexcept { __builtin_trap() /* STUB: not implemented */; }

bool IoUringConnectHandle::cancel() { __builtin_trap() /* STUB: not implemented */; }

#else

IoUringConnectHandle::UniquePtr IoUringConnectHandle::create(
    EventBase* /*evb*/,
    NetworkSocket /*fd*/,
    IoUringConnectCallback* /*callback*/,
    std::chrono::milliseconds /*timeout*/) { __builtin_trap() /* STUB: not implemented */; }

IoUringConnectHandle::IoUringConnectHandle(
    NotPubliclyConstructible,
    EventBase* evb,
    IoUringBackend* /*backend*/,
    NetworkSocket /*fd*/,
    IoUringConnectCallback* /*callback*/)
    : IoSqeBase(IoSqeBase::Type::Connect),
      AsyncTimeout(evb),
      backend_(nullptr),
      fd_(),
      callback_(nullptr) { __builtin_trap() /* STUB: not implemented */; }

void IoUringConnectHandle::processSubmit(
    struct io_uring_sqe* /*sqe*/) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringConnectHandle::callback(
    const struct io_uring_cqe* /*cqe*/) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringConnectHandle::callbackCancelled(const io_uring_cqe*) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringConnectHandle::timeoutExpired() noexcept { __builtin_trap() /* STUB: not implemented */; }

bool IoUringConnectHandle::cancel() { __builtin_trap() /* STUB: not implemented */; }

#endif

} // namespace folly
