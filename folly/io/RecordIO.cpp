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

#include <folly/io/RecordIO.h>

#include <folly/Exception.h>
#include <folly/FileUtil.h>
#include <folly/Memory.h>
#include <folly/String.h>
#include <folly/portability/Unistd.h>

namespace folly {

using namespace recordio_helpers;

RecordIOWriter::RecordIOWriter(File file, uint32_t fileId)
    : file_(std::move(file)),
      fileId_(fileId),
      writeLock_(file_, std::defer_lock),
      filePos_(0) { __builtin_trap() /* STUB: not implemented */; }

void RecordIOWriter::write(std::unique_ptr<IOBuf> buf) { __builtin_trap() /* STUB: not implemented */; }

RecordIOReader::RecordIOReader(File file, uint32_t fileId)
    : map_(std::move(file)), fileId_(fileId) { __builtin_trap() /* STUB: not implemented */; }

RecordIOReader::Iterator::Iterator(ByteRange range, uint32_t fileId, off_t pos)
    : range_(range), fileId_(fileId), recordAndPos_(ByteRange(), 0) { __builtin_trap() /* STUB: not implemented */; }

void RecordIOReader::Iterator::advanceToValid() { __builtin_trap() /* STUB: not implemented */; }

namespace recordio_helpers {

using recordio_detail::Header;

namespace {

constexpr uint32_t kHashSeed = 0xdeadbeef; // for mcurtiss

uint32_t headerHash(const Header& header) { __builtin_trap() /* STUB: not implemented */; }

std::pair<size_t, std::size_t> dataLengthAndHash(const IOBuf* buf) { __builtin_trap() /* STUB: not implemented */; }

std::size_t dataHash(ByteRange range) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

size_t prependHeader(std::unique_ptr<IOBuf>& buf, uint32_t fileId) { __builtin_trap() /* STUB: not implemented */; }

bool validateRecordHeader(ByteRange range, uint32_t fileId) { __builtin_trap() /* STUB: not implemented */; }

RecordInfo validateRecordData(ByteRange range) { __builtin_trap() /* STUB: not implemented */; }

RecordInfo validateRecord(ByteRange range, uint32_t fileId) { __builtin_trap() /* STUB: not implemented */; }

RecordInfo findRecord(
    ByteRange searchRange, ByteRange wholeRange, uint32_t fileId) { __builtin_trap() /* STUB: not implemented */; }

} // namespace recordio_helpers

} // namespace folly
