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

#include <fmt/format.h>
#include <folly/io/async/AsyncSocket.h>

#include <sys/types.h>

#include <cerrno>
#include <sstream>

#include <boost/preprocessor/control/if.hpp>

#include <folly/Exception.h>
#include <folly/Overload.h>
#include <folly/Portability.h>
#include <folly/SocketAddress.h>
#include <folly/String.h>
#include <folly/io/Cursor.h>
#include <folly/io/IOBuf.h>
#include <folly/io/IOBufQueue.h>
#include <folly/io/SocketOptionMap.h>
#include <folly/io/async/IoUringBackend.h>
#include <folly/lang/CheckedMath.h>
#include <folly/portability/Fcntl.h>
#include <folly/portability/Sockets.h>
#include <folly/portability/SysMman.h>
#include <folly/portability/SysUio.h>
#include <folly/portability/Unistd.h>

#if defined(__linux__)
#include <linux/if_packet.h>
#include <linux/sockios.h>
#include <sys/ioctl.h>
#endif

using ZeroCopyMemStore = folly::AsyncReader::ReadCallback::ZeroCopyMemStore;

namespace {
class ZeroCopyMMapMemStoreFallback : public ZeroCopyMemStore {
 public:
  ZeroCopyMMapMemStoreFallback(size_t /*entries*/, size_t /*size*/) { __builtin_trap() /* STUB: not implemented */; }
  ~ZeroCopyMMapMemStoreFallback() override = default;
  ZeroCopyMemStore::EntryPtr get() override { __builtin_trap() /* STUB: not implemented */; }

  void put(ZeroCopyMemStore::Entry* /*entry*/) override { __builtin_trap() /* STUB: not implemented */; }
};

#if defined(TCP_ZEROCOPY_RECEIVE)
std::unique_ptr<folly::IOBuf> getRXZeroCopyIOBuf(
    ZeroCopyMemStore::EntryPtr&& ptr) { __builtin_trap() /* STUB: not implemented */; }

class ZeroCopyMMapMemStoreReal : public ZeroCopyMemStore {
 public:
  ZeroCopyMMapMemStoreReal(size_t entries, size_t size) { __builtin_trap() /* STUB: not implemented */; }
  ~ZeroCopyMMapMemStoreReal() override { __builtin_trap() /* STUB: not implemented */; }

  ZeroCopyMemStore::EntryPtr get() override { __builtin_trap() /* STUB: not implemented */; }

  void put(ZeroCopyMemStore::Entry* entry) override { __builtin_trap() /* STUB: not implemented */; }

 private:
  std::vector<ZeroCopyMemStore::Entry> entries_;
  std::mutex availMutex_;
  std::deque<ZeroCopyMemStore::Entry*> avail_;
  void* addr_{nullptr};
  size_t numEntries_{0};
  size_t entrySize_{0};
};

using ZeroCopyMMapMemStore = ZeroCopyMMapMemStoreReal;
#else
using ZeroCopyMMapMemStore = ZeroCopyMMapMemStoreFallback;
#endif

#if FOLLY_HAS_LIBURING
bool checkIoUringBackend(folly::EventBase* evb) { __builtin_trap() /* STUB: not implemented */; }
#else
bool checkIoUringBackend(folly::EventBase*) { __builtin_trap() /* STUB: not implemented */; }
#endif
} // namespace

#if FOLLY_HAVE_VLA
#define FOLLY_HAVE_VLA_01 1
#else
#define FOLLY_HAVE_VLA_01 0
#endif

using std::string;
using std::unique_ptr;

namespace fsp = folly::portability::sockets;

