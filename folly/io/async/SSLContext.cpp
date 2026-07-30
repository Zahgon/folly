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

#include <folly/io/async/SSLContext.h>

#include <folly/Format.h>
#include <folly/Memory.h>
#include <folly/Random.h>
#include <folly/SharedMutex.h>
#include <folly/ssl/OpenSSLTicketHandler.h>
#include <folly/ssl/PasswordCollector.h>
#include <folly/ssl/SSLSessionManager.h>

// ---------------------------------------------------------------------
// SSLContext implementation
// ---------------------------------------------------------------------
namespace folly {

namespace {

int getExDataIndex() { __builtin_trap() /* STUB: not implemented */; }

/**
 * Configure the given SSL context to use the given version.
 */
void configureProtocolVersion(SSL_CTX* ctx, SSLContext::SSLVersion version) { __builtin_trap() /* STUB: not implemented */; }

static int dispatchTicketCrypto(
    SSL* ssl,
    unsigned char* keyName,
    unsigned char* iv,
    EVP_CIPHER_CTX* cipherCtx,
    HMAC_CTX* hmacCtx,
    int encrypt) { __builtin_trap() /* STUB: not implemented */; }
} // namespace

//
// For OpenSSL portability API

// SSLContext implementation
SSLContext::SSLContext(SSLVersion version) { __builtin_trap() /* STUB: not implemented */; }

SSLContext::~SSLContext() { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::ciphers(const std::string& ciphers) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::setClientECCurvesList(
    const std::vector<std::string>& ecCurves) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::setSupportedGroups(const std::vector<std::string>& groups) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::setServerECCurve(const std::string& curveName) { __builtin_trap() /* STUB: not implemented */; }

SSLContext::SSLContext(SSL_CTX* ctx) : ctx_(ctx) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::setX509VerifyParam(
    const ssl::X509VerifyParam& x509VerifyParam) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::setCiphersOrThrow(const std::string& ciphers) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::setSigAlgsOrThrow(const std::string& sigalgs) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::setVerificationOption(
    const SSLContext::SSLVerifyPeerEnum& verifyPeer) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::setVerificationOption(
    const SSLContext::VerifyClientCertificate& verifyClient) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::setVerificationOption(
    const SSLContext::VerifyServerCertificate& verifyServer) { __builtin_trap() /* STUB: not implemented */; }

int SSLContext::getVerificationMode(
    const SSLContext::VerifyClientCertificate& verifyClient) { __builtin_trap() /* STUB: not implemented */; }

int SSLContext::getVerificationMode(
    const SSLContext::VerifyServerCertificate& verifyServer) { __builtin_trap() /* STUB: not implemented */; }

int SSLContext::getVerificationMode(
    const SSLContext::SSLVerifyPeerEnum& verifyPeer) { __builtin_trap() /* STUB: not implemented */; }

int SSLContext::getVerificationMode() const { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::authenticate(
    bool checkPeerCert, bool checkPeerName, const std::string& peerName) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::loadCertificate(const char* path, const char* format) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::loadCertificateFromBufferPEM(folly::StringPiece cert) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::loadPrivateKey(const char* path, const char* format) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::loadPrivateKeyFromBufferPEM(folly::StringPiece pkey) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::loadCertKeyPairFromBufferPEM(
    folly::StringPiece cert, folly::StringPiece pkey) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::loadCertKeyPairFromFiles(
    const char* certPath,
    const char* keyPath,
    const char* certFormat,
    const char* keyFormat) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::setCertChainKeyPair(
    std::vector<ssl::X509UniquePtr>&& certChain, ssl::EvpPkeyUniquePtr&& key) { __builtin_trap() /* STUB: not implemented */; }

bool SSLContext::isCertKeyPairValid() const { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::loadTrustedCertificates(const char* path) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::loadTrustedCertificates(X509_STORE* store) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::setSupportedClientCertificateAuthorityNames(
    std::vector<ssl::X509NameUniquePtr> names) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::passwordCollector(
    std::shared_ptr<ssl::PasswordCollector> collector) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::setServerNameCallback(const ServerNameCallback& cb) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::addClientHelloCallback(const ClientHelloCallback& cb) { __builtin_trap() /* STUB: not implemented */; }

int SSLContext::baseServerNameOpenSSLCallback(SSL* ssl, int* al, void* data) { __builtin_trap() /* STUB: not implemented */; }

int SSLContext::alpnSelectCallback(
    SSL* /* ssl */,
    const unsigned char** out,
    unsigned char* outlen,
    const unsigned char* in,
    unsigned int inlen,
    void* data) { __builtin_trap() /* STUB: not implemented */; }

std::string SSLContext::getAdvertisedNextProtocols() const { __builtin_trap() /* STUB: not implemented */; }

bool SSLContext::setAdvertisedNextProtocols(
    const std::list<std::string>& protocols) { __builtin_trap() /* STUB: not implemented */; }

bool SSLContext::setRandomizedAdvertisedNextProtocols(
    const std::list<NextProtocolsItem>& items) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::deleteNextProtocolsStrings() { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::unsetNextProtocols() { __builtin_trap() /* STUB: not implemented */; }

size_t SSLContext::pickNextProtocols() { __builtin_trap() /* STUB: not implemented */; }

SSL* SSLContext::createSSL() const { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::setSessionCacheContext(const std::string& context) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Match a name with a pattern. The pattern may include wildcard. A single
 * wildcard "*" can match up to one component in the domain name.
 *
 * @param  host    Host name, typically the name of the remote host
 * @param  pattern Name retrieved from certificate
 * @param  size    Size of "pattern"
 * @return True, if "host" matches "pattern". False otherwise.
 */
bool SSLContext::matchName(const char* host, const char* pattern, int size) { __builtin_trap() /* STUB: not implemented */; }

int SSLContext::passwordCallback(char* password, int size, int, void* data) { __builtin_trap() /* STUB: not implemented */; }

#if defined(SSL_MODE_HANDSHAKE_CUTTHROUGH)
void SSLContext::enableFalseStart() { __builtin_trap() /* STUB: not implemented */; }
#endif

void SSLContext::setOptions(long options) { __builtin_trap() /* STUB: not implemented */; }

std::string SSLContext::getErrors(int errnoCopy) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::disableTLS13() { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::setupCtx(SSL_CTX* ctx) { __builtin_trap() /* STUB: not implemented */; }

SSLContext* SSLContext::getFromSSLCtx(const SSL_CTX* ctx) { __builtin_trap() /* STUB: not implemented */; }

int SSLContext::newSessionCallback(SSL* ssl, SSL_SESSION* session) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::setSessionLifecycleCallbacks(
    std::unique_ptr<SessionLifecycleCallbacks> cb) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::setCiphersuitesOrThrow(const std::string& ciphersuites) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::setAllowNoDheKex(bool flag) { __builtin_trap() /* STUB: not implemented */; }

void SSLContext::setTicketHandler(
    std::unique_ptr<OpenSSLTicketHandler> handler) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
