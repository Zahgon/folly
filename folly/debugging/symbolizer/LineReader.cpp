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

#include <folly/debugging/symbolizer/LineReader.h>

#include <cstring>

#include <folly/FileUtil.h>

namespace folly {
namespace symbolizer {

LineReader::LineReader(int fd, char* buf, size_t bufSize)
    : fd_(fd),
      buf_(buf),
      bufEnd_(buf_ + bufSize),
      bol_(buf),
      eol_(buf),
      end_(buf),
      state_(kReading) { __builtin_trap() /* STUB: not implemented */; }

LineReader::State LineReader::readLine(StringPiece& line) { __builtin_trap() /* STUB: not implemented */; }
} // namespace symbolizer
} // namespace folly
