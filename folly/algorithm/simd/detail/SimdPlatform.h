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
#include <folly/algorithm/simd/Movemask.h>
#include <folly/algorithm/simd/detail/SimdPlatform.h>
#include <folly/detail/Avx2.h>
#include <folly/detail/Sse.h>
#include <folly/lang/SafeAssert.h>

#include <array>
#include <bit>

#if FOLLY_X64 && FOLLY_SSE_PREREQ(4, 2)
#include <immintrin.h>
#endif

#if FOLLY_AARCH64
#include <arm_neon.h>
#endif

namespace folly {
namespace simd::detail {

/**
 * SimdPlatform<T>
 *
 * Common interface for some SIMD operations between: sse4.2, avx2,
 * arm-neon.
 *
 * Supported types for T at the moment are uint8_16/uint16_t/uint32_t/uint64_t
 *
 * If it's not one of the supported platforms:
 *  std::same_as<SimdPlatform<T>, void>
 *  There is also a macro: FOLLY_DETAIL_HAS_SIMD_PLATFORM set to 1 or 0
 *
 **/

#if FOLLY_X64 && FOLLY_SSE_PREREQ(4, 2) || FOLLY_AARCH64

template <typename Platform>
struct SimdPlatformCommon {
  /**
   * scalar_t - type of scalar we operate on (uint8_t, uint16_t etc)
   * reg_t - type of a simd register (__m128i)
   * logical_t - type of a simd logical register (matches reg_t so far)
   **/
  using scalar_t = typename Platform::scalar_t;
  using reg_t = typename Platform::reg_t;
  using logical_t = typename Platform::logical_t;

  static constexpr int kCardinal = sizeof(reg_t) / sizeof(scalar_t);

  /**
   * loads:
   * precondition: at least one element should be not ignored.
   *
   * loada - load from an aligned (to sizeof(reg_t)) address
   * loadu - load from an unaligned address
   * unsafeLoadu - load from an unaligned address that disables sanitizers.
   *               This is for reading a register within a page
   *               but maybe outside of the array's boundary.
   *
   * Ignored values can be garbage.
   **/
  template <typename Ignore>
  static reg_t loada(const scalar_t* ptr, Ignore);
  static reg_t loadu(const scalar_t* ptr, ignore_none);
  static reg_t unsafeLoadu(const scalar_t* ptr, ignore_none);

  /**
   * Comparing reg_t against the scalar.
   *
   * NOTE: less_equal only implemented for uint8_t
   *       for now.
   **/
  static logical_t equal(reg_t reg, scalar_t x);
  static logical_t less_equal(reg_t reg, scalar_t x);

  /**
   * logical reduction
   **/
  template <typename Ignore>
  static bool any(logical_t logical, Ignore ignore);

  template <typename Ignore>
  static bool all(logical_t logical, Ignore ignore);

  /**
   * logical operations
   **/
  static logical_t logical_or(logical_t x, logical_t y);

  /**
   * Converting register to an array for debugging
   **/
  static auto toArray(reg_t x);
};

template <typename Platform>
template <typename Ignore>
FOLLY_ERASE auto SimdPlatformCommon<Platform>::loada(
    const scalar_t* ptr, [[maybe_unused]] Ignore ignore) -> reg_t { __builtin_trap() /* STUB: not implemented */; }

template <typename Platform>
FOLLY_ERASE auto SimdPlatformCommon<Platform>::loadu(
    const scalar_t* ptr, ignore_none) -> reg_t { __builtin_trap() /* STUB: not implemented */; }

template <typename Platform>
FOLLY_ERASE auto SimdPlatformCommon<Platform>::unsafeLoadu(
    const scalar_t* ptr, ignore_none) -> reg_t { __builtin_trap() /* STUB: not implemented */; }

template <typename Platform>
FOLLY_ERASE auto SimdPlatformCommon<Platform>::equal(reg_t reg, scalar_t x)
    -> logical_t { __builtin_trap() /* STUB: not implemented */; }

template <typename Platform>
FOLLY_ERASE auto SimdPlatformCommon<Platform>::less_equal(reg_t reg, scalar_t x)
    -> logical_t { __builtin_trap() /* STUB: not implemented */; }

template <typename Platform>
template <typename Ignore>
FOLLY_ERASE bool SimdPlatformCommon<Platform>::any(
    logical_t logical, Ignore ignore) { __builtin_trap() /* STUB: not implemented */; }

template <typename Platform>
template <typename Ignore>
FOLLY_ERASE bool SimdPlatformCommon<Platform>::all(
    logical_t logical, Ignore ignore) { __builtin_trap() /* STUB: not implemented */; }

template <typename Platform>
FOLLY_ERASE auto SimdPlatformCommon<Platform>::logical_or(
    logical_t x, logical_t y) -> logical_t { __builtin_trap() /* STUB: not implemented */; }

template <typename Platform>
FOLLY_ERASE auto SimdPlatformCommon<Platform>::toArray(reg_t x) { __builtin_trap() /* STUB: not implemented */; }

#endif

#if FOLLY_X64 && FOLLY_SSE_PREREQ(4, 2)

template <typename T>
struct SimdSse42PlatformSpecific {
  using scalar_t = T;
  using reg_t = __m128i;
  using logical_t = reg_t;

