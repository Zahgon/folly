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

#include <folly/Portability.h>
#include <folly/algorithm/simd/Ignore.h>
#include <folly/lang/Bits.h>

#include <cstdint>
#include <type_traits>
#include <utility>

#if FOLLY_SSE >= 2
#include <immintrin.h>
#endif

#if FOLLY_NEON
#include <arm_neon.h>
#endif

FOLLY_PUSH_WARNING
FOLLY_GCC_DISABLE_WARNING("-Wignored-attributes")

namespace folly::simd {

/**
 * movemask
 * movemask_fn
 *
 * This is a low level utility used for simd search algorithms.
 *
 * It is a logical extension of _mm_movemask_epi8 for different types
 * for both x86 and arm.
 *
 * Main interface looks like this:
 * folly::simd::movemask<scalar_type>(simdRegister)
 *   -> std::pair<Bits, BitsPerElement>;
 *
 * scalar type - type of element in the simdRegister
 *
 *  Bits - unsigned integral, containing the bitmask (first is lowest bit).
 *  BitsPerElement - std::integral_constant with number of bits per element.
 *
 * There are also overloads taking `ignore`
 *
 *   folly::simd::movemask<T>(nativeRegister, ignore_extrema)
 *   folly::simd::movemask<T>(nativeRegister, ignore_none)
 *
 * These are there if not all the native register contains valid results,
 * and some need to be ignored (zeroed out)
 *
 * Example: find in 8 shorts on arm.
 *
 *  std::optional<std::uint32_t> findUint16(
 *       std::span<const std::uint16_t> haystack,
 *       std::uint16_t needle) {
 *    uint16x8_t loaded = vld1q_u16(arr.data());
 *    uint16x8_t simdNeedle = vdupq_n_u16(needle);
 *    uint16x8_t test = vceqq_u16(loaded, simdNeedle);
 *
 *    auto [bits, bitsPerElement] = folly::simd::movemask<std::uint16_t>(test);
 *    if (!bits) {
 *      return std::nullopt;
 *    }
 *    return std::countl_zero(bits) / bitsPerElement();
 *  }
 *
 * Arm implementation is based on:
 * https://github.com/jfalcou/eve/blob/a2e2cf539e36e9a3326800194ad5206a8ef3f5b7/include/eve/detail/function/simd/arm/neon/movemask.hpp#L48
 *
 **/

template <typename Scalar>
struct movemask_fn {
  template <typename Reg>
  auto operator()(Reg reg) const;

  template <typename Reg, typename Ignore>
  auto operator()(Reg reg, Ignore ignore) const;
};

template <typename Scalar>
inline constexpr movemask_fn<Scalar> movemask;

#if FOLLY_SSE >= 2

template <typename Scalar>
template <typename Reg>
FOLLY_ERASE auto movemask_fn<Scalar>::operator()(Reg reg) const { __builtin_trap() /* STUB: not implemented */; }

#endif

#if FOLLY_NEON

namespace detail {

FOLLY_ERASE auto movemaskChars16Aarch64(uint8x16_t reg) { __builtin_trap() /* STUB: not implemented */; }

template <typename Reg>
FOLLY_ERASE uint64x1_t asUint64x1Aarch64(Reg reg) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

template <typename Scalar>
template <typename Reg>
FOLLY_ERASE auto movemask_fn<Scalar>::operator()(Reg reg) const { __builtin_trap() /* STUB: not implemented */; }

#endif

#if FOLLY_SSE >= 2 || FOLLY_NEON

template <typename Scalar>
template <typename Reg, typename Ignore>
FOLLY_ERASE auto movemask_fn<Scalar>::operator()(Reg reg, Ignore ignore) const { __builtin_trap() /* STUB: not implemented */; }

#endif

} // namespace folly::simd

FOLLY_POP_WARNING
