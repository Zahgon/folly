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
#include <cstring>
#include <string>
#include <string_view>

#include <folly/Portability.h>
#include <folly/memory/UninitializedMemoryHacks.h>

#if FOLLY_X64
#include <immintrin.h>
#endif

namespace folly {

enum class [[nodiscard]] UuidParseCode : unsigned char {
  SUCCESS,
  WRONG_LENGTH,
  INVALID_CHAR,
};

namespace detail {
template <auto buffer_to_buffer_func>
FOLLY_ALWAYS_INLINE UuidParseCode
uuid_parse_generic(std::string& out, std::string_view s) { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_X64 && defined(__AVX2__)

// given a register full of hexadecimal digits (0-9, a-f, A-F),
// compute a register where within each 16-byte lane, the first 8 bytes
// have the values of the parsed 2-digit spans in the input.
//
// clang-format off
// example:
// in =  [790455cb98134298][87ec9ede1dc38e10] (ascii string starting with "7904")
// out = [0x79, 0x04, 0x55, 0xcb, 0x98, 0x13, 0x42, 0x98, _, _, _, _, _, _, _, _]
//       [0x87, 0xec, 0x9e, 0xde, 0x1d, 0xc3, 0x8e, 0x10, _, _, _, _, _, _, _, _]
// where each '_' represents some arbitrary value
// clang-format on
FOLLY_ALWAYS_INLINE __m256i
uuid_parse_parse_hex_without_validation_avx2(const __m256i in) { __builtin_trap() /* STUB: not implemented */; }

// returns a bitmask of which input lanes were actually hex digits
FOLLY_ALWAYS_INLINE unsigned int uuid_parse_validate_hex_avx2(
    const __m256i in) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE UuidParseCode
uuid_parse_buffer_to_buffer_avx2(char* out, const char* s) { __builtin_trap() /* STUB: not implemented */; }

inline UuidParseCode uuid_parse_avx2(std::string& out, std::string_view s) { __builtin_trap() /* STUB: not implemented */; }

#endif // FOLLY_X64 && defined(__AVX2__)

#if FOLLY_X64 && defined(__SSSE3__)

FOLLY_ALWAYS_INLINE __m128i
uuid_parse_parse_hex_without_validation_ssse3(const __m128i in) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE unsigned int uuid_parse_validate_hex_ssse3(
    const __m128i in) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE UuidParseCode
uuid_parse_buffer_to_buffer_ssse3(char* out, const char* s) { __builtin_trap() /* STUB: not implemented */; }

inline UuidParseCode uuid_parse_ssse3(std::string& out, std::string_view s) { __builtin_trap() /* STUB: not implemented */; }

#endif // FOLLY_X64 && defined(__SSSE3__)

// NOTE: add NEON or SVE?

// scalar fallback
constexpr std::array<std::uint8_t, 256> generateValueTable() { return {}; }
inline constexpr std::array<std::uint8_t, 256> value_table =
    generateValueTable();
static_assert(
    value_table[0] == 16, "value_table must be initialized at compile time");

FOLLY_ALWAYS_INLINE UuidParseCode
uuid_parse_buffer_to_buffer_scalar(char* out, const char* s) { __builtin_trap() /* STUB: not implemented */; }

inline UuidParseCode uuid_parse_scalar(std::string& out, std::string_view s) { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail

FOLLY_ALWAYS_INLINE UuidParseCode
uuid_parse_buffer_to_buffer(char* out, const char* s) { __builtin_trap() /* STUB: not implemented */; }

// reads 36 bytes from s and writes 16 bytes to out
inline UuidParseCode uuid_parse(std::uint8_t* out, const char* s) { __builtin_trap() /* STUB: not implemented */; }

// checks that s is 36 bytes long and overwrites s with 16 bytes
inline UuidParseCode uuid_parse(std::string& out, std::string_view s) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
