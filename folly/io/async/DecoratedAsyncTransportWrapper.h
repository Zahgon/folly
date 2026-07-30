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

#pragma once

#include <folly/io/async/AsyncTransport.h>

namespace folly {

/**
 * Convenience class so that AsyncTransport can be decorated without
 * having to redefine every single method.
 */
template <class T>
class DecoratedAsyncTransportWrapper : public folly::AsyncTransport {
 public:
  explicit DecoratedAsyncTransportWrapper(typename T::UniquePtr transport)
      : transport_(std::move(transport)) { __builtin_trap() /* STUB: not implemented */; }

  const AsyncTransport* getWrappedTransport() const override { __builtin_trap() /* STUB: not implemented */; }

  // folly::AsyncTransport
  ReadCallback* getReadCallback() const override { __builtin_trap() /* STUB: not implemented */; }

  void setReadCB(folly::AsyncTransport::ReadCallback* callback) override { __builtin_trap() /* STUB: not implemented */; }

  void write(
      folly::AsyncTransport::WriteCallback* callback,
      const void* buf,
      size_t bytes,
      folly::WriteFlags flags = folly::WriteFlags::NONE) override { __builtin_trap() /* STUB: not implemented */; }

  void writeChain(
      folly::AsyncTransport::WriteCallback* callback,
      std::unique_ptr<folly::IOBuf>&& buf,
      folly::WriteFlags flags = folly::WriteFlags::NONE) override { __builtin_trap() /* STUB: not implemented */; }

  void writev(
      folly::AsyncTransport::WriteCallback* callback,
      const iovec* vec,
      size_t bytes,
      folly::WriteFlags flags = folly::WriteFlags::NONE) override { __builtin_trap() /* STUB: not implemented */; }

  // folly::AsyncSocketBase
  folly::EventBase* getEventBase() const override { __builtin_trap() /* STUB: not implemented */; }

  // folly::AsyncTransport
  void attachEventBase(folly::EventBase* eventBase) override { __builtin_trap() /* STUB: not implemented */; }

  void close() override { __builtin_trap() /* STUB: not implemented */; }

  void closeNow() override { __builtin_trap() /* STUB: not implemented */; }

  void closeWithReset() override { __builtin_trap() /* STUB: not implemented */; }

  bool connecting() const override { __builtin_trap() /* STUB: not implemented */; }

  void detachEventBase() override { __builtin_trap() /* STUB: not implemented */; }

  bool error() const override { __builtin_trap() /* STUB: not implemented */; }

  size_t getAppBytesReceived() const override { __builtin_trap() /* STUB: not implemented */; }

  size_t getAppBytesWritten() const override { __builtin_trap() /* STUB: not implemented */; }

  void getLocalAddress(folly::SocketAddress* address) const override { __builtin_trap() /* STUB: not implemented */; }

  void getPeerAddress(folly::SocketAddress* address) const override { __builtin_trap() /* STUB: not implemented */; }

  size_t getRawBytesReceived() const override { __builtin_trap() /* STUB: not implemented */; }

  size_t getRawBytesWritten() const override { __builtin_trap() /* STUB: not implemented */; }

  uint32_t getSendTimeout() const override { __builtin_trap() /* STUB: not implemented */; }

  bool good() const override { __builtin_trap() /* STUB: not implemented */; }

  bool isDetachable() const override { __builtin_trap() /* STUB: not implemented */; }

  bool isEorTrackingEnabled() const override { __builtin_trap() /* STUB: not implemented */; }

  bool readable() const override { __builtin_trap() /* STUB: not implemented */; }

  bool writable() const override { __builtin_trap() /* STUB: not implemented */; }

  void setEorTracking(bool track) override { __builtin_trap() /* STUB: not implemented */; }

  void setSendTimeout(uint32_t timeoutInMs) override { __builtin_trap() /* STUB: not implemented */; }

  void shutdownWrite() override { __builtin_trap() /* STUB: not implemented */; }

  void shutdownWriteNow() override { __builtin_trap() /* STUB: not implemented */; }

  std::string getApplicationProtocol() const noexcept override { __builtin_trap() /* STUB: not implemented */; }

  std::string getSecurityProtocol() const override { __builtin_trap() /* STUB: not implemented */; }

  std::unique_ptr<IOBuf> getExportedKeyingMaterial(
      folly::StringPiece label,
      std::unique_ptr<IOBuf> context,
      uint16_t length) const override { __builtin_trap() /* STUB: not implemented */; }

  bool isReplaySafe() const override { __builtin_trap() /* STUB: not implemented */; }

  void setReplaySafetyCallback(
      folly::AsyncTransport::ReplaySafetyCallback* callback) override { __builtin_trap() /* STUB: not implemented */; }

  const AsyncTransportCertificate* getPeerCertificate() const override { __builtin_trap() /* STUB: not implemented */; }

  void dropPeerCertificate() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  const AsyncTransportCertificate* getSelfCertificate() const override { __builtin_trap() /* STUB: not implemented */; }

  void dropSelfCertificate() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  bool setZeroCopy(bool enable) override { __builtin_trap() /* STUB: not implemented */; }

  bool getZeroCopy() const override { __builtin_trap() /* STUB: not implemented */; }

  void setZeroCopyEnableFunc(ZeroCopyEnableFunc func) override { __builtin_trap() /* STUB: not implemented */; }

  void setZeroCopyEnableThreshold(size_t threshold) override { __builtin_trap() /* STUB: not implemented */; }

  AsyncTransport::UniquePtr tryExchangeWrappedTransport(
      AsyncTransport::UniquePtr& transport) override { __builtin_trap() /* STUB: not implemented */; }

  void destroy() override { __builtin_trap() /* STUB: not implemented */; }

 protected:
  ~DecoratedAsyncTransportWrapper() override { __builtin_trap() /* STUB: not implemented */; }

  typename T::UniquePtr transport_;
};

} // namespace folly
