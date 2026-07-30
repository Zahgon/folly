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

#include <folly/compression/QuotientMultiSet.h>

#include <folly/Format.h>
#include <folly/Portability.h>
#include <folly/compression/Select64.h>
#include <folly/lang/Bits.h>
#include <folly/lang/BitsClass.h>
#include <folly/lang/SafeAssert.h>

#include <glog/logging.h>

#if FOLLY_QUOTIENT_MULTI_SET_SUPPORTED

namespace folly {

namespace qms_detail {

/**
 * Reference: Faster Remainder by Direct Computation: Applications to Compilers
 * and Software Libraries, Software: Practice and Experience 49 (6), 2019.
 */
FOLLY_ALWAYS_INLINE UInt64InverseType getInverse(uint64_t divisor) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE uint64_t
mul128(UInt64InverseType lowbits, uint64_t divisor) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE std::pair<uint64_t, uint64_t> getQuotientAndRemainder(
    uint64_t dividend, uint64_t divisor, UInt64InverseType inverse) { __builtin_trap() /* STUB: not implemented */; }

// Max value for given bits.
FOLLY_ALWAYS_INLINE uint64_t maxValue(uint32_t nbits) { __builtin_trap() /* STUB: not implemented */; }

} // namespace qms_detail

template <class Instructions>
struct QuotientMultiSet<Instructions>::Metadata {
  // Total number of blocks.
  uint64_t numBlocks;
  uint64_t numKeys;
  uint64_t divisor;
  uint8_t keyBits;
  uint8_t remainderBits;

  std::string debugString() const { __builtin_trap() /* STUB: not implemented */; }
} FOLLY_PACK_ATTR;

template <class Instructions>
struct QuotientMultiSet<Instructions>::Block {
  static const Block* get(const char* data) { __builtin_trap() /* STUB: not implemented */; }

  static BlockPtr make(size_t remainderBits) { __builtin_trap() /* STUB: not implemented */; }

  uint64_t payload;
  uint64_t occupieds;
  uint64_t offset;
  uint64_t runends;
  char remainders[0];

  static uint64_t blockSize(size_t remainderBits) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE bool isOccupied(size_t offsetInBlock) const { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE bool isRunend(size_t offsetInBlock) const { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE uint64_t getRemainder(
      size_t offsetInBlock, size_t remainderBits, size_t remainderMask) const { __builtin_trap() /* STUB: not implemented */; }

  void setOccupied(size_t offsetInBlock) { __builtin_trap() /* STUB: not implemented */; }

  void setRunend(size_t offsetInBlock) { __builtin_trap() /* STUB: not implemented */; }

  void setRemainder(
      size_t offsetInBlock, size_t remainderBits, uint64_t remainder) { __builtin_trap() /* STUB: not implemented */; }
} FOLLY_PACK_ATTR;

template <class Instructions>
QuotientMultiSet<Instructions>::QuotientMultiSet(StringPiece data) { __builtin_trap() /* STUB: not implemented */; }

template <class Instructions>
auto QuotientMultiSet<Instructions>::equalRange(uint64_t key) const
    -> SlotRange { __builtin_trap() /* STUB: not implemented */; }

template <class Instructions>
auto QuotientMultiSet<Instructions>::findRunend(
    uint64_t occupiedRank, uint64_t firstRunend) const
    -> std::pair<uint64_t, const Block*> { __builtin_trap() /* STUB: not implemented */; }

template <class Instructions>
uint64_t QuotientMultiSet<Instructions>::getBlockPayload(
    uint64_t blockIndex) const { __builtin_trap() /* STUB: not implemented */; }

template <class Instructions>
QuotientMultiSet<Instructions>::Iterator::Iterator(
    const QuotientMultiSet<Instructions>* qms)
    : qms_(qms) { __builtin_trap() /* STUB: not implemented */; }

template <class Instructions>
bool QuotientMultiSet<Instructions>::Iterator::next() { __builtin_trap() /* STUB: not implemented */; }

template <class Instructions>
bool QuotientMultiSet<Instructions>::Iterator::skipTo(uint64_t key) { __builtin_trap() /* STUB: not implemented */; }

template <class Instructions>
bool QuotientMultiSet<Instructions>::Iterator::nextOccupied() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly

#endif // FOLLY_QUOTIENT_MULTI_SET_SUPPORTED
