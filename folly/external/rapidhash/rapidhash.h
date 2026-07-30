/*
 * rapidhash V3 - Very fast, high quality, platform-independent hashing
algorithm.
 *
 * Based on 'wyhash', by Wang Yi <godspeed_china@yeah.net>
 *
 * Copyright (C) 2025 Nicolas De Carli
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 * You can contact the author at:
 *   - rapidhash source repository: https://github.com/Nicoshev/rapidhash
 */

#pragma once

/*
 *  Includes.
 */
#include <stdint.h>
#include <string.h>
#if defined(_MSC_VER)
#include <intrin.h>
#if defined(_M_X64) && !defined(_M_ARM64EC)
#pragma intrinsic(_umul128)
#endif
#endif

#include <folly/CPortability.h>
#include <folly/lang/Bits.h>
#include <folly/portability/Constexpr.h>

namespace folly {
namespace external {
namespace rapidhash_detail {

/*
 *  C++ macros.
 */
#if __cplusplus >= 201402L && !defined(_MSC_VER)
#define FOLLY_EXTERNAL_RAPIDHASH_INLINE_CONSTEXPR FOLLY_ALWAYS_INLINE constexpr
#else
#define FOLLY_EXTERNAL_RAPIDHASH_INLINE_CONSTEXPR FOLLY_ALWAYS_INLINE
#endif

/*
 *  Unrolling macros, changes code definition for main hash function.
 *
 *  FOLLY_EXTERNAL_RAPIDHASH_COMPACT: Legacy variant, each loop process 48 bytes.
 *  FOLLY_EXTERNAL_RAPIDHASH_UNROLLED: Unrolled variant, each loop process 96 bytes.
 *
 *  Most modern CPUs should benefit from having RAPIDHASH_UNROLLED.
 *
 *  These macros do not alter the output hash.
 */
#ifndef FOLLY_EXTERNAL_RAPIDHASH_COMPACT
#define FOLLY_EXTERNAL_RAPIDHASH_UNROLLED
#elif defined(FOLLY_EXTERNAL_RAPIDHASH_UNROLLED)
#error "cannot define FOLLY_EXTERNAL_RAPIDHASH_COMPACT and FOLLY_EXTERNAL_RAPIDHASH_UNROLLED simultaneously."
#endif

/*
 *  Default secret parameters.
 */
 constexpr uint64_t rapidhash_secret[8] = {
    0x2d358dccaa6c78a5ull,
    0x8bb84b93962eacc9ull,
    0x4b33a62ed433d4a3ull,
    0x4d5a2da51de1aa47ull,
    0xa0761d6478bd642full,
    0xe7037ed1a0b428dbull,
    0x90ed1765281c388cull,
    0xaaaaaaaaaaaaaaaaull};

/*
 *  64*64 -> 128bit multiply function.
 *
 *  @param A  Address of 64-bit number.
 *  @param B  Address of 64-bit number.
 *
 *  Calculates 128-bit C = *A * *B.
 *
 */
FOLLY_EXTERNAL_RAPIDHASH_INLINE_CONSTEXPR void rapidhash_mum(uint64_t* A, uint64_t* B)
    noexcept { __builtin_trap() /* STUB: not implemented */; }

/*
 *  Multiply and xor mix function.
 *
 *  @param A  64-bit number.
 *  @param B  64-bit number.
 *
 *  Calculates 128-bit C = A * B.
 *  Returns 64-bit xor between high and low 64 bits of C.
 */
FOLLY_EXTERNAL_RAPIDHASH_INLINE_CONSTEXPR uint64_t
rapidhash_mix(uint64_t A, uint64_t B) noexcept { __builtin_trap() /* STUB: not implemented */; }

/*
 *  Read functions.
 */
FOLLY_EXTERNAL_RAPIDHASH_INLINE_CONSTEXPR uint32_t
rapidhash_read32(const char* p) noexcept { __builtin_trap() /* STUB: not implemented */; }

FOLLY_EXTERNAL_RAPIDHASH_INLINE_CONSTEXPR uint64_t
rapidhash_read64(const char* p) noexcept { __builtin_trap() /* STUB: not implemented */; }

/*
 *  rapidhash main function.
 *
 *  @param p       Buffer to be hashed.
 *  @param len     @key length, in bytes.
 *  @param seed    64-bit seed used to alter the hash result predictably.
 *  @param secret  Triplet of 64-bit secrets used to alter hash result
 * predictably.
 *
 *  Returns a 64-bit hash.
 */
FOLLY_EXTERNAL_RAPIDHASH_INLINE_CONSTEXPR uint64_t rapidhash_internal(
    const char* p, size_t len, uint64_t seed, const uint64_t* secret)
    noexcept { __builtin_trap() /* STUB: not implemented */; }

FOLLY_EXTERNAL_RAPIDHASH_INLINE_CONSTEXPR uint64_t rapidhashMicro_internal(
    const char* p, size_t len, uint64_t seed, const uint64_t* secret)
    noexcept { __builtin_trap() /* STUB: not implemented */; }

FOLLY_EXTERNAL_RAPIDHASH_INLINE_CONSTEXPR uint64_t rapidhashNano_internal(
    const char* p, size_t len, uint64_t seed, const uint64_t* secret)
    noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace rapidhash

/*
 *  rapidhash seeded hash function.
 *
 *  @param key     Buffer to be hashed.
 *  @param len     @key length, in bytes.
 *  @param seed    64-bit seed used to alter the hash result predictably.
 *
 *  Calls rapidhash_internal using provided parameters and default secrets.
 *
 *  Returns a 64-bit hash.
 */
FOLLY_EXTERNAL_RAPIDHASH_INLINE_CONSTEXPR uint64_t rapidhash_with_seed(
    const char* key, size_t len, uint64_t seed) noexcept { __builtin_trap() /* STUB: not implemented */; }

/*
 *  rapidhash general purpose hash function.
 *
 *  @param key     Buffer to be hashed.
 *  @param len     @key length, in bytes.
 *
 *  Calls rapidhash_withSeed using provided parameters and the default seed.
 *
 *  Returns a 64-bit hash.
 */
FOLLY_EXTERNAL_RAPIDHASH_INLINE_CONSTEXPR uint64_t
rapidhash(const char* key, size_t len) noexcept { __builtin_trap() /* STUB: not implemented */; }

/*
 *  rapidhashMicro seeded hash function.
 *
 *  Designed for HPC and server applications, where cache misses make a
 * noticeable performance detriment. Clang-18+ compiles it to ~140 instructions
 * without stack usage, both on x86-64 and aarch64. Faster for sizes up to 512
 * bytes, just 15%-20% slower for inputs above 1kb.
 *
 *  @param key     Buffer to be hashed.
 *  @param len     @key length, in bytes.
 *  @param seed    64-bit seed used to alter the hash result predictably.
 *
 *  Calls rapidhash_internal using provided parameters and default secrets.
 *
 *  Returns a 64-bit hash.
 */
FOLLY_EXTERNAL_RAPIDHASH_INLINE_CONSTEXPR uint64_t rapidhashMicro_with_seed(
    const char* key, size_t len, uint64_t seed) noexcept { __builtin_trap() /* STUB: not implemented */; }

/*
 *  rapidhashMicro hash function.
 *
 *  @param key     Buffer to be hashed.
 *  @param len     @key length, in bytes.
 *
 *  Calls rapidhash_withSeed using provided parameters and the default seed.
 *
 *  Returns a 64-bit hash.
 */
FOLLY_EXTERNAL_RAPIDHASH_INLINE_CONSTEXPR uint64_t
rapidhashMicro(const char* key, size_t len) noexcept { __builtin_trap() /* STUB: not implemented */; }

/*
 *  rapidhashNano seeded hash function.
 *
 *  @param key     Buffer to be hashed.
 *  @param len     @key length, in bytes.
 *  @param seed    64-bit seed used to alter the hash result predictably.
 *
 *  Calls rapidhash_internal using provided parameters and default secrets.
 *
 *  Returns a 64-bit hash.
 */
FOLLY_EXTERNAL_RAPIDHASH_INLINE_CONSTEXPR uint64_t rapidhashNano_with_seed(
    const char* key, size_t len, uint64_t seed) noexcept { __builtin_trap() /* STUB: not implemented */; }

/*
 *  rapidhashNano hash function.
 *
 *  Designed for Mobile and embedded applications, where keeping a small code
 * size is a top priority. Clang-18+ compiles it to less than 100 instructions
 * without stack usage, both on x86-64 and aarch64. The fastest for sizes up to
 * 48 bytes, but may be considerably slower for larger inputs.
 *
 *  @param key     Buffer to be hashed.
 *  @param len     @key length, in bytes.
 *
 *  Calls rapidhash_withSeed using provided parameters and the default seed.
 *
 *  Returns a 64-bit hash.
 */
FOLLY_EXTERNAL_RAPIDHASH_INLINE_CONSTEXPR uint64_t
rapidhashNano(const char* key, size_t len) noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace hash
} // namespace folly
