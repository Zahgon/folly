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

#include <folly/ssl/SSLSessionManager.h>

#include <folly/Overload.h>
#include <folly/portability/OpenSSL.h>
#include <folly/ssl/OpenSSLPtrTypes.h>
#include <folly/ssl/detail/OpenSSLSession.h>

using folly::ssl::SSLSessionUniquePtr;
using folly::ssl::detail::OpenSSLSession;
using std::shared_ptr;

namespace {

int getSSLExDataIndex() { __builtin_trap() /* STUB: not implemented */; }

} // namespace

namespace folly {
namespace ssl {

SSLSessionManager::SSLSessionManager() { __builtin_trap() /* STUB: not implemented */; }

void SSLSessionManager::setSession(shared_ptr<SSLSession> session) { __builtin_trap() /* STUB: not implemented */; }

void SSLSessionManager::setRawSession(SSLSessionUniquePtr session) { __builtin_trap() /* STUB: not implemented */; }

SSLSessionUniquePtr SSLSessionManager::getRawSession() const { __builtin_trap() /* STUB: not implemented */; }

shared_ptr<SSLSession> SSLSessionManager::getSession() const { __builtin_trap() /* STUB: not implemented */; }

void SSLSessionManager::attachToSSL(SSL* ssl) { __builtin_trap() /* STUB: not implemented */; }

SSLSessionManager* SSLSessionManager::getFromSSL(const SSL* ssl) { __builtin_trap() /* STUB: not implemented */; }

void SSLSessionManager::onNewSession(SSLSessionUniquePtr session) { __builtin_trap() /* STUB: not implemented */; }

} // namespace ssl
} // namespace folly
