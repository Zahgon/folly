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

#include <functional>

#include <folly/Range.h>
#include <folly/SocketAddress.h>
#include <folly/coro/Task.h>
#include <folly/io/IOBufQueue.h>
#include <folly/io/async/AsyncSocket.h>
#include <folly/io/async/AsyncSocketException.h>
#include <folly/io/coro/TransportCallbackBase.h>

#if FOLLY_HAS_COROUTINES

namespace folly {
namespace coro {

//
// Handle connect for AsyncSocketTransport
//

class ConnectCallback
    : public TransportCallbackBase,
      public folly::AsyncSocketTransport::ConnectCallback {
 public:
  explicit ConnectCallback(folly::AsyncSocketTransport& socket)
      : TransportCallbackBase(socket), socket_(socket) { __builtin_trap() /* STUB: not implemented */; }

 private:
  void cancel() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void connectSuccess() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void connectErr(const folly::AsyncSocketException& ex) noexcept override { __builtin_trap() /* STUB: not implemented */; }
  folly::AsyncSocketTransport& socket_;
};

//
// Handle data read for AsyncTransport
//

class ReadCallback
    : public TransportCallbackBase,
      public folly::AsyncTransport::ReadCallback,
      public folly::HHWheelTimer::Callback {
 public:
  // we need to pass the socket into ReadCallback so we can clear the callback
  // pointer in the socket, thus preventing multiple callbacks from happening
  // in one run of event loop. This may happen, for example, when one fiber
  // writes and immediately closes the socket - this would cause the async
  // socket to call readDataAvailable and readEOF in sequence, causing the
  // promise to be fulfilled twice (oops!)
  ReadCallback(
      folly::HHWheelTimer& timer,
      folly::AsyncTransport& transport,
      folly::MutableByteRange buf,
      std::chrono::milliseconds timeout)
      : TransportCallbackBase(transport), buf_{buf}, timeout_(timeout) { __builtin_trap() /* STUB: not implemented */; }

  ReadCallback(
      folly::HHWheelTimer& timer,
      folly::AsyncTransport& transport,
      folly::IOBufQueue* readBuf,
      size_t minReadSize,
      size_t newAllocationSize,
      std::chrono::milliseconds timeout)
      : TransportCallbackBase(transport),
        readBuf_(readBuf),
        minReadSize_(minReadSize),
        newAllocationSize_(newAllocationSize),
        timeout_(timeout) { __builtin_trap() /* STUB: not implemented */; }

  void scheduleTimeout(folly::HHWheelTimer& timer) { __builtin_trap() /* STUB: not implemented */; }

  // how much was read during operation
  size_t length{0};
  bool eof{false};

 private:
  // the read buffer we store to hand off to callback - obtained from user
  folly::MutableByteRange buf_;
  folly::IOBufQueue* readBuf_{nullptr};
  size_t minReadSize_{0};
  size_t newAllocationSize_{0};
  // initial timeout configured on ReadCallback
  std::chrono::milliseconds timeout_;

  void cancel() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  //
  // ReadCallback methods
  //
  bool isBufferMovable() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void readBufferAvailable(
      std::unique_ptr<folly::IOBuf> readBuf) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  // this is called right before readDataAvailable(), always
  // in the same sequence
  void getReadBuffer(void** buf, size_t* len) override { __builtin_trap() /* STUB: not implemented */; }

  // once we get actual data, uninstall callback and clear timeout
  void readDataAvailable(size_t len) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void readEOF() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void readErr(const folly::AsyncSocketException& ex) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  //
  // AsyncTimeout method
  //

  void timeoutExpired() noexcept override { __builtin_trap() /* STUB: not implemented */; }
};

//
// Handle data write for AsyncTransport
//

class WriteCallback
    : public TransportCallbackBase,
      public folly::AsyncTransport::WriteCallback {
 public:
  explicit WriteCallback(folly::AsyncTransport& transport)
      : TransportCallbackBase(transport) { __builtin_trap() /* STUB: not implemented */; }
  ~WriteCallback() override = default;

  size_t bytesWritten{0};
  std::optional<folly::AsyncSocketException> error;

 private:
  void cancel() noexcept override { __builtin_trap() /* STUB: not implemented */; }
  //
  // Methods of WriteCallback
  //

  void writeSuccess() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void writeErr(
      size_t bytes, const folly::AsyncSocketException& ex) noexcept override { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace coro
} // namespace folly

#endif // FOLLY_HAS_COROUTINES
