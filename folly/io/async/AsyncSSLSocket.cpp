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
#include <folly/io/async/AsyncSSLSocket.h>

#include <cerrno>
#include <chrono>
#include <memory>
#include <utility>

#include <folly/Indestructible.h>
#include <folly/SocketAddress.h>
#include <folly/SpinLock.h>
#include <folly/io/Cursor.h>
#include <folly/io/IOBuf.h>
#include <folly/io/SocketOptionMap.h>
#include <folly/io/async/EventBase.h>
#include <folly/io/async/ssl/BasicTransportCertificate.h>
#include <folly/portability/OpenSSL.h>
#include <folly/portability/Sockets.h>
#include <folly/ssl/SSLSession.h>
#include <folly/ssl/SSLSessionManager.h>

using std::shared_ptr;

using folly::SpinLock;
using folly::io::Cursor;
using folly::ssl::SSLSessionUniquePtr;

namespace {
using folly::AsyncSSLSocket;
using folly::SSLContext;
// For OpenSSL portability API
using namespace folly::ssl;
using folly::ssl::OpenSSLUtils;

// We have one single dummy SSL context so that we can implement attach
// and detach methods in a thread safe fashion without modifying openssl.
SSLContext* dummyCtx = nullptr;
SpinLock dummyCtxLock;

// If given min write size is less than this, buffer will be allocated on
// stack, otherwise it is allocated on heap
const size_t MAX_STACK_BUF_SIZE = 2048;

char const* str_or(char const* const str, char const* const def = "(unknown)") { __builtin_trap() /* STUB: not implemented */; }

void setup_SSL_CTX(SSL_CTX* ctx) { __builtin_trap() /* STUB: not implemented */; }

// Note: This is a Leaky Meyer's Singleton. The reason we can't use a non-leaky
// thing is because we will be setting this BIO_METHOD* inside BIOs owned by
// various SSL objects which may get callbacks even during teardown. We may
// eventually try to fix this
BIO_METHOD* getSSLBioMethod() { __builtin_trap() /* STUB: not implemented */; }

void* initsslBioMethod() { __builtin_trap() /* STUB: not implemented */; }

} // namespace

