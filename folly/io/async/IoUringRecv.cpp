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

#include <folly/io/async/IoUringRecv.h>

#include <folly/io/async/AsyncSocketException.h>
#include <folly/io/async/EventBase.h>
#include <folly/io/async/EventHandler.h>
#include <folly/io/async/IoUringBackend.h>

namespace folly {

#if FOLLY_HAS_LIBURING

namespace {
/*
 * DetachedReadCallback
 */

class DetachedReadCallback : public IoUringRecvCallback {
 public:
  void recvSuccess(std::unique_ptr<IOBuf> data) override { __builtin_trap() /* STUB: not implemented */; }

  void recvEOF() noexcept override { __builtin_trap() /* STUB: not implemented */; }
  void recvErr(
      int /*err*/,
      std::unique_ptr<const AsyncSocketException> /*exception*/) noexcept
      override { __builtin_trap() /* STUB: not implemented */; }

  void done() { __builtin_trap() /* STUB: not implemented */; }

  Promise<std::unique_ptr<IOBuf>> promise;

 private:
  std::unique_ptr<IOBuf> data_;
};
} // namespace

/*
 * RecvRequest
 */

class IoUringRecvHandle::RecvRequest
    : public IoSqeBase,
      public DelayedDestruction {
 public:
  using UniquePtr = std::unique_ptr<RecvRequest, Destructor>;

  explicit RecvRequest(
      IoUringBackend* backend,
      NetworkSocket fd,
      const SocketAddress& addr,
      IoUringRecvHandle* handle)
      : IoSqeBase(IoSqeBase::Type::Read),
        fd_(fd),
        handle_(handle),
        handleGuard_(handle) { __builtin_trap() /* STUB: not implemented */; }

  void setRecvLen(size_t len) { __builtin_trap() /* STUB: not implemented */; }

  void prepRecvNormal(struct io_uring_sqe* sqe) { __builtin_trap() /* STUB: not implemented */; }

  void prepRecvFallback(struct io_uring_sqe* sqe) { __builtin_trap() /* STUB: not implemented */; }

  /*
   * IoSqeBase
   */
  void processSubmit(struct io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void callback(const struct io_uring_cqe* cqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void callbackCancelled(const io_uring_cqe* cqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }

 private:
  std::unique_ptr<IOBuf> getData(const struct io_uring_cqe* cqe) { __builtin_trap() /* STUB: not implemented */; }

  bool isEOF(const struct io_uring_cqe* cqe) { __builtin_trap() /* STUB: not implemented */; }

  NetworkSocket fd_;
  IoUringRecvHandle* handle_;
  DestructorGuard handleGuard_;
  bool useBundles_{false};

  IoUringProvidedBufferRing* bufferRing_{nullptr};
  IoUringZeroCopyBufferPool* bufferPool_{nullptr};
  size_t recvLen_{0};
  std::unique_ptr<IOBuf> fallbackBuffer_;
};

/*
 * IoUringRecvHandle
 */

IoUringRecvHandle::UniquePtr IoUringRecvHandle::create(
    EventBase* evb,
    NetworkSocket fd,
    const SocketAddress& addr,
    IoUringRecvCallback* callback) { __builtin_trap() /* STUB: not implemented */; }

IoUringRecvHandle::UniquePtr IoUringRecvHandle::clone(
    EventBase* evb,
    NetworkSocket fd,
    const SocketAddress& addr,
    IoUringRecvCallback* callback,
    UniquePtr other) { __builtin_trap() /* STUB: not implemented */; }

IoUringRecvHandle::IoUringRecvHandle(
    IoUringBackend* backend,
    NetworkSocket fd,
    const SocketAddress& addr,
    IoUringRecvCallback* callback)
    : backend_(backend),
      recvCallback_(callback),
      request_(
          RecvRequest::UniquePtr(new RecvRequest(backend, fd, addr, this))) { __builtin_trap() /* STUB: not implemented */; }

IoUringRecvHandle::IoUringRecvHandle(
    EventBase* evb,
    IoUringBackend* backend,
    NetworkSocket fd,
    const SocketAddress& addr,
    IoUringRecvCallback* callback,
    UniquePtr other)
    : backend_(backend),
      recvCallback_(callback),
      request_(
          RecvRequest::UniquePtr(new RecvRequest(backend, fd, addr, this))),
      queuedReceivedData_(std::move(other->queuedReceivedData_)) { __builtin_trap() /* STUB: not implemented */; }

bool IoUringRecvHandle::update(uint16_t eventFlags) { __builtin_trap() /* STUB: not implemented */; }

void IoUringRecvHandle::submit(size_t maxSize) { __builtin_trap() /* STUB: not implemented */; }

bool IoUringRecvHandle::hasQueuedData() { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> IoUringRecvHandle::getQueuedData() { __builtin_trap() /* STUB: not implemented */; }

void IoUringRecvHandle::detachEventBase() { __builtin_trap() /* STUB: not implemented */; }

void IoUringRecvHandle::cancel() { __builtin_trap() /* STUB: not implemented */; }

void IoUringRecvHandle::setPendingRead(EventBase* evb, PendingRead&& prevRead) { __builtin_trap() /* STUB: not implemented */; }

void IoUringRecvHandle::processPendingRead() { __builtin_trap() /* STUB: not implemented */; }

void IoUringRecvHandle::onRecvComplete(std::unique_ptr<IOBuf> data) { __builtin_trap() /* STUB: not implemented */; }

void IoUringRecvHandle::onEnobufs() { __builtin_trap() /* STUB: not implemented */; }

void IoUringRecvHandle::onRecvEOF() { __builtin_trap() /* STUB: not implemented */; }

void IoUringRecvHandle::onRecvErr(int err) { __builtin_trap() /* STUB: not implemented */; }

#else

class IoUringRecvHandle::RecvRequest : public DelayedDestruction {};

IoUringRecvHandle::UniquePtr IoUringRecvHandle::create(
    EventBase* /*evb*/,
    NetworkSocket /*fd*/,
    const SocketAddress& /*addr*/,
    IoUringRecvCallback* /*callback*/) { __builtin_trap() /* STUB: not implemented */; }

IoUringRecvHandle::UniquePtr IoUringRecvHandle::clone(
    EventBase* /*evb*/,
    NetworkSocket /*fd*/,
    const SocketAddress& /*addr*/,
    IoUringRecvCallback* /*callback*/,
    IoUringRecvHandle::UniquePtr /*old*/) { __builtin_trap() /* STUB: not implemented */; }

IoUringRecvHandle::IoUringRecvHandle(
    IoUringBackend* /*backend*/,
    NetworkSocket /*fd*/,
    const SocketAddress& /*addr*/,
    IoUringRecvCallback* /*callback*/) { __builtin_trap() /* STUB: not implemented */; }

IoUringRecvHandle::IoUringRecvHandle(
    EventBase* /*evb*/,
    IoUringBackend* /*backend*/,
    NetworkSocket /*fd*/,
    const SocketAddress& /*addr*/,
    IoUringRecvCallback* /*callback*/,
    UniquePtr /*other*/) { __builtin_trap() /* STUB: not implemented */; }

bool IoUringRecvHandle::update(uint16_t /*eventFlags*/) { __builtin_trap() /* STUB: not implemented */; }

void IoUringRecvHandle::submit(size_t /*maxSize*/) { __builtin_trap() /* STUB: not implemented */; }

bool IoUringRecvHandle::hasQueuedData() { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> IoUringRecvHandle::getQueuedData() { __builtin_trap() /* STUB: not implemented */; }

void IoUringRecvHandle::detachEventBase() { __builtin_trap() /* STUB: not implemented */; }

void IoUringRecvHandle::cancel() { __builtin_trap() /* STUB: not implemented */; }

void IoUringRecvHandle::setPendingRead(
    EventBase* /*evb*/, PendingRead&& /*future*/) { __builtin_trap() /* STUB: not implemented */; }

void IoUringRecvHandle::processPendingRead() { __builtin_trap() /* STUB: not implemented */; }

void IoUringRecvHandle::onRecvComplete(std::unique_ptr<IOBuf> /*data*/) { __builtin_trap() /* STUB: not implemented */; }

void IoUringRecvHandle::onEnobufs() { __builtin_trap() /* STUB: not implemented */; }

void IoUringRecvHandle::onRecvEOF() { __builtin_trap() /* STUB: not implemented */; }

void IoUringRecvHandle::onRecvErr(int /*err*/) { __builtin_trap() /* STUB: not implemented */; }

#endif

} // namespace folly
