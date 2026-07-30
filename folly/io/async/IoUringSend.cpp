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

#include <folly/io/async/IoUringSend.h>

#include <folly/io/async/EventHandler.h>
#include <folly/io/async/IoUringBackend.h>

namespace folly {

#if FOLLY_HAS_LIBURING

class IoUringSendHandle::SendRequest : public IoSqeBase {
 public:
  static void* alloc(size_t iovCount) { __builtin_trap() /* STUB: not implemented */; }

  explicit SendRequest(
      WriteCallbackWithState callback,
      const struct iovec* iov,
      size_t iovCount,
      size_t partialWritten,
      size_t bytesWritten,
      std::unique_ptr<IOBuf> data,
      WriteFlags flags,
      NetworkSocket fd)
      : IoSqeBase(IoSqeBase::Type::Write),
        callbackWithState_(callback),
        releaseCb_(
            callback.getCallback()
                ? callback.getCallback()->getReleaseIOBufCallback()
                : nullptr),
        iovRemaining_(iovCount),
        bytesWritten_(bytesWritten),
        data_(std::move(data)),
        flags_(flags),
        fd_(fd) { __builtin_trap() /* STUB: not implemented */; }

  void destroy() { __builtin_trap() /* STUB: not implemented */; }

  void setHandle(IoUringSendHandle* handle) { __builtin_trap() /* STUB: not implemented */; }
  SendRequest* getNext() { __builtin_trap() /* STUB: not implemented */; }
  void append(SendRequest* request) { __builtin_trap() /* STUB: not implemented */; }
  AsyncWriter::WriteCallback* getCallback() { __builtin_trap() /* STUB: not implemented */; }
  void notifyOnWrite() { __builtin_trap() /* STUB: not implemented */; }
  size_t getTotalBytesWritten() { __builtin_trap() /* STUB: not implemented */; }
  folly::IOBuf* getData() const { __builtin_trap() /* STUB: not implemented */; }
  bool notifPending() const { __builtin_trap() /* STUB: not implemented */; }

  folly::SemiFuture<VecResFlags> detachEventBase() { __builtin_trap() /* STUB: not implemented */; }

  SendRequest* clone(IoUringSendHandle* newHandle) { __builtin_trap() /* STUB: not implemented */; }

  /*
   * IoSqeBase
   */
  void processSubmit(struct io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void callback(const struct io_uring_cqe* cqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void callbackCancelled(const io_uring_cqe* cqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }

 private:
  int flags() { __builtin_trap() /* STUB: not implemented */; }

  void consumeBytes(size_t bytes) { __builtin_trap() /* STUB: not implemented */; }

  WriteCallbackWithState callbackWithState_;
  AsyncWriter::ReleaseIOBufCallback* releaseCb_;
  size_t iovRemaining_;
  size_t bytesWritten_;
  std::unique_ptr<IOBuf> data_;
  WriteFlags flags_;
  NetworkSocket fd_;
  int refs_{1};

  IoUringSendHandle* handle_{nullptr};
  DestructorGuard handleGuard_{nullptr};
  SendRequest* next_{nullptr};
  struct msghdr msg_{};
  folly::Function<void(int, uint32_t)> detachedSignal_;

  struct iovec iov_[];
};

/*
 * IoUringSendHandle
 */

IoUringSendHandle::UniquePtr IoUringSendHandle::create(
    EventBase* evb,
    NetworkSocket fd,
    const folly::SocketAddress& addr,
    IoUringSendCallback* callback) { __builtin_trap() /* STUB: not implemented */; }

IoUringSendHandle::UniquePtr IoUringSendHandle::clone(
    EventBase* evb, IoUringSendHandle::UniquePtr other) { __builtin_trap() /* STUB: not implemented */; }

IoUringSendHandle::IoUringSendHandle(
    EventBase* evb,
    IoUringBackend* backend,
    NetworkSocket fd,
    const folly::SocketAddress& addr,
    IoUringSendCallback* callback)
    : evb_(evb),
      backend_(backend),
      fd_(fd),
      addr_(addr),
      sendCallback_(callback) { __builtin_trap() /* STUB: not implemented */; }

IoUringSendHandle::IoUringSendHandle(
    EventBase* evb, IoUringBackend* backend, IoUringSendHandle::UniquePtr other)
    : evb_(evb),
      backend_(backend),
      fd_(other->fd_),
      addr_(other->addr_),
      sendCallback_(other->sendCallback_) { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::detachEventBase() { __builtin_trap() /* STUB: not implemented */; }

bool IoUringSendHandle::update(uint16_t eventFlags) { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::write(
    WriteCallbackWithState callback,
    const struct iovec* iov,
    size_t iovCount,
    size_t partialWritten,
    size_t bytesWritten,
    std::unique_ptr<IOBuf> data,
    WriteFlags flags) { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::failWrite(const AsyncSocketException& ex) { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::failAllWrites(const AsyncSocketException& ex) { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::trySubmit() { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::onSendStarted() { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::onSendPartial(size_t bytesWritten) { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::onSendComplete(size_t bytesWritten) { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::onSendErr(int err) { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::onReleaseIOBuf(
    std::unique_ptr<IOBuf> data, AsyncWriter::ReleaseIOBufCallback* callback) { __builtin_trap() /* STUB: not implemented */; }

#else

IoUringSendHandle::UniquePtr IoUringSendHandle::create(
    EventBase* /*evb*/,
    NetworkSocket /*fd*/,
    const folly::SocketAddress& /*addr*/,
    IoUringSendCallback* /*callback*/) { __builtin_trap() /* STUB: not implemented */; }

IoUringSendHandle::IoUringSendHandle(
    EventBase* /*evb*/,
    IoUringBackend* /*backend*/,
    NetworkSocket /*fd*/,
    const folly::SocketAddress& /*addr*/,
    IoUringSendCallback* /*callback*/) { __builtin_trap() /* STUB: not implemented */; }

IoUringSendHandle::UniquePtr IoUringSendHandle::clone(
    EventBase* /*evb*/, IoUringSendHandle::UniquePtr /*other*/) { __builtin_trap() /* STUB: not implemented */; }

IoUringSendHandle::IoUringSendHandle(
    EventBase* /*evb*/,
    IoUringBackend* /*backend*/,
    IoUringSendHandle::UniquePtr /*other*/) { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::detachEventBase() { __builtin_trap() /* STUB: not implemented */; }

bool IoUringSendHandle::update(uint16_t /*eventFlags*/) { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::write(
    WriteCallbackWithState /*callback*/,
    const struct iovec* /*iov*/,
    size_t /*iovCount*/,
    size_t /*partialWritten*/,
    size_t /*bytesWritten*/,
    std::unique_ptr<IOBuf> /*data*/,
    WriteFlags /*flags*/) { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::failWrite(const AsyncSocketException& /*ex*/) { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::failAllWrites(const AsyncSocketException& /*ex*/) { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::trySubmit() { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::onSendStarted() { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::onSendPartial(size_t /*bytesWritten*/) { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::onSendComplete(size_t /*bytesWritten*/) { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::onSendErr(int /*err*/) { __builtin_trap() /* STUB: not implemented */; }

void IoUringSendHandle::onReleaseIOBuf(
    std::unique_ptr<IOBuf> /*data*/,
    AsyncWriter::ReleaseIOBufCallback* /*callback*/) { __builtin_trap() /* STUB: not implemented */; }

#endif

} // namespace folly
