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

#include <algorithm>
#include <cstdint>

#include <folly/Bits.h>
#include <folly/ConstexprMath.h>
#include <folly/Likely.h>
#include <folly/Portability.h>
#include <folly/container/detail/F14IntrinsicsAvailability.h>
#include <folly/lang/Assume.h>
#include <folly/lang/SafeAssert.h>

#if FOLLY_F14_VECTOR_INTRINSICS_AVAILABLE

namespace folly {
namespace f14 {
namespace detail {

template <typename T>
FOLLY_ALWAYS_INLINE static unsigned findFirstSetNonZero(T mask) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
FOLLY_ALWAYS_INLINE static unsigned findLastSetNonZero(T mask) { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_NEON
using MaskType = uint64_t;

constexpr unsigned kMaskSpacing = 4;
#else // FOLLY_SSE >= 2 || FOLLY_RISCV64
using MaskType = uint32_t;

constexpr unsigned kMaskSpacing = 1;
#endif

template <unsigned BitCount>
struct FullMask {
  static constexpr MaskType value =
      (FullMask<BitCount - 1>::value << kMaskSpacing) + 1;
};

template <>
struct FullMask<1> : std::integral_constant<MaskType, 1> {};

#if FOLLY_ARM
// Mask iteration is different for ARM because that is the only platform
// for which the mask is bigger than a register.

// Iterates a mask, optimized for the case that only a few bits are set
class SparseMaskIter {
  static_assert(kMaskSpacing == 4);

  uint32_t interleavedMask_;

 public:
  explicit SparseMaskIter(MaskType mask)
      : interleavedMask_{static_cast<uint32_t>(((mask >> 32) << 2) | mask)} { __builtin_trap() /* STUB: not implemented */; }

  bool hasNext() { __builtin_trap() /* STUB: not implemented */; }

  unsigned next() { __builtin_trap() /* STUB: not implemented */; }
};

// Iterates a mask, optimized for the case that most bits are set
class DenseMaskIter {
  static_assert(kMaskSpacing == 4);

  std::size_t count_;
  unsigned index_;
  uint8_t const* tags_;

 public:
  explicit DenseMaskIter(uint8_t const* tags, MaskType mask) { __builtin_trap() /* STUB: not implemented */; }

  bool hasNext() { __builtin_trap() /* STUB: not implemented */; }

  unsigned next() { __builtin_trap() /* STUB: not implemented */; }
};

#else
// Iterates a mask, optimized for the case that only a few bits are set
class SparseMaskIter {
  MaskType mask_;

 public:

#if FOLLY_AARCH64
  explicit SparseMaskIter(MaskType mask) : mask_{bitReverse(mask)} { __builtin_trap() /* STUB: not implemented */; }
#else
  explicit SparseMaskIter(MaskType mask) : mask_{mask} { __builtin_trap() /* STUB: not implemented */; }
#endif

  bool hasNext() { __builtin_trap() /* STUB: not implemented */; }

  unsigned next() { __builtin_trap() /* STUB: not implemented */; }
};

// A variant of SparseMaskIter which tests the index of the next set bit against
// a bound instead of the bitvector itself.
template <unsigned BitCount>
class BoundedMaskIter {
  static_assert(BitCount < sizeof(MaskType) * 8);

  MaskType mask_;

 public:
  explicit BoundedMaskIter(MaskType mask) : mask_{mask} { __builtin_trap() /* STUB: not implemented */; }

  bool hasNext() { __builtin_trap() /* STUB: not implemented */; }

  unsigned next() { __builtin_trap() /* STUB: not implemented */; }
};

// Iterates a mask, optimized for the case that most bits are set
class DenseMaskIter {
  MaskType mask_;
  unsigned index_{0};

 public:
  explicit DenseMaskIter(uint8_t const*, MaskType mask) : mask_{mask} { __builtin_trap() /* STUB: not implemented */; }

  bool hasNext() { __builtin_trap() /* STUB: not implemented */; }

  unsigned next() { __builtin_trap() /* STUB: not implemented */; }
};
#endif

// Iterates a mask, returning pairs of [begin,end) index covering blocks
// of set bits
class MaskRangeIter {
  MaskType mask_;
  unsigned shift_{0};

 public:
  explicit MaskRangeIter(MaskType mask) { __builtin_trap() /* STUB: not implemented */; }

  bool hasNext() { __builtin_trap() /* STUB: not implemented */; }

  std::pair<unsigned, unsigned> next() { __builtin_trap() /* STUB: not implemented */; }
};

// Holds the result of an index query that has an optional result,
// interpreting a mask of 0 to be the empty answer and the index of the
// last set bit to be the non-empty answer
class LastOccupiedInMask {
  MaskType mask_;

 public:
  explicit LastOccupiedInMask(MaskType mask) : mask_{mask} { __builtin_trap() /* STUB: not implemented */; }

  bool hasIndex() const { __builtin_trap() /* STUB: not implemented */; }

  unsigned index() const { __builtin_trap() /* STUB: not implemented */; }
};

// Holds the result of an index query that has an optional result,
// interpreting a mask of 0 to be the empty answer and the index of the
// first set bit to be the non-empty answer
class FirstEmptyInMask {
  MaskType mask_;

 public:
  explicit FirstEmptyInMask(MaskType mask) : mask_{mask} { __builtin_trap() /* STUB: not implemented */; }

  bool hasIndex() const { __builtin_trap() /* STUB: not implemented */; }

  unsigned index() const { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace detail
} // namespace f14
} // namespace folly

#endif
