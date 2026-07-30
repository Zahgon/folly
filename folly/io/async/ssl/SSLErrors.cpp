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

#include <folly/io/async/ssl/SSLErrors.h>

#include <folly/Range.h>
#include <folly/portability/OpenSSL.h>

using namespace folly;

namespace {

std::string decodeOpenSSLError(
    int sslError, unsigned long errError, int sslOperationReturnValue) { __builtin_trap() /* STUB: not implemented */; }

StringPiece getSSLErrorString(SSLError error) { __builtin_trap() /* STUB: not implemented */; }

AsyncSocketException::AsyncSocketExceptionType exTypefromSSLErrInfo(
    int sslErr, unsigned long errError, int sslOperationReturnValue) { __builtin_trap() /* STUB: not implemented */; }

AsyncSocketException::AsyncSocketExceptionType exTypefromSSLErr(SSLError err) { __builtin_trap() /* STUB: not implemented */; }
} // namespace

namespace folly {

SSLException::SSLException(
    int sslErr,
    unsigned long errError,
    int sslOperationReturnValue,
    int errno_copy)
    : AsyncSocketException(
          exTypefromSSLErrInfo(sslErr, errError, sslOperationReturnValue),
          decodeOpenSSLError(sslErr, errError, sslOperationReturnValue),
          sslErr == SSL_ERROR_SYSCALL ? errno_copy : 0) { __builtin_trap() /* STUB: not implemented */; }

SSLException::SSLException(SSLError error)
    : AsyncSocketException(
          exTypefromSSLErr(error), getSSLErrorString(error).str(), 0),
      sslError(error),
      sslInternalErrorCode(0) { __builtin_trap() /* STUB: not implemented */; }
} // namespace folly
