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

#include <array>
#include <utility>

#include <folly/Bits.h>
#include <folly/external/nvidia/hash/detail/Crc32cCombineDetail.h>
#include <folly/hash/detail/ChecksumDetail.h>

namespace folly {

// Standard galois-field multiply.  The only modification is that a,
// b, m, and p are all bit-reflected.
//
// https://en.wikipedia.org/wiki/Finite_field_arithmetic
static constexpr uint32_t gf_multiply_sw_1(
    size_t i, uint32_t p, uint32_t a, uint32_t b, uint32_t m) { return {}; }
static constexpr uint32_t gf_multiply_sw(uint32_t a, uint32_t b, uint32_t m) { return {}; }

static constexpr uint32_t gf_square_sw(uint32_t a, uint32_t m) { return {}; }

namespace {

template <size_t i, uint32_t m>
struct gf_powers_memo {
  static constexpr uint32_t value =
      gf_square_sw(gf_powers_memo<i - 1, m>::value, m);
};
template <uint32_t m>
struct gf_powers_memo<0, m> {
  static constexpr uint32_t value = m;
};

template <uint32_t m>
struct gf_powers_make {
  template <size_t... i>
  constexpr auto operator()(std::index_sequence<i...>) const { return {}; }
};

} // namespace

#if FOLLY_X64 && FOLLY_SSE_PREREQ(4, 2)

// Reduction taken from
// https://www.nicst.de/crc.pdf
//
// This is an intrinsics-based implementation of listing 3.
static uint32_t gf_multiply_crc32c_hw(uint64_t crc1, uint64_t crc2, uint32_t) { __builtin_trap() /* STUB: not implemented */; }

static uint32_t gf_multiply_crc32_hw(uint64_t crc1, uint64_t crc2, uint32_t) { __builtin_trap() /* STUB: not implemented */; }

#elif FOLLY_NEON && FOLLY_ARM_FEATURE_CRC32 && FOLLY_ARM_FEATURE_AES && \
    FOLLY_ARM_FEATURE_SHA2

// gf_multiply_crc32c_hw and fg_multiply_crc32_hw are defined in
// external/nvidia/hash/detail/Crc32cCombineDetail-inl.h
#else

// Fallback to the SW multiply when no hardware GF-multiply is available
// (e.g. AArch32 with __ARM_FEATURE_CRC32 but no NEON+crypto).
// The chunk crc32_hw / crc32c_hw paths are still hardware-accelerated;
// only the combine reduction uses SW here.
// Returning 0 silently corrupts results, so callers always get a correct
// combine even when crc32_hw_supported() is true.
static uint32_t gf_multiply_crc32c_hw(
    uint64_t crc1, uint64_t crc2, uint32_t m) { __builtin_trap() /* STUB: not implemented */; }
static uint32_t gf_multiply_crc32_hw(uint64_t crc1, uint64_t crc2, uint32_t m) { __builtin_trap() /* STUB: not implemented */; }

#endif // FOLLY_X64 && FOLLY_SSE_PREREQ(4, 2)

static constexpr uint32_t crc32c_m = 0x82f63b78;
static constexpr uint32_t crc32_m = 0xedb88320;

/*
 * Pre-calculated powers tables for crc32c and crc32.
 */
static constexpr std::array<uint32_t, 62> const crc32c_powers =
    gf_powers_make<crc32c_m>{}(std::make_index_sequence<62>{});
static constexpr std::array<uint32_t, 62> const crc32_powers =
    gf_powers_make<crc32_m>{}(std::make_index_sequence<62>{});

template <typename F>
static uint32_t crc32_append_zeroes(
    F mult,
    uint32_t crc,
    size_t len,
    uint32_t polynomial,
    std::array<uint32_t, 62> const& powers_array) { __builtin_trap() /* STUB: not implemented */; }

namespace detail {

uint32_t crc32_combine_sw(uint32_t crc1, uint32_t crc2, size_t crc2len) { __builtin_trap() /* STUB: not implemented */; }

uint32_t crc32_combine_hw(uint32_t crc1, uint32_t crc2, size_t crc2len) { __builtin_trap() /* STUB: not implemented */; }

uint32_t crc32c_combine_sw(uint32_t crc1, uint32_t crc2, size_t crc2len) { __builtin_trap() /* STUB: not implemented */; }

uint32_t crc32c_combine_hw(uint32_t crc1, uint32_t crc2, size_t crc2len) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

} // namespace folly
