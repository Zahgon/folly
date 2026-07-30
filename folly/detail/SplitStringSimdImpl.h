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
#include <folly/Range.h>
#include <folly/algorithm/simd/Ignore.h>
#include <folly/algorithm/simd/Movemask.h>
#include <folly/algorithm/simd/detail/SimdForEach.h>
#include <folly/algorithm/simd/detail/SimdPlatform.h>
#include <folly/lang/Bits.h>

#if FOLLY_X64
#include <immintrin.h>
#endif

#if FOLLY_AARCH64
#include <arm_neon.h>
#endif

namespace folly {
namespace detail {

template <bool ignoreEmpty, typename Container>
FOLLY_NOINLINE void splitByCharScalar(
    char sep, folly::StringPiece what, Container& res) { __builtin_trap() /* STUB: not implemented */; }

template <typename Platform, bool ignoreEmpty>
struct PlatformSimdSplitByChar {
  using reg_t = typename Platform::reg_t;

  template <typename Container>
  FOLLY_ALWAYS_INLINE static void emplaceBack(
      Container& res, const std::uint8_t* f, const std::uint8_t* l) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Uint, typename BitsPerElement, typename Container>
  FOLLY_ALWAYS_INLINE static void outputStringsFoMmask(
      std::pair<Uint, BitsPerElement> mmask,
      const std::uint8_t* pos,
      const std::uint8_t*& prev,
      Container& res) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Container>
  struct ForEachDelegate {
    std::uint8_t sep;
    const std::uint8_t*& prev;
    Container& res;

    template <typename Ignore, typename UnrollIndex>
    FOLLY_ALWAYS_INLINE bool step(
        const std::uint8_t* ptr, Ignore ignore, UnrollIndex) const { __builtin_trap() /* STUB: not implemented */; }
  };

  template <typename Container>
  FOLLY_NOINLINE static void simdSplitByChar(
      char sep, folly::StringPiece what, Container& res) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Container>
  FOLLY_ALWAYS_INLINE void operator()(
      char sep, folly::StringPiece what, Container& res) const { __builtin_trap() /* STUB: not implemented */; }
};

template <bool ignoreEmpty>
struct PlatformSimdSplitByChar<void, ignoreEmpty> {
  template <typename Container>
  FOLLY_ALWAYS_INLINE void operator()(
      char sep, folly::StringPiece what, Container& res) const { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace detail
} // namespace folly
