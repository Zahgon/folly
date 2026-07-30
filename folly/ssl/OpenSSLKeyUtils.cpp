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

#include <folly/ssl/OpenSSLKeyUtils.h>

#include <folly/portability/OpenSSL.h>
#include <folly/ssl/PasswordCollector.h>

namespace {
folly::ssl::BioUniquePtr toBio(folly::ByteRange range) { __builtin_trap() /* STUB: not implemented */; }

int passwordCallback(char* password, int size, int, void* data) { __builtin_trap() /* STUB: not implemented */; }
} // namespace

namespace folly {
namespace ssl {
EvpPkeyUniquePtr OpenSSLKeyUtils::readPrivateKeyFromBuffer(ByteRange range) { __builtin_trap() /* STUB: not implemented */; }

EvpPkeyUniquePtr OpenSSLKeyUtils::readPrivateKeyFromBuffer(
    ByteRange range, StringPiece password) { __builtin_trap() /* STUB: not implemented */; }

EvpPkeyUniquePtr OpenSSLKeyUtils::readPrivateKeyFromBuffer(
    ByteRange range, const PasswordCollector* pwCollector) { __builtin_trap() /* STUB: not implemented */; }

std::string OpenSSLKeyUtils::encodePrivateKeyAsPEM(EVP_PKEY* pkey) { __builtin_trap() /* STUB: not implemented */; }
} // namespace ssl
} // namespace folly
