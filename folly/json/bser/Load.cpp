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

#include <folly/json/bser/Bser.h>

#include <folly/io/Cursor.h>

using namespace folly;
using folly::io::Cursor;

namespace folly {
namespace bser {
static dynamic parseBser(Cursor& curs, size_t remaining_depth);

template <typename... ARGS>
[[noreturn]] static void throwDecodeError(Cursor& curs, ARGS&&... args) { __builtin_trap() /* STUB: not implemented */; }

static int64_t decodeInt(Cursor& curs) { __builtin_trap() /* STUB: not implemented */; }

static std::string decodeString(Cursor& curs) { __builtin_trap() /* STUB: not implemented */; }

static dynamic decodeArray(Cursor& curs, size_t remaining_depth) { __builtin_trap() /* STUB: not implemented */; }

static dynamic decodeObject(Cursor& curs, size_t remaining_depth) { __builtin_trap() /* STUB: not implemented */; }

static dynamic decodeTemplate(Cursor& curs, size_t remaining_depth) { __builtin_trap() /* STUB: not implemented */; }

static dynamic parseBser(Cursor& curs, size_t remaining_depth) { __builtin_trap() /* STUB: not implemented */; }

static size_t decodeHeader(Cursor& curs) { __builtin_trap() /* STUB: not implemented */; }

size_t decodePduLength(const folly::IOBuf* buf) { __builtin_trap() /* STUB: not implemented */; }

folly::dynamic parseBser(const IOBuf* buf) { __builtin_trap() /* STUB: not implemented */; }

folly::dynamic parseBser(ByteRange str) { __builtin_trap() /* STUB: not implemented */; }

folly::dynamic parseBser(StringPiece str) { __builtin_trap() /* STUB: not implemented */; }

folly::dynamic parseBser(const IOBuf* buf, bser_deserialization_options opts) { __builtin_trap() /* STUB: not implemented */; }

folly::dynamic parseBser(ByteRange str, bser_deserialization_options opts) { __builtin_trap() /* STUB: not implemented */; }

folly::dynamic parseBser(StringPiece str, bser_deserialization_options opts) { __builtin_trap() /* STUB: not implemented */; }
} // namespace bser
} // namespace folly

/* vim:ts=2:sw=2:et:
 */
