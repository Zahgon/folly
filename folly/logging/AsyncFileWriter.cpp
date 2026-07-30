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

#include <folly/logging/AsyncFileWriter.h>

#include <folly/Exception.h>
#include <folly/FileUtil.h>
#include <folly/logging/LoggerDB.h>

namespace folly {

AsyncFileWriter::AsyncFileWriter(StringPiece path)
    : AsyncFileWriter{
          File{path.str(), O_WRONLY | O_APPEND | O_CREAT | O_CLOEXEC}} { __builtin_trap() /* STUB: not implemented */; }

AsyncFileWriter::AsyncFileWriter(folly::File&& file) : file_{std::move(file)} { __builtin_trap() /* STUB: not implemented */; }

AsyncFileWriter::~AsyncFileWriter() { __builtin_trap() /* STUB: not implemented */; }

bool AsyncFileWriter::ttyOutput() const { __builtin_trap() /* STUB: not implemented */; }

void AsyncFileWriter::writeToFile(
    const std::vector<std::string>& ioQueue, size_t numDiscarded) { __builtin_trap() /* STUB: not implemented */; }

void AsyncFileWriter::performIO(
    const std::vector<std::string>& ioQueue, size_t numDiscarded) { __builtin_trap() /* STUB: not implemented */; }

std::string AsyncFileWriter::getNumDiscardedMsg(size_t numDiscarded) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