namespace folly {

class AsyncSSLSocketConnector
    : public AsyncSocket::ConnectCallback,
      public AsyncSSLSocket::HandshakeCB {
 private:
  AsyncSSLSocket* sslSocket_;
  AsyncSSLSocket::ConnectCallback* callback_;
  std::chrono::milliseconds timeout_;
  std::chrono::steady_clock::time_point startTime_;

 public:
  AsyncSSLSocketConnector(
      AsyncSSLSocket* sslSocket,
      AsyncSocket::ConnectCallback* callback,
      std::chrono::milliseconds timeout)
      : sslSocket_(sslSocket),
        callback_(callback),
        timeout_(timeout),
        startTime_(std::chrono::steady_clock::now()) { __builtin_trap() /* STUB: not implemented */; }

  ~AsyncSSLSocketConnector() override = default;

  void preConnect(folly::NetworkSocket fd) override { __builtin_trap() /* STUB: not implemented */; }

  void connectSuccess() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void connectErr(const AsyncSocketException& ex) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void handshakeSuc(AsyncSSLSocket* /* sock */) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void handshakeErr(
      AsyncSSLSocket* /* socket */,
      const AsyncSocketException& ex) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void fail(const AsyncSocketException& ex) { __builtin_trap() /* STUB: not implemented */; }
};

AsyncSSLSocket::AsyncSSLSocket(
    shared_ptr<const SSLContext> ctx, EventBase* evb, Options&& options)
    : AsyncSocket(evb),
      server_{options.isServer},
      ctx_{std::move(ctx)},
      certificateIdentityVerifier_{std::move(options.verifier)},
      handshakeTimeout_{this, evb},
      connectionTimeout_{this, evb},
      tlsextHostname_{std::move(options.serverName)} { __builtin_trap() /* STUB: not implemented */; }

AsyncSSLSocket::AsyncSSLSocket(
    std::shared_ptr<const folly::SSLContext> ctx,
    AsyncSocket::UniquePtr oldAsyncSocket,
    Options&& options)
    : AsyncSocket(std::move(oldAsyncSocket)),
      server_{options.isServer},
      ctx_{std::move(ctx)},
      certificateIdentityVerifier_{std::move(options.verifier)},
      handshakeTimeout_{this, AsyncSocket::getEventBase()},
      connectionTimeout_{this, AsyncSocket::getEventBase()},
      tlsextHostname_{std::move(options.serverName)} { __builtin_trap() /* STUB: not implemented */; }

/**
 * Create a client AsyncSSLSocket
 */
AsyncSSLSocket::AsyncSSLSocket(
    shared_ptr<const SSLContext> ctx,
    EventBase* evb,
    bool deferSecurityNegotiation)
    : AsyncSocket(evb),
      ctx_(std::move(ctx)),
      handshakeTimeout_(this, evb),
      connectionTimeout_(this, evb) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Create a server/client AsyncSSLSocket
 */
AsyncSSLSocket::AsyncSSLSocket(
    shared_ptr<const SSLContext> ctx,
    EventBase* evb,
    NetworkSocket fd,
    bool server,
    bool deferSecurityNegotiation,
    const SocketAddress* peerAddress)
    : AsyncSocket(evb, fd, 0, peerAddress),
      server_(server),
      ctx_(std::move(ctx)),
      handshakeTimeout_(this, evb),
      connectionTimeout_(this, evb) { __builtin_trap() /* STUB: not implemented */; }

AsyncSSLSocket::AsyncSSLSocket(
    shared_ptr<const SSLContext> ctx,
    AsyncSocket* oldAsyncSocket,
    bool server,
    bool deferSecurityNegotiation)
    : AsyncSocket(oldAsyncSocket),
      server_(server),
      ctx_(std::move(ctx)),
      handshakeTimeout_(this, AsyncSocket::getEventBase()),
      connectionTimeout_(this, AsyncSocket::getEventBase()) { __builtin_trap() /* STUB: not implemented */; }

AsyncSSLSocket::AsyncSSLSocket(
    shared_ptr<const SSLContext> ctx,
    AsyncSocket::UniquePtr oldAsyncSocket,
    bool server,
    bool deferSecurityNegotiation)
    : AsyncSSLSocket(
          ctx, oldAsyncSocket.get(), server, deferSecurityNegotiation) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Create a client AsyncSSLSocket and allow tlsext_hostname
 * to be sent in Client Hello.
 */
AsyncSSLSocket::AsyncSSLSocket(
    const shared_ptr<const SSLContext>& ctx,
    EventBase* evb,
    const std::string& serverName,
    bool deferSecurityNegotiation)
    : AsyncSSLSocket(ctx, evb, deferSecurityNegotiation) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Create a client AsyncSSLSocket from an already connected fd
 * and allow tlsext_hostname to be sent in Client Hello.
 */
AsyncSSLSocket::AsyncSSLSocket(
    const shared_ptr<const SSLContext>& ctx,
    EventBase* evb,
    NetworkSocket fd,
    const std::string& serverName,
    bool deferSecurityNegotiation,
    const SocketAddress* peerAddress)
    : AsyncSSLSocket(
          ctx, evb, fd, false, deferSecurityNegotiation, peerAddress) { __builtin_trap() /* STUB: not implemented */; }

AsyncSSLSocket::~AsyncSSLSocket() { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::init() { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::closeNow() { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::shutdownWrite() { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::shutdownWriteNow() { __builtin_trap() /* STUB: not implemented */; }

bool AsyncSSLSocket::readable() const { __builtin_trap() /* STUB: not implemented */; }

bool AsyncSSLSocket::good() const { __builtin_trap() /* STUB: not implemented */; }

// The AsyncTransport definition of 'good' states that the transport is
// ready to perform reads and writes, so sslState_ == UNINIT must report !good.
// connecting can be true when the sslState_ == UNINIT because the AsyncSocket
// is connected but we haven't initiated the call to SSL_connect.
bool AsyncSSLSocket::connecting() const { __builtin_trap() /* STUB: not implemented */; }

std::string AsyncSSLSocket::getApplicationProtocol() const noexcept { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> AsyncSSLSocket::getExportedKeyingMaterial(
    folly::StringPiece label,
    std::unique_ptr<IOBuf> context,
    uint16_t length) const { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::setSupportedApplicationProtocols(
    const std::vector<std::string>& supportedProtocols) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::setEorTracking(bool track) { __builtin_trap() /* STUB: not implemented */; }

size_t AsyncSSLSocket::getRawBytesWritten() const { __builtin_trap() /* STUB: not implemented */; }

size_t AsyncSSLSocket::getRawBytesReceived() const { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::invalidState(HandshakeCB* callback) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::sslAccept(
    HandshakeCB* callback,
    std::chrono::milliseconds timeout,
    const SSLContext::SSLVerifyPeerEnum& verifyPeer) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::attachSSLContext(
    const std::shared_ptr<const SSLContext>& ctx) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::detachSSLContext() { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::switchServerSSLContext(
    const std::shared_ptr<const SSLContext>& handshakeCtx) { __builtin_trap() /* STUB: not implemented */; }

bool AsyncSSLSocket::isServerNameMatch() const { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::setServerName(std::string serverName) noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::timeoutExpired(
    std::chrono::milliseconds timeout) noexcept { __builtin_trap() /* STUB: not implemented */; }

int AsyncSSLSocket::getSSLExDataIndex() { __builtin_trap() /* STUB: not implemented */; }

AsyncSSLSocket* AsyncSSLSocket::getFromSSL(const SSL* ssl) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::failHandshake(
    const char* /* fn */, const AsyncSocketException& ex) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::invokeHandshakeErr(const AsyncSocketException& ex) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::invokeHandshakeCB() { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::connect(
    ConnectCallback* callback,
    const folly::SocketAddress& address,
    int timeout,
    const SocketOptionMap& options,
    const BindOptions& bindOptions,
    const std::string& ifName) noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::connect(
    ConnectCallback* callback,
    const folly::SocketAddress& address,
    std::chrono::milliseconds connectTimeout,
    std::chrono::milliseconds totalConnectTimeout,
    const SocketOptionMap& options,
    const BindOptions& bindOptions,
    const std::string& ifName) noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::cancelConnect() { __builtin_trap() /* STUB: not implemented */; }

bool AsyncSSLSocket::needsPeerVerification() const { __builtin_trap() /* STUB: not implemented */; }

bool AsyncSSLSocket::applyVerificationOptions(const ssl::SSLUniquePtr& ssl) { __builtin_trap() /* STUB: not implemented */; }

bool AsyncSSLSocket::setupSSLBio() { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::sslConn(
    HandshakeCB* callback,
    std::chrono::milliseconds timeout,
    const SSLContext::SSLVerifyPeerEnum& verifyPeer) { __builtin_trap() /* STUB: not implemented */; }

// This could be called multiple times, during normal ssl connections
// and after TFO fallback.
void AsyncSSLSocket::startSSLConnect() { __builtin_trap() /* STUB: not implemented */; }

shared_ptr<ssl::SSLSession> AsyncSSLSocket::getSSLSession() { __builtin_trap() /* STUB: not implemented */; }

const SSL* AsyncSSLSocket::getSSL() const { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::setSSLSession(shared_ptr<ssl::SSLSession> session) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::setRawSSLSession(SSLSessionUniquePtr session) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::getSelectedNextProtocol(
    const unsigned char** protoName, unsigned* protoLen) const { __builtin_trap() /* STUB: not implemented */; }

bool AsyncSSLSocket::getSelectedNextProtocolNoThrow(
    const unsigned char** protoName, unsigned* protoLen) const { __builtin_trap() /* STUB: not implemented */; }

bool AsyncSSLSocket::getSSLSessionReused() const { __builtin_trap() /* STUB: not implemented */; }

const char* AsyncSSLSocket::getNegotiatedCipherName() const { __builtin_trap() /* STUB: not implemented */; }

/* static */
const char* AsyncSSLSocket::getSSLServerNameFromSSL(SSL* ssl) { __builtin_trap() /* STUB: not implemented */; }

const char* AsyncSSLSocket::getSSLServerName() const { __builtin_trap() /* STUB: not implemented */; }

const char* AsyncSSLSocket::getSSLServerNameNoThrow() const { __builtin_trap() /* STUB: not implemented */; }

int AsyncSSLSocket::getSSLVersion() const { __builtin_trap() /* STUB: not implemented */; }

const char* AsyncSSLSocket::getSSLCertSigAlgName() const { __builtin_trap() /* STUB: not implemented */; }

int AsyncSSLSocket::getSSLCertSize() const { __builtin_trap() /* STUB: not implemented */; }

const AsyncTransportCertificate* AsyncSSLSocket::getPeerCertificate() const { __builtin_trap() /* STUB: not implemented */; }

const AsyncTransportCertificate* AsyncSSLSocket::getSelfCertificate() const { __builtin_trap() /* STUB: not implemented */; }

bool AsyncSSLSocket::willBlock(
    int ret, int* sslErrorOut, unsigned long* errErrorOut) noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::checkForImmediateRead() noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::restartSSLAccept() { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::handleAccept() noexcept { __builtin_trap() /* STUB: not implemented */; }

const char* AsyncSSLSocket::getNegotiatedGroup() const { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::handleReturnFromSSLAccept(int ret) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::handleConnect() noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::invokeConnectErr(const AsyncSocketException& ex) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::invokeConnectSuccess() { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::scheduleConnectTimeout() { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::handleRead() noexcept { __builtin_trap() /* STUB: not implemented */; }

AsyncSocket::ReadResult AsyncSSLSocket::performReadSingle(
    void* buf, const size_t buflen) { __builtin_trap() /* STUB: not implemented */; }

AsyncSocket::ReadResult AsyncSSLSocket::performReadMsg(
    struct ::msghdr& msg, AsyncReader::ReadCallback::ReadMode readMode) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::handleWrite() noexcept { __builtin_trap() /* STUB: not implemented */; }

AsyncSocket::WriteResult AsyncSSLSocket::interpretSSLError(int rc, int error) { __builtin_trap() /* STUB: not implemented */; }

AsyncSocket::WriteResult AsyncSSLSocket::performWrite(
    const iovec* vec,
    uint32_t count,
    WriteFlags flags,
    uint32_t* countWritten,
    uint32_t* partialWritten,
    WriteRequestTag writeTag) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::sslInfoCallback(const SSL* ssl, int where, int ret) { __builtin_trap() /* STUB: not implemented */; }

int AsyncSSLSocket::bioWrite(BIO* b, const char* in, int inl) { __builtin_trap() /* STUB: not implemented */; }

int AsyncSSLSocket::bioRead(BIO* b, char* out, int outl) { __builtin_trap() /* STUB: not implemented */; }

int AsyncSSLSocket::sslVerifyCallback(
    int preverifyOk, X509_STORE_CTX* x509Ctx) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::enableByteEvents() { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::enableClientHelloParsing() { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::resetClientHelloParsing(SSL* ssl) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::parseClientAlpns(
    AsyncSSLSocket* sock,
    folly::io::Cursor& cursor,
    uint16_t& extensionDataLength) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::clientHelloParsingCallback(
    int written,
    int /* version */,
    int contentType,
    const void* buf,
    size_t len,
    SSL* ssl,
    void* arg) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::getSSLClientCiphers(
    std::string& clientCiphers, bool convertToString) const { __builtin_trap() /* STUB: not implemented */; }

std::string AsyncSSLSocket::getSSLClientComprMethods() const { __builtin_trap() /* STUB: not implemented */; }

std::string AsyncSSLSocket::getSSLClientExts() const { __builtin_trap() /* STUB: not implemented */; }

std::string AsyncSSLSocket::getSSLClientSigAlgs() const { __builtin_trap() /* STUB: not implemented */; }

std::string AsyncSSLSocket::getSSLClientSupportedVersions() const { __builtin_trap() /* STUB: not implemented */; }

std::string AsyncSSLSocket::getSSLAlertsReceived() const { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::setSSLCertVerificationAlert(std::string alert) { __builtin_trap() /* STUB: not implemented */; }

std::string AsyncSSLSocket::getSSLCertVerificationAlert() const { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::getSSLSharedCiphers(std::string& sharedCiphers) const { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::getSSLServerCiphers(std::string& serverCiphers) const { __builtin_trap() /* STUB: not implemented */; }

const std::vector<std::string>& AsyncSSLSocket::getClientAlpns() const { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::createSSL() { __builtin_trap() /* STUB: not implemented */; }

void AsyncSSLSocket::ensureSSL() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
