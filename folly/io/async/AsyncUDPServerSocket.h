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

#include <folly/Memory.h>
#include <folly/io/IOBufQueue.h>
#include <folly/io/async/AsyncUDPSocket.h>
#include <folly/io/async/EventBase.h>

namespace folly {

/**
 * UDP server socket
 *
 * It wraps a UDP socket waiting for packets and distributes them among
 * a set of event loops in round robin fashion.
 *
 * NOTE: At the moment it is designed to work with single packet protocols
 *       in mind. We distribute incoming packets among all the listeners in
 *       round-robin fashion. So, any protocol that expects to send/recv
 *       more than 1 packet will not work because they will end up with
 *       different event base to process.
 */
class AsyncUDPServerSocket
    : private AsyncUDPSocket::ReadCallback,
      public AsyncSocketBase {
 public:
  class Callback {
   public:
    using OnDataAvailableParams =
        AsyncUDPSocket::ReadCallback::OnDataAvailableParams;
    /**
     * Invoked when we start reading data from socket. It is invoked in
     * each acceptors/listeners event base thread.
     */
    virtual void onListenStarted() noexcept = 0;

    /**
     * Invoked when the server socket is closed. It is invoked in each
     * acceptors/listeners event base thread.
     */
    virtual void onListenStopped() noexcept = 0;

    /**
     * Invoked when the server socket is paused. It is invoked in each
     * acceptors/listeners event base thread.
     */
    virtual void onListenPaused() noexcept { __builtin_trap() /* STUB: not implemented */; }

    /**
     * Invoked when the server socket is resumed. It is invoked in each
     * acceptors/listeners event base thread.
     */
    virtual void onListenResumed() noexcept { __builtin_trap() /* STUB: not implemented */; }

    /**
     * Invoked when the server socket can still read but need to inform the
     * callback object that it should not process read from new client address.
     * It is invoked in each acceptors/listeners event base thread.
     */
    virtual void onAcceptNewPeerPaused() noexcept { __builtin_trap() /* STUB: not implemented */; }

    /**
     * Invoked when need to inform the callback object that it can resume
     * process read from new client address. It is invoked in each
     * acceptors/listeners event base thread.
     */
    virtual void onAcceptNewPeerResumed() noexcept { __builtin_trap() /* STUB: not implemented */; }

    /**
     * Invoked when a new packet is received
     */
    virtual void onDataAvailable(
        std::shared_ptr<AsyncUDPSocket> socket,
        const folly::SocketAddress& addr,
        std::unique_ptr<folly::IOBuf> buf,
        bool truncated,
        OnDataAvailableParams) noexcept = 0;

    virtual ~Callback() = default;
  };

  enum class DispatchMechanism { RoundRobin, ClientAddressHash };

  /**
   * Create a new UDP server socket
   *
   * Note about packet size - We allocate buffer of packetSize_ size to read.
   * If packet are larger than this value, as per UDP protocol, remaining data
   * is dropped and you get `truncated = true` in onDataAvailable callback
   */
  explicit AsyncUDPServerSocket(
      EventBase* evb,
      size_t sz = 1500,
      DispatchMechanism dm = DispatchMechanism::RoundRobin)
      : evb_(evb), packetSize_(sz), dispatchMechanism_(dm), nextListener_(0) { __builtin_trap() /* STUB: not implemented */; }

  ~AsyncUDPServerSocket() override { __builtin_trap() /* STUB: not implemented */; }

  void bind(
      const folly::SocketAddress& addy,
      const SocketOptionMap& options = emptySocketOptionMap,
      const std::string& ifName = "") { __builtin_trap() /* STUB: not implemented */; }

  void setReusePort(bool reusePort) { __builtin_trap() /* STUB: not implemented */; }

  void setReuseAddr(bool reuseAddr) { __builtin_trap() /* STUB: not implemented */; }

  void setRecvTos(bool recvTos) { __builtin_trap() /* STUB: not implemented */; }

  void setTosOrTrafficClass(uint8_t tosOrTclass) { __builtin_trap() /* STUB: not implemented */; }

  folly::SocketAddress address() const { __builtin_trap() /* STUB: not implemented */; }

  void getAddress(SocketAddress* a) const override { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Add a listener to the round robin list
   */
  void addListener(EventBase* evb, Callback* callback) { __builtin_trap() /* STUB: not implemented */; }

  void listen() { __builtin_trap() /* STUB: not implemented */; }

  NetworkSocket getNetworkSocket() const { __builtin_trap() /* STUB: not implemented */; }

  const std::shared_ptr<AsyncUDPSocket>& getSocket() const { __builtin_trap() /* STUB: not implemented */; }

  void close() { __builtin_trap() /* STUB: not implemented */; }

  EventBase* getEventBase() const override { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Indicates if the current socket is accepting.
   */
  bool isAccepting() const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Pauses accepting datagrams on the underlying socket.
   */
  void pauseAccepting() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Inform the callback object that it should not process read from new client
   * address.
   */
  void pauseAcceptingNewPeer() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Starts accepting datagrams once again.
   */
  void resumeAccepting() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Inform the callback object that it can process read from new client address
   * now.
   */
  void resumeAcceptingNewPeer() { __builtin_trap() /* STUB: not implemented */; }

  bool setTimestamping(int val) { __builtin_trap() /* STUB: not implemented */; }

 private:
  // AsyncUDPSocket::ReadCallback
  void getReadBuffer(void** buf, size_t* len) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void onDataAvailable(
      const folly::SocketAddress& clientAddress,
      size_t len,
      bool truncated,
      OnDataAvailableParams params) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void onReadError(const AsyncSocketException& ex) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void onReadClosed() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  EventBase* const evb_;
  const size_t packetSize_;

  std::shared_ptr<AsyncUDPSocket> socket_;

  // List of listener to distribute packets among
  using Listener = std::pair<EventBase*, Callback*>;
  std::vector<Listener> listeners_;

  DispatchMechanism dispatchMechanism_;

  // Next listener to send packet to
  uint32_t nextListener_;

  // Temporary buffer for data
  folly::IOBufQueue buf_;

  bool reusePort_{false};
  bool reuseAddr_{false};
  bool recvTos_{false};
};

} // namespace folly
