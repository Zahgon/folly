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

#include <folly/io/async/AsyncUDPSocket.h>

#include <cerrno>

#include <boost/preprocessor/control/if.hpp>

#include <folly/Likely.h>
#include <folly/Utility.h>
#include <folly/io/SocketOptionMap.h>
#include <folly/io/async/EventBase.h>
#include <folly/portability/Fcntl.h>
#include <folly/portability/Sockets.h>
#include <folly/portability/Unistd.h>
#include <folly/small_vector.h>

// Due to the way kernel headers are included, this may or may not be defined.
// Number pulled from 3.10 kernel headers.
#ifndef SO_REUSEPORT
#define SO_REUSEPORT 15
#endif

#if FOLLY_HAVE_VLA
#define FOLLY_HAVE_VLA_01 1
#else
#define FOLLY_HAVE_VLA_01 0
#endif

// xplat UDP GSO socket options.
#ifdef _WIN32
#ifndef UDP_SEND_MSG_SIZE
#define UDP_SEND_MSG_SIZE 2
#endif
#define UDP_GSO_SOCK_OPT_LEVEL IPPROTO_UDP
#define UDP_GSO_SOCK_OPT_TYPE UDP_SEND_MSG_SIZE
#define GSO_OPT_TYPE DWORD
#else /* !_WIN32 */
#define UDP_GSO_SOCK_OPT_LEVEL SOL_UDP
#define UDP_GSO_SOCK_OPT_TYPE UDP_SEGMENT
#define GSO_OPT_TYPE uint16_t
#endif /* _WIN32 */

namespace fsp = folly::portability::sockets;

