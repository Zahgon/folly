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

#ifndef __STDC_FORMAT_MACROS
#define __STDC_FORMAT_MACROS
#endif

#include <folly/io/async/AsyncServerSocket.h>

#include <sys/types.h>

#include <cerrno>
#include <cstring>

#include <folly/FileUtil.h>
#include <folly/GLog.h>
#include <folly/Portability.h>
#include <folly/SocketAddress.h>
#include <folly/String.h>
#include <folly/detail/SocketFastOpen.h>
#include <folly/io/async/EventBase.h>
#include <folly/io/async/NotificationQueue.h>
#include <folly/portability/Fcntl.h>
#include <folly/portability/Sockets.h>
#include <folly/portability/Unistd.h>

namespace folly {

#ifndef TCP_SAVE_SYN
#define TCP_SAVE_SYN 27
#endif

#ifndef TCP_SAVED_SYN
#define TCP_SAVED_SYN 28
#endif

static constexpr bool msgErrQueueSupported =
#ifdef FOLLY_HAVE_MSG_ERRQUEUE
    true;
#else
    false;
#endif // FOLLY_HAVE_MSG_ERRQUEUE

static constexpr bool kSupportReflectTos = kIsLinuxActual;

AsyncServerSocket::AcceptCallback::~AcceptCallback() = default;

const uint32_t AsyncServerSocket::kDefaultMaxAcceptAtOnce;
const uint32_t AsyncServerSocket::kDefaultCallbackAcceptAtOnce;
const uint32_t AsyncServerSocket::kDefaultMaxMessagesInQueue;

void AsyncServerSocket::RemoteAcceptor::start(
    EventBase* eventBase, uint32_t maxAtOnce) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::RemoteAcceptor::stop(
    EventBase* eventBase, AcceptCallback* callback) { __builtin_trap() /* STUB: not implemented */; }

AtomicNotificationQueueTaskStatus AsyncServerSocket::NewConnMessage::operator()(
    RemoteAcceptor& acceptor) noexcept { __builtin_trap() /* STUB: not implemented */; }

AtomicNotificationQueueTaskStatus AsyncServerSocket::ErrorMessage::operator()(
    RemoteAcceptor& acceptor) noexcept { __builtin_trap() /* STUB: not implemented */; }

/*
 * AsyncServerSocket::BackoffTimeout
 */
class AsyncServerSocket::BackoffTimeout : public AsyncTimeout {
 public:
  // Disallow copy, move, and default constructors.
  BackoffTimeout(BackoffTimeout&&) = delete;
  explicit BackoffTimeout(AsyncServerSocket* socket)
      : AsyncTimeout(socket->getEventBase()), socket_(socket) { __builtin_trap() /* STUB: not implemented */; }

  void timeoutExpired() noexcept override { __builtin_trap() /* STUB: not implemented */; }

 private:
  AsyncServerSocket* socket_;
};

/*
 * AsyncServerSocket methods
 */

AsyncServerSocket::AsyncServerSocket(EventBase* eventBase)
    : eventBase_(eventBase),
      accepting_(false),
      maxAcceptAtOnce_(kDefaultMaxAcceptAtOnce),
      maxNumMsgsInQueue_(kDefaultMaxMessagesInQueue),
      acceptRateAdjustSpeed_(0),
      acceptRate_(1),
      lastAccepTimestamp_(std::chrono::steady_clock::now()),
      numDroppedConnections_(0),
      callbackIndex_(0),
      backoffTimeout_(nullptr),
      callbacks_(),
      napiIdToCallback_(),
      keepAliveEnabled_(true),
      closeOnExec_(true) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::setShutdownSocketSet(
    const std::weak_ptr<ShutdownSocketSet>& wNewSS) { __builtin_trap() /* STUB: not implemented */; }

AsyncServerSocket::~AsyncServerSocket() { __builtin_trap() /* STUB: not implemented */; }

int AsyncServerSocket::stopAccepting(int shutdownFlags) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::destroy() { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::attachEventBase(EventBase* eventBase) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::detachEventBase() { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::useExistingSockets(
    const std::vector<NetworkSocket>& fds) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::useExistingSocket(NetworkSocket fd) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::bindSocket(
    NetworkSocket fd,
    const SocketAddress& address,
    bool isExistingSocket,
    const std::string& ifName) { __builtin_trap() /* STUB: not implemented */; }

bool AsyncServerSocket::setZeroCopy(bool enable) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::bindInternal(
    const SocketAddress& address,
    const std::string& ifName,
    const SocketOptionMap& socketOptions) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::bind(const SocketAddress& address) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::bind(
    const SocketAddress& address, const SocketOptionMap& socketOptions) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::bind(
    const SocketAddress& address, const std::string& ifName) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::bind(
    const SocketAddress& address,
    const std::string& ifName,
    const SocketOptionMap& socketOptions) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::bind(
    const std::vector<IPAddress>& ipAddresses, uint16_t port) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::bind(
    const std::vector<IPAddress>& ipAddresses,
    uint16_t port,
    const SocketOptionMap& socketOptions) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::bind(
    const std::vector<IPAddressIfNamePair>& addresses, uint16_t port) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::bind(
    const std::vector<IPAddressIfNamePair>& addresses,
    uint16_t port,
    const SocketOptionMap& socketOptions) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::bind(uint16_t port) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::bind(
    uint16_t port, const SocketOptionMap& socketOptions) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::setEnableReuseAddr(bool enable) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::setIPFreebind(bool enable) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::listen(int backlog) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::getAddress(SocketAddress* addressReturn) const { __builtin_trap() /* STUB: not implemented */; }

std::vector<SocketAddress> AsyncServerSocket::getAddresses() const { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::addAcceptCallback(
    AcceptCallback* callback, EventBase* eventBase, uint32_t maxAtOnce) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::removeAcceptCallback(
    AcceptCallback* callback, EventBase* eventBase) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::startAccepting() { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::pauseAccepting() { __builtin_trap() /* STUB: not implemented */; }

NetworkSocket AsyncServerSocket::createSocket(
    int family, const SocketOptionMap& socketOptions) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Enable/Disable TOS reflection for the server socket
 * If enabled, the 'accepted' connections will reflect the
 * TOS derived from the client's connect request
 */
void AsyncServerSocket::setTosReflect(bool enable) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::setListenerTos(uint32_t tos) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::setupSocket(
    NetworkSocket fd, int family, const SocketOptionMap& socketOptions) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::handlerReady(
    uint16_t /* events */,
    NetworkSocket fd,
    sa_family_t addressFamily) noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::dispatchSocket(
    NetworkSocket socket, SocketAddress&& address) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::dispatchError(const char* msgstr, int errnoValue) { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::enterBackoff() { __builtin_trap() /* STUB: not implemented */; }

void AsyncServerSocket::backoffTimeoutExpired() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
