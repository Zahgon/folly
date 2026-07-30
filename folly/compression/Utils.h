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

#pragma once

#include <type_traits>

#include <folly/compression/Compression.h>
#include <folly/io/Cursor.h>
#include <folly/io/IOBuf.h>
#include <folly/lang/Bits.h>

/**
 * Helper functions for compression codecs.
 */
namespace folly {
namespace compression {
namespace detail {

/**
 * Reads sizeof(T) bytes, and returns false if not enough bytes are available.
 * Returns true if the first n bytes are equal to prefix when interpreted as
 * a little endian T.
 */
template <typename T>
typename std::enable_if<std::is_unsigned<T>::value, bool>::type
dataStartsWithLE(const IOBuf* data, T prefix, uint64_t n = sizeof(T)) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
typename std::enable_if<std::is_arithmetic<T>::value, std::string>::type
prefixToStringLE(T prefix, uint64_t n = sizeof(T)) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Calls @p streamFn in a loop, and guarantees that @p streamFn is never called
 * with `input.size() > chunkSize` or `output.size() > chunkSize`. It behaves
 * as-if streamFn(input, output, flushOp) was called.
 *
 * This function relies only on the rules defined by
 * StreamCodec::compressStream() and StreamCodec::uncompressStream() for
 * correctness.
 */
template <typename StreamFn>
bool chunkedStream(
    size_t chunkSize,
    ByteRange& input,
    MutableByteRange& output,
    StreamCodec::FlushOp flushOp,
    StreamFn&& streamFn) { __builtin_trap() /* STUB: not implemented */; }

// Some codecs use uint32_t for sizes so we need to limit the chunk size to 4GB.
// Rather than allow 4GB inputs / outputs, which nearly never happens, limit to
// 4MB, so we don't have complex logic that almost never runs.
constexpr size_t kDefaultChunkSizeFor32BitSizes = size_t(4) << 20;

} // namespace detail
} // namespace compression
} // namespace folly
