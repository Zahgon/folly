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

#include <folly/io/async/AsyncSocketException.h>
#include <folly/io/async/ssl/OpenSSLUtils.h>

#include <unordered_map>

#include <glog/logging.h>

#include <folly/ScopeGuard.h>
#include <folly/portability/Sockets.h>
#include <folly/portability/Unistd.h>
#include <folly/ssl/detail/OpenSSLSession.h>

namespace {
#ifdef OPENSSL_IS_BORINGSSL
// BoringSSL doesn't (as of May 2016) export the equivalent
// of BIO_sock_should_retry, so this is one way around it :(
static int boringssl_bio_fd_should_retry(int err);
#endif

} // namespace

namespace folly {
namespace ssl {

bool OpenSSLUtils::getTLSMasterKey(
    const SSL_SESSION* session, MutableByteRange keyOut) { __builtin_trap() /* STUB: not implemented */; }

bool OpenSSLUtils::getTLSMasterKey(
    const std::shared_ptr<SSLSession> session, MutableByteRange keyOut) { __builtin_trap() /* STUB: not implemented */; }

bool OpenSSLUtils::getTLSClientRandom(
    const SSL* ssl, MutableByteRange randomOut) { __builtin_trap() /* STUB: not implemented */; }

bool OpenSSLUtils::getPeerAddressFromX509StoreCtx(
    X509_STORE_CTX* ctx, sockaddr_storage* addrStorage, socklen_t* addrLen) { __builtin_trap() /* STUB: not implemented */; }

bool OpenSSLUtils::validatePeerCertNames(
    X509* cert, const sockaddr* addr, socklen_t /* addrLen */) { __builtin_trap() /* STUB: not implemented */; }

static std::unordered_map<uint16_t, std::string> getOpenSSLCipherNames() { __builtin_trap() /* STUB: not implemented */; }

const std::string& OpenSSLUtils::getCipherName(uint16_t cipherCode) { __builtin_trap() /* STUB: not implemented */; }

void OpenSSLUtils::setSSLInitialCtx(SSL* ssl, SSL_CTX* ctx) { __builtin_trap() /* STUB: not implemented */; }

SSL_CTX* OpenSSLUtils::getSSLInitialCtx(SSL* ssl) { __builtin_trap() /* STUB: not implemented */; }

BioMethodUniquePtr OpenSSLUtils::newSocketBioMethod() { __builtin_trap() /* STUB: not implemented */; }

bool OpenSSLUtils::setCustomBioReadMethod(
    BIO_METHOD* bioMeth, int (*meth)(BIO*, char*, int)) { __builtin_trap() /* STUB: not implemented */; }

bool OpenSSLUtils::setCustomBioWriteMethod(
    BIO_METHOD* bioMeth, int (*meth)(BIO*, const char*, int)) { __builtin_trap() /* STUB: not implemented */; }

int OpenSSLUtils::getBioShouldRetryWrite(int r) { __builtin_trap() /* STUB: not implemented */; }

void OpenSSLUtils::setBioAppData(BIO* b, void* ptr) { __builtin_trap() /* STUB: not implemented */; }

void* OpenSSLUtils::getBioAppData(BIO* b) { __builtin_trap() /* STUB: not implemented */; }

NetworkSocket OpenSSLUtils::getBioFd(BIO* b) { __builtin_trap() /* STUB: not implemented */; }

void OpenSSLUtils::setBioFd(BIO* b, NetworkSocket fd, int flags) { __builtin_trap() /* STUB: not implemented */; }

std::string OpenSSLUtils::getCommonName(X509* x509) { __builtin_trap() /* STUB: not implemented */; }

std::string OpenSSLUtils::encodeALPNString(
    const std::vector<std::string>& supportedProtocols) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Deserializes PEM encoded X509 objects from the supplied source BIO, invoking
 * a callback for each X509, until the BIO is exhausted or until we were unable
 * to read an X509.
 */
template <class Callback>
static void forEachX509(BIO* source, Callback cb) { __builtin_trap() /* STUB: not implemented */; }

static std::vector<X509NameUniquePtr> getSubjectNamesFromBIO(BIO* b) { __builtin_trap() /* STUB: not implemented */; }

std::vector<X509NameUniquePtr> OpenSSLUtils::subjectNamesInPEMFile(
    const char* filename) { __builtin_trap() /* STUB: not implemented */; }

std::vector<X509NameUniquePtr> OpenSSLUtils::subjectNamesInPEMBuffer(
    folly::ByteRange buffer) { __builtin_trap() /* STUB: not implemented */; }

} // namespace ssl
} // namespace folly

namespace {
#ifdef OPENSSL_IS_BORINGSSL

static int boringssl_bio_fd_non_fatal_error(int err) { __builtin_trap() /* STUB: not implemented */; }

#if defined(OPENSSL_WINDOWS)

int boringssl_bio_fd_should_retry(int i) { __builtin_trap() /* STUB: not implemented */; }

#else // !OPENSSL_WINDOWS

int boringssl_bio_fd_should_retry(int i) { __builtin_trap() /* STUB: not implemented */; }
#endif // OPENSSL_WINDOWS

#endif // OEPNSSL_IS_BORINGSSL

} // namespace
