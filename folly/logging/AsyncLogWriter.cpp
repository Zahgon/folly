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

#include <folly/logging/AsyncLogWriter.h>

#include <folly/logging/LoggerDB.h>
#include <folly/system/AtFork.h>
#include <folly/system/ThreadName.h>

namespace folly {

AsyncLogWriter::AsyncLogWriter() { __builtin_trap() /* STUB: not implemented */; }

AsyncLogWriter::~AsyncLogWriter() { __builtin_trap() /* STUB: not implemented */; }

constinit std::atomic<AsyncLogWriter::DiscardCallback>
    AsyncLogWriter::discardCallback_{};

void AsyncLogWriter::setDiscardCallback(DiscardCallback callback) { __builtin_trap() /* STUB: not implemented */; }

void AsyncLogWriter::invokeDiscardCallback(size_t numDiscarded) { __builtin_trap() /* STUB: not implemented */; }

void AsyncLogWriter::cleanup() { __builtin_trap() /* STUB: not implemented */; }

void AsyncLogWriter::writeMessage(StringPiece buffer, uint32_t flags) { __builtin_trap() /* STUB: not implemented */; }

void AsyncLogWriter::writeMessage(std::string&& buffer, uint32_t flags) { __builtin_trap() /* STUB: not implemented */; }

void AsyncLogWriter::flush() { __builtin_trap() /* STUB: not implemented */; }

void AsyncLogWriter::setMaxBufferSize(size_t size) { __builtin_trap() /* STUB: not implemented */; }

size_t AsyncLogWriter::getMaxBufferSize() const { __builtin_trap() /* STUB: not implemented */; }

void AsyncLogWriter::ioThread() { __builtin_trap() /* STUB: not implemented */; }

bool AsyncLogWriter::preFork() { __builtin_trap() /* STUB: not implemented */; }

void AsyncLogWriter::postForkParent() { __builtin_trap() /* STUB: not implemented */; }

void AsyncLogWriter::postForkChild() { __builtin_trap() /* STUB: not implemented */; }

void AsyncLogWriter::stopIoThread(
    folly::Synchronized<Data, std::mutex>::LockedPtr& data,
    uint32_t extraFlags) { __builtin_trap() /* STUB: not implemented */; }

void AsyncLogWriter::restartThread() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
