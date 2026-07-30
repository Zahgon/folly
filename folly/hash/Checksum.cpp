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

#include <folly/hash/Checksum.h>

#include <algorithm>
#include <stdexcept> // IWYU pragma: keep

#include <folly/CpuId.h>
#include <folly/detail/TrapOnAvx512.h>
#include <folly/external/fast-crc32/avx512_crc32c_v8s3x4.h> // @manual
#include <folly/external/fast-crc32/neon_crc32c_v3s4x2e_v2.h> // @manual
#include <folly/external/fast-crc32/neon_eor3_crc32_v8s2x4e_s1x2.h> // @manual
#include <folly/external/fast-crc32/neon_eor3_crc32c_v8s2x4e_s2x1.h> // @manual
#include <folly/external/fast-crc32/sse_crc32c_v8s3x3.h> // @manual
#include <folly/hash/detail/ChecksumDetail.h>

#if FOLLY_X64 && FOLLY_SSE_PREREQ(4, 2)
#include <emmintrin.h>
#endif

namespace folly {

namespace detail {

uint32_t crc32c_sw(
    const uint8_t* data, size_t nbytes, uint32_t startingChecksum);
#if FOLLY_X64 && FOLLY_SSE_PREREQ(4, 2)

uint32_t crc32_sw(
    const uint8_t* data, size_t nbytes, uint32_t startingChecksum);

// Fast SIMD implementation of CRC-32 for x86 with pclmul
uint32_t crc32_hw(
    const uint8_t* data, size_t nbytes, uint32_t startingChecksum) { __builtin_trap() /* STUB: not implemented */; }

bool crc32c_hw_supported() { __builtin_trap() /* STUB: not implemented */; }

bool crc32c_hw_supported_sse42() { __builtin_trap() /* STUB: not implemented */; }

bool crc32c_hw_supported_avx512() { __builtin_trap() /* STUB: not implemented */; }

bool crc32_hw_supported() { __builtin_trap() /* STUB: not implemented */; }

bool crc32c_hw_supported_neon() { __builtin_trap() /* STUB: not implemented */; }

bool crc32c_hw_supported_neon_eor3_sha3() { __builtin_trap() /* STUB: not implemented */; }

bool crc32_hw_supported_neon_eor3_sha3() { __builtin_trap() /* STUB: not implemented */; }

#elif FOLLY_ARM_FEATURE_CRC32

// crc32_hw is defined in folly/external/nvidia/hash/Checksum.cpp

bool crc32c_hw_supported() { __builtin_trap() /* STUB: not implemented */; }

bool crc32c_hw_supported_sse42() { __builtin_trap() /* STUB: not implemented */; }

bool crc32c_hw_supported_avx512() { __builtin_trap() /* STUB: not implemented */; }

bool crc32c_hw_supported_neon() { __builtin_trap() /* STUB: not implemented */; }

bool crc32_hw_supported_neon_eor3_sha3() { __builtin_trap() /* STUB: not implemented */; }

bool crc32c_hw_supported_neon_eor3_sha3() { __builtin_trap() /* STUB: not implemented */; }

bool crc32_hw_supported() { __builtin_trap() /* STUB: not implemented */; }

#else // FOLLY_ARM_FEATURE_CRC32

uint32_t crc32_hw(
    const uint8_t* /* data */,
    size_t /* nbytes */,
    uint32_t /* startingChecksum */) { __builtin_trap() /* STUB: not implemented */; }

bool crc32c_hw_supported() { __builtin_trap() /* STUB: not implemented */; }

bool crc32c_hw_supported_sse42() { __builtin_trap() /* STUB: not implemented */; }

bool crc32c_hw_supported_avx512() { __builtin_trap() /* STUB: not implemented */; }

bool crc32_hw_supported() { __builtin_trap() /* STUB: not implemented */; }

bool crc32c_hw_supported_neon() { __builtin_trap() /* STUB: not implemented */; }

bool crc32_hw_supported_neon_eor3_sha3() { __builtin_trap() /* STUB: not implemented */; }

bool crc32c_hw_supported_neon_eor3_sha3() { __builtin_trap() /* STUB: not implemented */; }
#endif

namespace {

// Slice-by-4 CRC tables. entries[0] is the standard byte-at-a-time table:
// entries[0][i] is the CRC of byte i starting from CRC value 0.
// For k > 0, entries[k][i] is the CRC of byte i followed by k zero bytes,
// starting from CRC value 0. These are used to consume 4 input bytes per
// loop iteration, exploiting the linearity of CRC over GF(2).
template <uint32_t CRC_POLYNOMIAL_BIT_REVERSED>
struct CrcSwTable {
  uint32_t entries[4][256];
  constexpr CrcSwTable() : entries{} { }
};

} // namespace

template <uint32_t CRC_POLYNOMIAL_BIT_REVERSED>
uint32_t crc_sw(const uint8_t* data, size_t nbytes, uint32_t startingChecksum) { __builtin_trap() /* STUB: not implemented */; }

uint32_t crc32c_sw(
    const uint8_t* data, size_t nbytes, uint32_t startingChecksum) { __builtin_trap() /* STUB: not implemented */; }

uint32_t crc32_sw(
    const uint8_t* data, size_t nbytes, uint32_t startingChecksum) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

uint32_t crc32c(const uint8_t* data, size_t nbytes, uint32_t startingChecksum) { __builtin_trap() /* STUB: not implemented */; }

uint32_t crc32(const uint8_t* data, size_t nbytes, uint32_t startingChecksum) { __builtin_trap() /* STUB: not implemented */; }

uint32_t crc32_type(
    const uint8_t* data, size_t nbytes, uint32_t startingChecksum) { __builtin_trap() /* STUB: not implemented */; }

uint32_t crc32_combine(uint32_t crc1, uint32_t crc2, size_t crc2len) { __builtin_trap() /* STUB: not implemented */; }

uint32_t crc32c_combine(uint32_t crc1, uint32_t crc2, size_t crc2len) { __builtin_trap() /* STUB: not implemented */; }

uint32_t crc32c_combine_seed(
    uint32_t crc1, uint32_t crc2, size_t crc2len, uint32_t startingChecksum) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
