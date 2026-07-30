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

#include <folly/Conv.h>
#include <folly/detail/SocketFastOpen.h>
#include <folly/io/Cursor.h>
#include <folly/io/async/AsyncIoUringSocket.h>
#include <folly/io/async/AsyncSocket.h>
#include <folly/io/async/IoUringEventBaseLocal.h>
#include <folly/io/async/IoUringProvidedBufferRing.h>
#include <folly/memory/Malloc.h>
#include <folly/portability/SysUio.h>

#if FOLLY_HAS_LIBURING

namespace fsp = folly::portability::sockets;

namespace folly {

namespace {
enum ShutdownFlags {
  ShutFlags_WritePending = 1,
  ShutFlags_Write = 2,
  ShutFlags_Read = 4,
};

AsyncSocket* getAsyncSocket(AsyncTransport::UniquePtr const& o) { __builtin_trap() /* STUB: not implemented */; }

int ensureSocketReturnCode(int x, char const* message) { __builtin_trap() /* STUB: not implemented */; }

NetworkSocket makeConnectSocket(SocketAddress const& peerAddress) { __builtin_trap() /* STUB: not implemented */; }

IoUringBackend* getBackendFromEventBase(EventBase* evb) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

AsyncIoUringSocket::AsyncIoUringSocket(
    folly::AsyncSocket* other, Options&& options)
    : AsyncIoUringSocket(other->getEventBase(), std::move(options)) { __builtin_trap() /* STUB: not implemented */; }

AsyncIoUringSocket::AsyncIoUringSocket(
    AsyncTransport::UniquePtr other, Options&& options)
    : AsyncIoUringSocket(getAsyncSocket(other), std::move(options)) { __builtin_trap() /* STUB: not implemented */; }

AsyncIoUringSocket::AsyncIoUringSocket(EventBase* evb, Options&& options)
    : evb_(evb), options_(std::move(options)) { __builtin_trap() /* STUB: not implemented */; }

AsyncIoUringSocket::AsyncIoUringSocket(
    EventBase* evb, NetworkSocket ns, Options&& options)
    : AsyncIoUringSocket(evb, std::move(options)) { __builtin_trap() /* STUB: not implemented */; }

std::string AsyncIoUringSocket::toString(AsyncIoUringSocket::State s) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf>
AsyncIoUringSocket::Options::defaultAllocateNoBufferPoolBuffer() { __builtin_trap() /* STUB: not implemented */; }

AsyncIoUringSocket::ReadSqe::ReadSqe(AsyncIoUringSocket* parent)
    : IoSqeBase(IoSqeBase::Type::Read), parent_(parent) { __builtin_trap() /* STUB: not implemented */; }

AsyncIoUringSocket::~AsyncIoUringSocket() { __builtin_trap() /* STUB: not implemented */; }

bool AsyncIoUringSocket::supports(EventBase* eb) { __builtin_trap() /* STUB: not implemented */; }

bool AsyncIoUringSocket::supportsZcRx(EventBase* eb) { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::connect(
    AsyncSocket::ConnectCallback* callback,
    const folly::SocketAddress& address,
    std::chrono::milliseconds timeout,
    SocketOptionMap const& options,
    const BindOptions& bindOptions,
    const std::string& ifName) noexcept {
  VLOG(4) << "AsyncIoUringSocket::connect() this=" << this << " to=" << address
          << " fastopen=" << enableTFO_;
  evb_->dcheckIsInEventBaseThread();
  DestructorGuard dg(this);
  connectTimeout_ = timeout;
  connectEndTime_ = connectStartTime_ = std::chrono::steady_clock::now();
  if (!connectSqe_) {
    connectSqe_ = std::make_unique<ConnectSqe>(this);
  }
  if (connectSqe_->inFlight()) {
    if (auto* fd = std::get_if<NetworkSocket>(&bindOptions)) {
      fileops::close(fd->toFd());
    }
    callback->connectErr(AsyncSocketException(
        AsyncSocketException::NOT_OPEN, "connection in flight", -1));
    return;
  }
  if (fd_ != NetworkSocket{}) {
    if (auto* fd = std::get_if<NetworkSocket>(&bindOptions)) {
      fileops::close(fd->toFd());
    }
    callback->connectErr(AsyncSocketException(
        AsyncSocketException::NOT_OPEN, "connection is connected", -1));
    return;
  }
  connectCallback_ = callback;
  peerAddress_ = address;

  if (auto* boundFd = std::get_if<NetworkSocket>(&bindOptions)) {
    struct sockaddr_storage peerAddr{};
    socklen_t peerLen = sizeof(peerAddr);
    if (::getpeername(
            boundFd->toFd(),
            reinterpret_cast<struct sockaddr*>(&peerAddr),
            &peerLen) == 0) {
      fileops::close(boundFd->toFd());
      callback->connectErr(AsyncSocketException(
          AsyncSocketException::INVALID_STATE, "boundFd is already connected"));
      return;
    }
    setFd(*boundFd);
  } else {
    setFd(makeConnectSocket(address));
  }

  {
    auto result =
        applySocketOptions(fd_, options, SocketOptionKey::ApplyPos::PRE_BIND);
    if (result != 0) {
      callback->connectErr(AsyncSocketException(
          AsyncSocketException::INTERNAL_ERROR,
          "failed to set socket option",
          result));
      return;
    }
  }

  // bind the socket to the interface
  if (!ifName.empty() &&
      setSockOpt(
          SOL_SOCKET, SO_BINDTODEVICE, ifName.c_str(), ifName.length())) {
    auto errnoCopy = errno;
    callback->connectErr(AsyncSocketException(
        AsyncSocketException::NOT_OPEN,
        "failed to bind to device: " + ifName,
        errnoCopy));
    return;
  }

  // bind the socket
  if (auto* bindAddr = std::get_if<folly::SocketAddress>(&bindOptions);
      bindAddr && *bindAddr != anyAddress()) {
    sockaddr_storage addrStorage;
    auto saddr = reinterpret_cast<sockaddr*>(&addrStorage);

    int one = 1;
#if defined(IP_BIND_ADDRESS_NO_PORT) && !FOLLY_MOBILE
    // If the any port is specified with a non-any address this is typically
    // a client socket. However, calling bind before connect without
    // IP_BIND_ADDRESS_NO_PORT forces the OS to find a unique port relying
    // on only the local tuple. This limits the range of available ephemeral
    // ports.  Using the IP_BIND_ADDRESS_NO_PORT delays assigning a port until
    // connect expanding the available port range, unless
    // setBindAddressNoPort() is called.
    if (bindAddr->getPort() == 0) {
      if (bindAddressNoPort_ &&
          setSockOpt(IPPROTO_IP, IP_BIND_ADDRESS_NO_PORT, &one, sizeof(one))) {
        auto errnoCopy = errno;
        callback->connectErr(AsyncSocketException(
            AsyncSocketException::NOT_OPEN,
            "failed to setsockopt IP_BIND_ADDRESS_NO_PORT prior to bind on " +
                bindAddr->describe(),
            errnoCopy));
        return;
      }
    } else {
#else
    {
#endif
      if (setSockOpt(SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one))) {
        auto errnoCopy = errno;
        callback->connectErr(AsyncSocketException(
            AsyncSocketException::NOT_OPEN,
            "failed to setsockopt SO_REUSEADDR prior to bind on " +
                bindAddr->describe(),
            errnoCopy));
        return;
      }
    }

    bindAddr->getAddress(&addrStorage);

    if (::bind(fd_.toFd(), saddr, bindAddr->getActualSize()) != 0) {
      auto errnoCopy = errno;
      callback->connectErr(AsyncSocketException(
          AsyncSocketException::NOT_OPEN,
          "failed to bind to async io_uring socket: " + bindAddr->describe(),
          errnoCopy));
      return;
    }
  }

  {
    auto result =
        applySocketOptions(fd_, options, SocketOptionKey::ApplyPos::POST_BIND);
    if (result != 0) {
      callback->connectErr(AsyncSocketException(
          AsyncSocketException::INTERNAL_ERROR,
          "failed to set socket option",
          result));
      return;
    }
  }

  connectCallback_->preConnect(fd_);
  if (connectTimeout_.count() > 0) {
    if (!connectSqe_->scheduleTimeout(
            connectTimeout_ + std::chrono::milliseconds(3000))) {
      connectCallback_->connectErr(AsyncSocketException(
          AsyncSocketException::INTERNAL_ERROR,
          "failed to schedule connect timeout"));
      connectCallback_ = nullptr;
      connectSqe_.reset();
      return;
    }
  }
  // if TCP Fast Open is
  if (enableTFO_) {
    state_ = State::FastOpen;
    VLOG(5) << "Not submitting connect as in fast open";
    connectCallback_->connectSuccess();
    connectCallback_ = nullptr;
  } else {
    state_ = State::Connecting;
    backend_->submit(*connectSqe_);
  }
}

void AsyncIoUringSocket::cancelConnect() { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::processConnectSubmit(
    struct io_uring_sqe* sqe, sockaddr_storage& storage) { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::setStateEstablished() { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::appendPreReceive(
    std::unique_ptr<IOBuf> iobuf) noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::allowReads() { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::previousReadDone() { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::processConnectResult(const io_uring_cqe* cqe) { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::processConnectTimeout() { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::processFastOpenResult(
    const io_uring_cqe* cqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline bool AsyncIoUringSocket::ReadSqe::readCallbackUseIoBufs() const { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::readEOF() { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::readError() { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::setReadCB(ReadCallback* callback) { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::submitRead(bool now) { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::ReadSqe::invalidState(ReadCallback* callback) { __builtin_trap() /* STUB: not implemented */; }

bool AsyncIoUringSocket::error() const { __builtin_trap() /* STUB: not implemented */; }

bool AsyncIoUringSocket::good() const { __builtin_trap() /* STUB: not implemented */; }

bool AsyncIoUringSocket::hangup() const { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::ReadSqe::setReadCallback(
    ReadCallback* callback, bool submitNow) { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::ReadSqe::processOldEventBaseRead() { __builtin_trap() /* STUB: not implemented */; }

bool AsyncIoUringSocket::ReadSqe::isEOF(const io_uring_cqe* cqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::ReadSqe::callback(const io_uring_cqe* cqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::ReadSqe::callbackCancelled(
    const io_uring_cqe* cqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::ReadSqe::processSubmit(
    struct io_uring_sqe* sqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::ReadSqe::sendReadBuf(
    std::unique_ptr<IOBuf> buf, std::unique_ptr<IOBuf>& overflow) noexcept { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> AsyncIoUringSocket::ReadSqe::takePreReceivedData() { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::ReadSqe::appendReadData(
    std::unique_ptr<IOBuf> data, std::unique_ptr<IOBuf>& overflow) noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::setPreReceivedData(std::unique_ptr<IOBuf> data) { __builtin_trap() /* STUB: not implemented */; }

AsyncIoUringSocket::WriteSqe::WriteSqe(
    AsyncIoUringSocket* parent,
    WriteCallback* callback,
    std::unique_ptr<IOBuf>&& buf,
    WriteFlags flags,
    ZeroCopyOptions options)
    : IoSqeBase(IoSqeBase::Type::Write),
      parent_(parent),
      callback_(callback),
      buf_(std::move(buf)),
      flags_(flags),
      totalLength_(0),
      zcOptions_(options) { __builtin_trap() /* STUB: not implemented */; }

int AsyncIoUringSocket::WriteSqe::sendMsgFlags() const { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::WriteSqe::processSubmit(
    struct io_uring_sqe* sqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

namespace {

struct DetachFdState : AsyncReader::ReadCallback {
  DetachFdState(
      AsyncIoUringSocket* s, AsyncDetachFdCallback* cb, NetworkSocket fd)
      : socket(s), callback(cb), ns(fd) { __builtin_trap() /* STUB: not implemented */; }
  AsyncIoUringSocket* socket;
  AsyncDetachFdCallback* callback;
  NetworkSocket ns;
  std::unique_ptr<IOBuf> unread;
  std::unique_ptr<IOBuf> buffer;

  void done() { __builtin_trap() /* STUB: not implemented */; }

  // ReadCallback:
  void getReadBuffer(void** bufReturn, size_t* lenReturn) override { __builtin_trap() /* STUB: not implemented */; }

  void readErr(const AsyncSocketException&) noexcept override { __builtin_trap() /* STUB: not implemented */; }
  void readEOF() noexcept override { __builtin_trap() /* STUB: not implemented */; }
  void readBufferAvailable(std::unique_ptr<IOBuf> buf) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void readDataAvailable(size_t len) noexcept override { __builtin_trap() /* STUB: not implemented */; }
  bool isBufferMovable() noexcept override { __builtin_trap() /* STUB: not implemented */; }
};

struct CancelSqe : IoSqeBase {
  explicit CancelSqe(IoSqeBase* sqe, folly::Function<void()> fn = {})
      : IoSqeBase(IoSqeBase::Type::Cancel), target_(sqe), fn_(std::move(fn)) { __builtin_trap() /* STUB: not implemented */; }
  void processSubmit(struct io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }
  void callback(const io_uring_cqe*) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void callbackCancelled(const io_uring_cqe*) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  IoSqeBase* target_;
  folly::Function<void()> fn_;
};

} // namespace

void AsyncIoUringSocket::asyncDetachFd(AsyncDetachFdCallback* callback) { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::attachEventBase(EventBase* evb) { __builtin_trap() /* STUB: not implemented */; }

bool AsyncIoUringSocket::isDetachable() const { __builtin_trap() /* STUB: not implemented */; }

namespace {

struct DetachReadCallback : AsyncReader::ReadCallback {
  explicit DetachReadCallback() { __builtin_trap() /* STUB: not implemented */; }

  void getReadBuffer(void** bufReturn, size_t* lenReturn) override { __builtin_trap() /* STUB: not implemented */; }

  void readDataAvailable(size_t len) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void readErr(const AsyncSocketException&) noexcept override { __builtin_trap() /* STUB: not implemented */; }
  void readEOF() noexcept override { __builtin_trap() /* STUB: not implemented */; }
  void done() noexcept { __builtin_trap() /* STUB: not implemented */; }

  folly::Promise<std::unique_ptr<folly::IOBuf>> prom;
  std::unique_ptr<folly::IOBuf> buf_;
};

} // namespace

void AsyncIoUringSocket::detachEventBase() { __builtin_trap() /* STUB: not implemented */; }

bool AsyncIoUringSocket::ReadSqe::waitingForOldEventBaseRead() const { __builtin_trap() /* STUB: not implemented */; }

folly::Optional<folly::SemiFuture<std::unique_ptr<IOBuf>>>
AsyncIoUringSocket::ReadSqe::detachEventBase() {
  alive_ = nullptr;
  parent_ = nullptr;
  setEventBase(nullptr);
  return std::move(oldEventBaseRead_);
}

void AsyncIoUringSocket::ReadSqe::attachEventBase() { __builtin_trap() /* STUB: not implemented */; }

AsyncIoUringSocket::FastOpenSqe::FastOpenSqe(
    AsyncIoUringSocket* parent,
    SocketAddress const& addr,
    std::unique_ptr<WriteSqe> i)
    : IoSqeBase(IoSqeBase::Type::Open),
      parent_(parent),
      initialWrite(std::move(i)) { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::FastOpenSqe::cleanupMsg() noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::FastOpenSqe::processSubmit(
    struct io_uring_sqe* sqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::processWriteQueue() noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::writeDone() noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::doSubmitWrite() noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::doReSubmitWrite() noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::failAllWrites() noexcept { __builtin_trap() /* STUB: not implemented */; }

std::pair<
    folly::SemiFuture<std::vector<std::pair<int, uint32_t>>>,
    AsyncIoUringSocket::WriteSqe*>
AsyncIoUringSocket::WriteSqe::detachEventBase() {
  auto [promise, future] =
      makePromiseContract<std::vector<std::pair<int, uint32_t>>>();
  auto newSqe =
      new WriteSqe(parent_, callback_, std::move(buf_), flags_, zcOptions_);

  // make sure to keep the state of where we are in the write
  newSqe->totalLength_ = totalLength_;
  newSqe->iov_ = iov_;
  newSqe->msg_ = msg_;
  newSqe->refs_ = refs_;

  parent_ = nullptr;
  setEventBase(nullptr);
  detachedSignal_ =
      [prom = std::move(promise),
       ret = std::vector<std::pair<int, uint32_t>>{},
       refs = refs_](int res, uint32_t flags) mutable -> bool {
    ret.emplace_back(res, flags);
    VLOG(5) << "DetachedSignal, now refs=" << refs;
    if (flags & IORING_CQE_F_NOTIF) {
      --refs;
    } else if (!(flags & IORING_CQE_F_MORE)) {
      --refs;
    }
    if (refs == 0) {
      prom.setValue(std::move(ret));
      return true;
    }
    return false;
  };
  return std::make_pair(std::move(future), newSqe);
}

void AsyncIoUringSocket::WriteSqe::callbackCancelled(
    const io_uring_cqe* cqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::WriteSqe::callback(const io_uring_cqe* cqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::failWrite(const AsyncSocketException& ex) { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::write(
    WriteCallback* callback, const void* buff, size_t n, WriteFlags wf) { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::writev(
    WriteCallback* callback, const iovec* iov, size_t n, WriteFlags wf) { __builtin_trap() /* STUB: not implemented */; }

bool AsyncIoUringSocket::canZC(std::unique_ptr<IOBuf> const& buf) const { __builtin_trap() /* STUB: not implemented */; }

namespace {
struct NullWriteCallback : AsyncWriter::WriteCallback {
  void writeSuccess() noexcept override { __builtin_trap() /* STUB: not implemented */; }
  void writeErr(size_t, const AsyncSocketException&) noexcept override { __builtin_trap() /* STUB: not implemented */; }

} sNullWriteCallback;

} // namespace

void AsyncIoUringSocket::writeChain(
    WriteCallback* callback, std::unique_ptr<IOBuf>&& buf, WriteFlags flags) { __builtin_trap() /* STUB: not implemented */; }

namespace {

class UnregisterFdSqe : public IoSqeBase {
 public:
  UnregisterFdSqe(IoUringBackend* b, IoUringFdRegistrationRecord* f)
      : backend(b), fd(f) { __builtin_trap() /* STUB: not implemented */; }

  void processSubmit(struct io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void callback(const io_uring_cqe*) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void callbackCancelled(const io_uring_cqe* cqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }

 private:
  IoUringBackend* backend;
  IoUringFdRegistrationRecord* fd;
};

} // namespace

void AsyncIoUringSocket::unregisterFd() { __builtin_trap() /* STUB: not implemented */; }

NetworkSocket AsyncIoUringSocket::takeFd() { __builtin_trap() /* STUB: not implemented */; }

bool AsyncIoUringSocket::setZeroCopy(bool enable) { __builtin_trap() /* STUB: not implemented */; }

bool AsyncIoUringSocket::getZeroCopy() const { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::setZeroCopyEnableFunc(
    AsyncWriter::ZeroCopyEnableFunc func) { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::closeProcessSubmit(struct io_uring_sqe* sqe) { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::closeWithReset() { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::close() { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::closeNow() { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::sendTimeoutExpired() { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::startSendTimeout() { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::setSendTimeout(uint32_t ms) { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::getLocalAddress(SocketAddress* address) const { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::getPeerAddress(SocketAddress* address) const { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::cacheAddresses() { __builtin_trap() /* STUB: not implemented */; }

size_t AsyncIoUringSocket::getRawBytesReceived() const { __builtin_trap() /* STUB: not implemented */; }

int AsyncIoUringSocket::setNoDelay(bool noDelay) { __builtin_trap() /* STUB: not implemented */; }

int AsyncIoUringSocket::setSockOpt(
    int level, int optname, const void* optval, socklen_t optsize) { __builtin_trap() /* STUB: not implemented */; }

bool AsyncIoUringSocket::getTFOSucceeded() const { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::registerFd() { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::setFd(NetworkSocket ns) { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::shutdownWrite() { __builtin_trap() /* STUB: not implemented */; }

void AsyncIoUringSocket::shutdownWriteNow() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly

#endif