  static constexpr std::size_t kCardinal = sizeof(reg_t) / sizeof(scalar_t);

  FOLLY_ERASE
  static reg_t loadu(const scalar_t* p) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ERASE
  static reg_t unsafeLoadu(const scalar_t* p) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ERASE
  static reg_t broadcast(scalar_t x) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ERASE
  static logical_t equal(reg_t x, reg_t y) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ERASE
  static logical_t less_equal(reg_t x, reg_t y) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ERASE
  static logical_t logical_or(logical_t x, logical_t y) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ERASE
  static bool any(logical_t log) { __builtin_trap() /* STUB: not implemented */; }

#if 0 // disabled until we have a test where this is relevant
  FOLLY_ERASE
  static bool all(logical_t log) { __builtin_trap() /* STUB: not implemented */; }
#endif
};

#define FOLLY_DETAIL_HAS_SIMD_PLATFORM 1

template <typename T>
struct SimdSse42Platform : SimdPlatformCommon<SimdSse42PlatformSpecific<T>> {};

#if defined(__AVX2__)

template <typename T>
struct SimdAvx2PlatformSpecific {
  using scalar_t = T;
  using reg_t = __m256i;
  using logical_t = reg_t;

  static constexpr std::size_t kCardinal = sizeof(reg_t) / sizeof(scalar_t);

  FOLLY_ERASE
  static reg_t loadu(const scalar_t* p) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ERASE
  static reg_t unsafeLoadu(const scalar_t* p) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ERASE
  static reg_t broadcast(scalar_t x) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ERASE
  static logical_t equal(reg_t x, reg_t y) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ERASE
  static logical_t less_equal(reg_t x, reg_t y) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ERASE
  static logical_t logical_or(logical_t x, logical_t y) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ERASE
  static bool any(logical_t log) { __builtin_trap() /* STUB: not implemented */; }

#if 0 // disabled until we have a test where this is relevant
  FOLLY_ERASE
  static bool all(logical_t log) { __builtin_trap() /* STUB: not implemented */; }
#endif
};

template <typename T>
struct SimdAvx2Platform : SimdPlatformCommon<SimdAvx2PlatformSpecific<T>> {};

template <typename T>
using SimdPlatform = SimdAvx2Platform<T>;

#else

template <typename T>
using SimdPlatform = SimdSse42Platform<T>;

#endif

#elif FOLLY_AARCH64

template <typename T>
struct SimdAarch64PlatformSpecific {
  using scalar_t = T;

  FOLLY_ERASE
  static auto loadu(const scalar_t* p) { __builtin_trap() /* STUB: not implemented */; }

  using reg_t = decltype(loadu(nullptr));
  using logical_t = reg_t;

  FOLLY_DISABLE_SANITIZERS
  FOLLY_ERASE
  static reg_t unsafeLoadu(const scalar_t* p) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ERASE
  static reg_t broadcast(scalar_t x) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ERASE
  static logical_t equal(reg_t x, reg_t y) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ERASE
  static logical_t less_equal(reg_t x, reg_t y) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE
  static logical_t logical_or(logical_t x, logical_t y) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE
  static bool any(logical_t log) { __builtin_trap() /* STUB: not implemented */; }

#if 0 // disabled until we have a test where this is relevant
  FOLLY_ERASE
  static bool all(logical_t log) { __builtin_trap() /* STUB: not implemented */; }
#endif
};

#define FOLLY_DETAIL_HAS_SIMD_PLATFORM 1

template <typename T>
struct SimdAarch64Platform
    : SimdPlatformCommon<SimdAarch64PlatformSpecific<T>> {};

template <typename T>
using SimdPlatform = SimdAarch64Platform<T>;

#define FOLLY_DETAIL_HAS_SIMD_PLATFORM 1

#else

#define FOLLY_DETAIL_HAS_SIMD_PLATFORM 0

template <typename T>
using SimdPlatform = void;

#endif

} // namespace simd::detail
} // namespace folly
