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

#include <array>
#include <cstdint>

namespace folly::detail::base64_detail::constants {

// Scalar --------------------------------------=

constexpr char kBase64Charset[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

constexpr char kBase64URLCharset[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";

// Special value that we can or with any valid value and that
// way keep track if we had encountered an error or not.
constexpr char kDecodeErrorMarker = char(0xff);

constexpr char base64DecodeRule(char x) { return {}; }

constexpr char base64URLDecodeRule(char x) { return {}; }

constexpr std::uint8_t base64PHPStrictDecodeSkipRule(char x) { return {}; }

template <typename DecodeChar>
constexpr auto buildDecodeTable(DecodeChar decodeChar) { return {}; }

constexpr auto buildBase64PHPStrictDecodeSkipTable() { return {}; }

constexpr std::array<char, 256> kBase64DecodeTable =
    buildDecodeTable(base64DecodeRule);
constexpr std::array<char, 256> kBase64URLDecodeTable =
    buildDecodeTable(base64URLDecodeRule);
constexpr std::array<std::uint8_t, 256> kBase64PHPStrictDecodeSkipTable =
    buildBase64PHPStrictDecodeSkipTable();

} // namespace folly::detail::base64_detail::constants