namespace folly {

static constexpr bool msgErrQueueSupported =
#ifdef FOLLY_HAVE_MSG_ERRQUEUE
    true;
#else
    false;
#endif // FOLLY_HAVE_MSG_ERRQUEUE

std::unique_ptr<ZeroCopyMemStore> AsyncSocket::createDefaultZeroCopyMemStore(
    size_t entries, size_t size) { __builtin_trap() /* STUB: not implemented */; }

static AsyncSocketException const& getSocketClosedLocallyEx() { __builtin_trap() /* STUB: not implemented */; }

static AsyncSocketException const& getSocketShutdownForWritesEx() { __builtin_trap() /* STUB: not implemented */; }

namespace {
#if FOLLY_HAVE_SO_TIMESTAMPING
const sock_extended_err* FOLLY_NULLABLE
cmsgToSockExtendedErr(const cmsghdr& cmsg) { __builtin_trap() /* STUB: not implemented */; }

const sock_extended_err* FOLLY_NULLABLE
cmsgToSockExtendedErrTimestamping(const cmsghdr& cmsg) { __builtin_trap() /* STUB: not implemented */; }

const scm_timestamping* FOLLY_NULLABLE
cmsgToScmTimestamping(const cmsghdr& cmsg) { __builtin_trap() /* STUB: not implemented */; }

#endif // FOLLY_HAVE_SO_TIMESTAMPING
} // namespace

// TODO: It might help performance to provide a version of BytesWriteRequest
// that users could derive from, so we can avoid the extra allocation for each
// call to write()/writev().
//
// We would need the version for external users where they provide the iovec
// storage space, and only our internal version would allocate it at the end of
// the WriteRequest.

/* The default WriteRequest implementation, used for write(), writev() and
 * writeChain()
 *
 * A new BytesWriteRequest operation is allocated on the heap for all write
 * operations that cannot be completed immediately.
 */
class AsyncSocket::BytesWriteRequest : public AsyncSocket::WriteRequest {
 public:
  static BytesWriteRequest* newRequest(
      AsyncSocket* socket,
      WriteCallbackWithState callbackWithState,
      const iovec* ops,
      uint32_t opCount,
      uint32_t partialWritten,
      uint32_t bytesWritten,
      unique_ptr<IOBuf>&& ioBuf,
      WriteFlags flags) { __builtin_trap() /* STUB: not implemented */; }

  void destroy() override { __builtin_trap() /* STUB: not implemented */; }

  WriteResult performWrite() override { __builtin_trap() /* STUB: not implemented */; }

  bool isComplete() override { __builtin_trap() /* STUB: not implemented */; }

  void consume() override { __builtin_trap() /* STUB: not implemented */; }

 private:
  BytesWriteRequest(
      AsyncSocket* socket,
      WriteCallbackWithState callbackWithState,
      const struct iovec* ops,
      uint32_t opCount,
      uint32_t partialBytes,
      uint32_t bytesWritten,
      unique_ptr<IOBuf>&& ioBuf,
      WriteFlags flags)
      : AsyncSocket::WriteRequest(socket, callbackWithState),
        opCount_(opCount),
        opIndex_(0),
        flags_(flags),
        ioBuf_(std::move(ioBuf)),
        opsWritten_(0),
        partialBytes_(partialBytes),
        bytesWritten_(bytesWritten) { __builtin_trap() /* STUB: not implemented */; }

  // private destructor, to ensure callers use destroy()
  ~BytesWriteRequest() override = default;

  const struct iovec* getOps() const { __builtin_trap() /* STUB: not implemented */; }

  uint32_t getOpCount() const { __builtin_trap() /* STUB: not implemented */; }

  uint32_t opCount_; ///< number of entries in writeOps_
  uint32_t opIndex_; ///< current index into writeOps_
  WriteFlags flags_; ///< set for WriteFlags
  bool zeroCopyRequest_{
      false}; ///< if we sent any part of the ioBuf_ with zerocopy
  unique_ptr<IOBuf> ioBuf_; ///< underlying IOBuf, or nullptr if N/A

  // for consume(), how much we wrote on the last write
  uint32_t opsWritten_; ///< complete ops written
  uint32_t partialBytes_; ///< partial bytes of incomplete op written
  ssize_t bytesWritten_; ///< bytes written altogether

