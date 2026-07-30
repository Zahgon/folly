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

#include <folly/io/async/AsyncPipe.h>

#include <folly/FileUtil.h>
#include <folly/detail/FileUtilDetail.h>
#include <folly/io/async/AsyncSocketException.h>

using std::string;
using std::unique_ptr;

namespace folly {

AsyncPipeReader::~AsyncPipeReader() { __builtin_trap() /* STUB: not implemented */; }

void AsyncPipeReader::failRead(const AsyncSocketException& ex) { __builtin_trap() /* STUB: not implemented */; }

void AsyncPipeReader::close() { __builtin_trap() /* STUB: not implemented */; }

#ifdef _WIN32
static int recv_internal(NetworkSocket s, void* buf, size_t count) { __builtin_trap() /* STUB: not implemented */; }
#endif

void AsyncPipeReader::handlerReady(uint16_t events) noexcept { __builtin_trap() /* STUB: not implemented */; }

void AsyncPipeWriter::write(
    unique_ptr<folly::IOBuf> buf, AsyncWriter::WriteCallback* callback) { __builtin_trap() /* STUB: not implemented */; }

void AsyncPipeWriter::writeChain(
    folly::AsyncWriter::WriteCallback* callback,
    std::unique_ptr<folly::IOBuf>&& buf,
    WriteFlags) { __builtin_trap() /* STUB: not implemented */; }

void AsyncPipeWriter::closeOnEmpty() { __builtin_trap() /* STUB: not implemented */; }

void AsyncPipeWriter::closeNow() { __builtin_trap() /* STUB: not implemented */; }

void AsyncPipeWriter::failAllWrites(const AsyncSocketException& ex) { __builtin_trap() /* STUB: not implemented */; }

void AsyncPipeWriter::handlerReady(uint16_t events) noexcept { __builtin_trap() /* STUB: not implemented */; }

#ifdef _WIN32
static int send_internal(NetworkSocket s, const void* buf, size_t count) { __builtin_trap() /* STUB: not implemented */; }
#endif

void AsyncPipeWriter::handleWrite() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
