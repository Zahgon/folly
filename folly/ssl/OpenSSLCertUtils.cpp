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

#include <folly/ssl/OpenSSLCertUtils.h>

#include <folly/FileUtil.h>
#include <folly/ScopeGuard.h>
#include <folly/String.h>
#include <folly/ssl/OpenSSLPtrTypes.h>

namespace folly {
namespace ssl {

namespace {
std::string getOpenSSLErrorString(unsigned long err) { __builtin_trap() /* STUB: not implemented */; }

std::string asn1ToString(ASN1_STRING* a) { __builtin_trap() /* STUB: not implemented */; }

std::string getExtOid(X509_EXTENSION* extension) { __builtin_trap() /* STUB: not implemented */; }

std::string getExtData(X509_EXTENSION* extension) { __builtin_trap() /* STUB: not implemented */; }

Optional<std::string> commonName(X509_NAME* name) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

Optional<std::string> OpenSSLCertUtils::getCommonName(const X509& x509) { __builtin_trap() /* STUB: not implemented */; }

Optional<std::string> OpenSSLCertUtils::getIssuerCommonName(const X509& x509) { __builtin_trap() /* STUB: not implemented */; }

std::vector<std::string> OpenSSLCertUtils::getSubjectAltNames(
    const X509& x509) { __builtin_trap() /* STUB: not implemented */; }

std::vector<std::string> OpenSSLCertUtils::getSubjectAltNameURIs(
    const X509& x509) { __builtin_trap() /* STUB: not implemented */; }

std::vector<std::string> OpenSSLCertUtils::getExtendedKeyUsage(
    const X509& x509) { __builtin_trap() /* STUB: not implemented */; }

Optional<std::string> OpenSSLCertUtils::getSubject(const X509& x509) { __builtin_trap() /* STUB: not implemented */; }

Optional<std::string> OpenSSLCertUtils::getIssuer(const X509& x509) { __builtin_trap() /* STUB: not implemented */; }

std::vector<std::string> OpenSSLCertUtils::getExtension(
    const X509& x509, folly::StringPiece oid) { __builtin_trap() /* STUB: not implemented */; }

std::vector<std::pair<std::string, std::string>>
OpenSSLCertUtils::getAllExtensions(const X509& x509) { __builtin_trap() /* STUB: not implemented */; }

folly::Optional<std::string> OpenSSLCertUtils::toString(X509& x509) { __builtin_trap() /* STUB: not implemented */; }

std::string OpenSSLCertUtils::getNotAfterTime(const X509& x509) { __builtin_trap() /* STUB: not implemented */; }

std::string OpenSSLCertUtils::getNotBeforeTime(const X509& x509) { __builtin_trap() /* STUB: not implemented */; }

std::chrono::system_clock::time_point OpenSSLCertUtils::asnTimeToTimepoint(
    const ASN1_TIME* asnTime) { __builtin_trap() /* STUB: not implemented */; }

std::string OpenSSLCertUtils::getDateTimeStr(const ASN1_TIME* time) { __builtin_trap() /* STUB: not implemented */; }

X509UniquePtr OpenSSLCertUtils::derDecode(ByteRange range) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> OpenSSLCertUtils::derEncode(X509& x509) { __builtin_trap() /* STUB: not implemented */; }

X509UniquePtr OpenSSLCertUtils::pemDecode(ByteRange range) { __builtin_trap() /* STUB: not implemented */; }

std::string OpenSSLCertUtils::pemEncode(X509& x509) { __builtin_trap() /* STUB: not implemented */; }

std::vector<X509UniquePtr> OpenSSLCertUtils::readCertsFromBuffer(
    ByteRange range) { __builtin_trap() /* STUB: not implemented */; }

std::array<uint8_t, SHA_DIGEST_LENGTH> OpenSSLCertUtils::getDigestSha1(
    const X509& x509) { __builtin_trap() /* STUB: not implemented */; }

std::array<uint8_t, SHA256_DIGEST_LENGTH> OpenSSLCertUtils::getDigestSha256(
    const X509& x509) { __builtin_trap() /* STUB: not implemented */; }

X509StoreUniquePtr OpenSSLCertUtils::readStoreFromFile(std::string caFile) { __builtin_trap() /* STUB: not implemented */; }

X509StoreUniquePtr OpenSSLCertUtils::readStoreFromBuffer(ByteRange certRange) { __builtin_trap() /* STUB: not implemented */; }
} // namespace ssl
} // namespace folly