  struct iovec writeOps_[]; ///< write operation(s) list
};

int AsyncSocket::SendMsgParamsCallback::getDefaultFlags(
    folly::WriteFlags flags, bool zeroCopyEnabled) noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncSocket::SendMsgParamsCallback::getAncillaryData(
    folly::WriteFlags flags,
    void* data,
    const WriteRequestTag& writeTag,
    const bool byteEventsEnabled) noexcept { __builtin_trap() /* STUB: not implemented */; }

uint32_t AsyncSocket::SendMsgParamsCallback::getAncillaryDataSize(
    folly::WriteFlags flags,
    const WriteRequestTag&,
    const bool byteEventsEnabled) noexcept { __builtin_trap() /* STUB: not implemented */; }

folly::Optional<AsyncSocket::ByteEvent>
AsyncSocket::ByteEventHelper::processCmsg(
    const cmsghdr& cmsg, const size_t rawBytesWritten) { __builtin_trap() /* STUB: not implemented */; }

namespace {
AsyncSocket::SendMsgParamsCallback defaultSendMsgParamsCallback;

// Based on flags, signal the transparent handler to disable certain functions
void disableTransparentFunctions(
    NetworkSocket fd, bool noTransparentTls, bool noTSocks) { __builtin_trap() /* STUB: not implemented */; }

constexpr size_t kSmallIoVecSize = 64;

} // namespace

AsyncSocket::AsyncSocket()
    : eventBase_(nullptr),
      writeTimeout_(this, nullptr),
      ioHandler_(this, nullptr),
      immediateReadHandler_(this),
      observerContainer_(this) { __builtin_trap() /* STUB: not implemented */; }

AsyncSocket::AsyncSocket(EventBase* evb)
    : eventBase_(evb),
      writeTimeout_(this, evb),
      ioHandler_(this, evb),
      immediateReadHandler_(this),
      observerContainer_(this) { __builtin_trap() /* STUB: not implemented */; }

AsyncSocket::AsyncSocket(
    EventBase* evb,
    const folly::SocketAddress& address,
    uint32_t connectTimeout,
    bool useZeroCopy)
    : AsyncSocket(evb) { __builtin_trap() /* STUB: not implemented */; }

AsyncSocket::AsyncSocket(
    EventBase* evb,
    const std::string& ip,
    uint16_t port,
    uint32_t connectTimeout,
    bool useZeroCopy)
    : AsyncSocket(evb) { __builtin_trap() /* STUB: not implemented */; }

AsyncSocket::AsyncSocket(
    EventBase* evb,
    NetworkSocket fd,
    uint32_t zeroCopyBufId,
    const SocketAddress* peerAddress,
    folly::Optional<std::chrono::steady_clock::time_point>
        maybeConnectionEstablishTime)
    : zeroCopyBufId_(zeroCopyBufId),
      state_(StateEnum::ESTABLISHED),
      fd_(fd),
      addr_(peerAddress ? *peerAddress : folly::SocketAddress()),
      eventBase_(evb),
      writeTimeout_(this, evb),
      ioHandler_(this, evb, fd),
      immediateReadHandler_(this),
      maybeConnectionEstablishTime_(std::move(maybeConnectionEstablishTime)),
      observerContainer_(this) { __builtin_trap() /* STUB: not implemented */; }

AsyncSocket::AsyncSocket(AsyncSocket* oldAsyncSocket)
    : zeroCopyBufId_(oldAsyncSocket->getZeroCopyBufId()),
      state_(oldAsyncSocket->state_),
      fd_(oldAsyncSocket->getNetworkSocket()),
      addr_(oldAsyncSocket->addr_),
      eventBase_(oldAsyncSocket->getEventBase()),
      writeTimeout_(this, eventBase_),
      ioHandler_(this, eventBase_, fd_),
      immediateReadHandler_(this),
      appBytesWritten_(oldAsyncSocket->appBytesWritten_),
      rawBytesWritten_(oldAsyncSocket->rawBytesWritten_),
      preReceivedData_(std::move(oldAsyncSocket->preReceivedData_)),
      connectStartTime_(oldAsyncSocket->connectStartTime_),
      connectEndTime_(oldAsyncSocket->connectEndTime_),
      maybeConnectionEstablishTime_(
          oldAsyncSocket->maybeConnectionEstablishTime_),
      tfoInfo_(std::move(oldAsyncSocket->tfoInfo_)),
      byteEventHelper_(std::move(oldAsyncSocket->byteEventHelper_)),
      observerContainer_(this, std::move(oldAsyncSocket->observerContainer_)) { __builtin_trap() /* STUB: not implemented */; }

AsyncSocket::AsyncSocket(AsyncSocket::UniquePtr oldAsyncSocket)
    : AsyncSocket(oldAsyncSocket.get()) { __builtin_trap() /* STUB: not implemented */; }

// init() method, since constructor forwarding isn't supported in most
// compilers yet.
void AsyncSocket::init() { __builtin_trap() /* STUB: not implemented */; }

AsyncSocket::~AsyncSocket() { __builtin_trap() /* STUB: not implemented */; }

void AsyncSocket::destroy() { __builtin_trap() /* STUB: not implemented */; }

NetworkSocket AsyncSocket::detachNetworkSocket() { __builtin_trap() /* STUB: not implemented */; }

void AsyncSocket::setShutdownSocketSet(
    const std::weak_ptr<ShutdownSocketSet>& wNewSS) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSocket::setCloseOnExec() { __builtin_trap() /* STUB: not implemented */; }

void AsyncSocket::connect(
    ConnectCallback* callback,
    const folly::SocketAddress& address,
    int timeout,
    const SocketOptionMap& options,
    const BindOptions& bindOptions,
    const std::string& ifName) noexcept { __builtin_trap() /* STUB: not implemented */; } // namespace folly
