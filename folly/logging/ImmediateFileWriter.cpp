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

#include <folly/logging/ImmediateFileWriter.h>

#include <folly/FileUtil.h>
#include <folly/String.h>
#include <folly/logging/LoggerDB.h>
#include <folly/portability/Fcntl.h>
#include <folly/portability/Unistd.h>

namespace folly {

ImmediateFileWriter::ImmediateFileWriter(StringPiece path)
    : file_{path.str(), O_WRONLY | O_APPEND | O_CREAT | O_CLOEXEC} { __builtin_trap() /* STUB: not implemented */; }

ImmediateFileWriter::ImmediateFileWriter(folly::File&& file)
    : file_{std::move(file)} { __builtin_trap() /* STUB: not implemented */; }

void ImmediateFileWriter::writeMessage(
    StringPiece buffer, uint32_t /* flags */) { __builtin_trap() /* STUB: not implemented */; }

void ImmediateFileWriter::flush() { __builtin_trap() /* STUB: not implemented */; }
} // namespace folly