namespace folly {

void AsyncUDPSocket::fromMsg(
    [[maybe_unused]] ReadCallback::OnDataAvailableParams& params,
    [[maybe_unused]] struct msghdr& msg) { __builtin_trap() /* STUB: not implemented */; }
static constexpr bool msgErrQueueSupported =
#ifdef FOLLY_HAVE_MSG_ERRQUEUE
    true;
#else
    false;
#endif // FOLLY_HAVE_MSG_ERRQUEUE

AsyncUDPSocket::AsyncUDPSocket(EventBase* evb)
    : EventHandler(evb),
      readCallback_(nullptr),
      eventBase_(evb),
      fd_(),
      zeroCopyBookkeeping_(std::make_shared<ZeroCopyFdBookkeeping>()),
      ioBufFreeFuncReleaseCb_(this) { __builtin_trap() /* STUB: not implemented */; }

AsyncUDPSocket::~AsyncUDPSocket() { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::init(sa_family_t family, BindOptions bindOptions) { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::bind(
    const folly::SocketAddress& address, BindOptions bindOptions) { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::connect(const folly::SocketAddress& address) { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::dontFragment(bool df) { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::setDFAndTurnOffPMTU() { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::setErrMessageCallback(
    ErrMessageCallback* errMessageCallback) { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::setFD(NetworkSocket fd, FDOwnership ownership) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<AsyncUDPSocket> AsyncUDPSocket::createPeerOnSameFd() { __builtin_trap() /* STUB: not implemented */; }

bool AsyncUDPSocket::setZeroCopy(bool enable) { __builtin_trap() /* STUB: not implemented */; }

ssize_t AsyncUDPSocket::writeGSO(
    const folly::SocketAddress& address,
    const std::unique_ptr<folly::IOBuf>& buf,
    WriteOptions options) { __builtin_trap() /* STUB: not implemented */; }

int AsyncUDPSocket::getZeroCopyFlags() { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::ZeroCopyFdBookkeeping::registerBuf(
    std::unique_ptr<folly::IOBuf>&& buf, ReleaseIOBufCallback* cb) noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::ZeroCopyFdBookkeeping::onCompletion(
    uint32_t lo, uint32_t hi) noexcept { __builtin_trap() /* STUB: not implemented */; }

ssize_t AsyncUDPSocket::writeChain(
    const folly::SocketAddress& address,
    std::unique_ptr<folly::IOBuf>&& buf,
    WriteOptions options) { __builtin_trap() /* STUB: not implemented */; }

ssize_t AsyncUDPSocket::writeChain(
    WriteCallback* wcb,
    const folly::SocketAddress& address,
    std::unique_ptr<folly::IOBuf>&& buf,
    WriteOptions options) { __builtin_trap() /* STUB: not implemented */; } // namespace folly

ssize_t AsyncUDPSocket::write(
    const folly::SocketAddress& address,
    const std::unique_ptr<folly::IOBuf>& buf) { __builtin_trap() /* STUB: not implemented */; }

ssize_t AsyncUDPSocket::writev(
    const folly::SocketAddress& address,
    const struct iovec* vec,
    size_t iovec_len,
    WriteOptions options) { __builtin_trap() /* STUB: not implemented */; }

ssize_t AsyncUDPSocket::writevImpl(
    netops::Msgheader* msg, WriteOptions options) { __builtin_trap() /* STUB: not implemented */; }

ssize_t AsyncUDPSocket::writev(
    const folly::SocketAddress& address,
    const struct iovec* vec,
    size_t iovec_len) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Send the data in buffers to destination. Returns the return code from
 * ::sendmmsg.
 */
int AsyncUDPSocket::writem(
    Range<SocketAddress const*> addrs,
    const std::unique_ptr<folly::IOBuf>* bufs,
    size_t count) { __builtin_trap() /* STUB: not implemented */; }

int AsyncUDPSocket::writemGSO(
    Range<SocketAddress const*> addrs,
    const std::unique_ptr<folly::IOBuf>* bufs,
    size_t count,
    const WriteOptions* options) { __builtin_trap() /* STUB: not implemented */; }

int AsyncUDPSocket::writemv(
    Range<SocketAddress const*> addrs,
    iovec* iov,
    size_t* numIovecsInBuffer,
    size_t count) { __builtin_trap() /* STUB: not implemented */; }

int AsyncUDPSocket::writemGSOv(
    Range<SocketAddress const*> addrs,
    iovec* iov,
    size_t* numIovecsInBuffer,
    size_t count,
    const WriteOptions* options) { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::fillIoVec(
    const std::unique_ptr<folly::IOBuf>* bufs,
    struct iovec* iov,
    size_t* messageIovLens,
    size_t count,
    size_t iov_count) { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::fillMsgVec(
    Range<full_sockaddr_storage*> addrs,
    size_t* messageIovLens,
    size_t count,
    struct mmsghdr* msgvec,
    struct iovec* iov,
    const WriteOptions* options,
    char* control) { __builtin_trap() /* STUB: not implemented */; }

int AsyncUDPSocket::writeImplIOBufs(
    Range<SocketAddress const*> addrs,
    const std::unique_ptr<folly::IOBuf>* bufs,
    size_t count,
    struct mmsghdr* msgvec,
    const WriteOptions* options,
    char* control) { __builtin_trap() /* STUB: not implemented */; }

int AsyncUDPSocket::writeImpl(
    Range<SocketAddress const*> addrs,
    size_t* messageIovLens,
    struct iovec* iov,
    size_t count,
    struct mmsghdr* msgvec,
    const WriteOptions* options,
    char* control) { __builtin_trap() /* STUB: not implemented */; }

ssize_t AsyncUDPSocket::recvmsg(struct msghdr* msg, int flags) { __builtin_trap() /* STUB: not implemented */; }

int AsyncUDPSocket::recvmmsg(
    struct mmsghdr* msgvec,
    unsigned int vlen,
    unsigned int flags,
    struct timespec* timeout) { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::resumeRead(ReadCallback* cob) { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::pauseRead() { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::close() { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::handlerReady(uint16_t events) noexcept { __builtin_trap() /* STUB: not implemented */; }

bool AsyncUDPSocket::isZeroCopyMsg([[maybe_unused]] const cmsghdr& cmsg) { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::processZeroCopyMsg([[maybe_unused]] const cmsghdr& cmsg) { __builtin_trap() /* STUB: not implemented */; }

size_t AsyncUDPSocket::handleErrMessages() noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::failErrMessageRead(const AsyncSocketException& ex) { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::handleRead() noexcept { __builtin_trap() /* STUB: not implemented */; }

bool AsyncUDPSocket::updateRegistration() noexcept { __builtin_trap() /* STUB: not implemented */; }

bool AsyncUDPSocket::setGSO(int val) { __builtin_trap() /* STUB: not implemented */; }

int AsyncUDPSocket::getGSO() { __builtin_trap() /* STUB: not implemented */; }

bool AsyncUDPSocket::setGRO(bool bVal) { __builtin_trap() /* STUB: not implemented */; }

// packet timestamping
int AsyncUDPSocket::getTimestamping() { __builtin_trap() /* STUB: not implemented */; }

bool AsyncUDPSocket::setTimestamping(int val) { __builtin_trap() /* STUB: not implemented */; }

int AsyncUDPSocket::getGRO() { __builtin_trap() /* STUB: not implemented */; }

AsyncUDPSocket::TXTime AsyncUDPSocket::getTXTime() { __builtin_trap() /* STUB: not implemented */; }

bool AsyncUDPSocket::setTXTime(TXTime txTime) { __builtin_trap() /* STUB: not implemented */; }

bool AsyncUDPSocket::setRxZeroChksum6([[maybe_unused]] bool bVal) { __builtin_trap() /* STUB: not implemented */; }

bool AsyncUDPSocket::setTxZeroChksum6([[maybe_unused]] bool bVal) { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::setTosOrTrafficClass(uint8_t tosOrTclass) { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::applyOptions(
    const SocketOptionMap& options, SocketOptionKey::ApplyPos pos) { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::detachEventBase() { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::attachEventBase(folly::EventBase* evb) { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::setCmsgs(const SocketCmsgMap& cmsgs) { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::setNontrivialCmsgs(
    const SocketNontrivialCmsgMap& nontrivialCmsgs) { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::appendCmsgs(const SocketCmsgMap& cmsgs) { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::maybeUpdateDynamicCmsgs() noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncUDPSocket::appendNontrivialCmsgs(
    const SocketNontrivialCmsgMap& nontrivialCmsgs) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
