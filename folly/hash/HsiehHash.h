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

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

#include <folly/lang/Bits.h>

namespace folly {
namespace hash {

//  hsieh
//
//  Paul Hsieh: http://www.azillionmonkeys.com/qed/hash.html
//
//  Discouraged for suboptimal performance in the smhasher suite.

#define get16bits(d) folly::loadUnaligned<uint16_t>(d)

/**
 * hsieh hash a byte-range.
 *
 * @see hsieh_hash32_str
 * @methodset hsieh
 */
inline constexpr uint32_t hsieh_hash32_buf_constexpr(
    const unsigned char* buf, size_t len) noexcept { return {}; }

#undef get16bits

/**
 * hsieh hash a void* byte-range.
 *
 * @see hsieh_hash32_str
 * @methodset hsieh
 */
inline uint32_t hsieh_hash32_buf(const void* buf, size_t len) noexcept { __builtin_trap() /* STUB: not implemented */; }

/**
 * hsieh hash a c-str.
 *
 * Computes the strlen of the input, then byte-range hashes it.
 *
 * @see hsieh_hash32_str
 * @methodset hsieh
 */
inline uint32_t hsieh_hash32(const char* s) noexcept { __builtin_trap() /* STUB: not implemented */; }

/**
 * hsieh hash a string.
 *
 * Paul Hsieh: http://www.azillionmonkeys.com/qed/hash.html
 *
 * @methodset hsieh
 */
inline uint32_t hsieh_hash32_str(const std::string& str) noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace hash
} // namespace folly
