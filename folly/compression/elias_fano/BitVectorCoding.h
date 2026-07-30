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

#include <cstdlib>
#include <limits>
#include <type_traits>

#include <glog/logging.h>

#include <folly/Likely.h>
#include <folly/Portability.h>
#include <folly/Range.h>
#include <folly/compression/Instructions.h>
#include <folly/compression/Select64.h>
#include <folly/compression/elias_fano/CodingDetail.h>
#include <folly/lang/Bits.h>
#include <folly/lang/BitsClass.h>

namespace folly {
namespace compression {

static_assert(kIsLittleEndian, "BitVectorCoding.h requires little endianness");

template <class Pointer>
struct BitVectorCompressedListBase {
  BitVectorCompressedListBase() = default;

  template <class OtherPointer>
  BitVectorCompressedListBase(
      const BitVectorCompressedListBase<OtherPointer>& other)
      : size(other.size),
        upperBound(other.upperBound),
        data(other.data),
        bits(reinterpret_cast<Pointer>(other.bits)),
        skipPointers(reinterpret_cast<Pointer>(other.skipPointers)),
        forwardPointers(reinterpret_cast<Pointer>(other.forwardPointers)) { __builtin_trap() /* STUB: not implemented */; }

  template <class T = Pointer>
  auto free() -> decltype(::free(T(nullptr))) { __builtin_trap() /* STUB: not implemented */; }

  size_t size = 0;
  size_t upperBound = 0;

  folly::Range<Pointer> data;

  Pointer bits = nullptr;
  Pointer skipPointers = nullptr;
  Pointer forwardPointers = nullptr;
};

using BitVectorCompressedList = BitVectorCompressedListBase<const uint8_t*>;
using MutableBitVectorCompressedList = BitVectorCompressedListBase<uint8_t*>;

template <
    class Value,
    class SkipValue,
    size_t kSkipQuantum = 0,
    size_t kForwardQuantum = 0>
struct BitVectorEncoder {
  static_assert(
      std::is_integral<Value>::value && std::is_unsigned<Value>::value,
      "Value should be unsigned integral");

  using CompressedList = BitVectorCompressedList;
  using MutableCompressedList = MutableBitVectorCompressedList;

  using ValueType = Value;
  using SkipValueType = SkipValue;
  struct Layout;

  static constexpr size_t skipQuantum = kSkipQuantum;
  static constexpr size_t forwardQuantum = kForwardQuantum;

  template <class RandomAccessIterator>
  static MutableCompressedList encode(
      RandomAccessIterator begin, RandomAccessIterator end) { __builtin_trap() /* STUB: not implemented */; }

  explicit BitVectorEncoder(const MutableCompressedList& result)
      : bits_(result.bits),
        skipPointers_(result.skipPointers),
        forwardPointers_(result.forwardPointers),
        result_(result) { __builtin_trap() /* STUB: not implemented */; }

  BitVectorEncoder(size_t size, ValueType upperBound)
      : BitVectorEncoder(
            Layout::fromUpperBoundAndSize(upperBound, size).allocList()) { __builtin_trap() /* STUB: not implemented */; }

  void add(ValueType value) { __builtin_trap() /* STUB: not implemented */; }

  const MutableCompressedList& finish() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  uint8_t* const bits_ = nullptr;
  uint8_t* const skipPointers_ = nullptr;
  uint8_t* const forwardPointers_ = nullptr;

  ValueType lastValue_ = -1;
  size_t size_ = 0;
  size_t skipPointersSize_ = 0;

  MutableCompressedList result_;
};

template <
    class Value,
    class SkipValue,
    size_t kSkipQuantum,
    size_t kForwardQuantum>
struct BitVectorEncoder<Value, SkipValue, kSkipQuantum, kForwardQuantum>::
    Layout {
  static Layout fromUpperBoundAndSize(size_t upperBound, size_t size) { __builtin_trap() /* STUB: not implemented */; }

  size_t bytes() const { __builtin_trap() /* STUB: not implemented */; }

  template <class Range>
  BitVectorCompressedListBase<typename Range::iterator> openList(
      Range& buf) const { __builtin_trap() /* STUB: not implemented */; }

  MutableCompressedList allocList() const { __builtin_trap() /* STUB: not implemented */; }

  size_t size = 0;
  size_t upperBound = 0;

  // Sizes in bytes.
  size_t bits = 0;
  size_t skipPointers = 0;
  size_t forwardPointers = 0;
};

template <
    class Encoder,
    class Instructions = instructions::Default,
    bool kUnchecked = false>
class BitVectorReader
    : detail::ForwardPointers<Encoder::forwardQuantum>,
      detail::SkipPointers<Encoder::skipQuantum> {
 public:
  using EncoderType = Encoder;
  using ValueType = typename Encoder::ValueType;
  // A bitvector can only be as large as its largest value.
  using SizeType = typename Encoder::ValueType;
  using SkipValueType = typename Encoder::SkipValueType;

  explicit BitVectorReader(const typename Encoder::CompressedList& list)
      : detail::ForwardPointers<Encoder::forwardQuantum>(list.forwardPointers),
        detail::SkipPointers<Encoder::skipQuantum>(list.skipPointers),
        bits_(list.bits),
        size_(list.size),
        upperBound_(kUnchecked || list.size == 0 ? 0 : list.upperBound) { __builtin_trap() /* STUB: not implemented */; }

  void reset() { __builtin_trap() /* STUB: not implemented */; }

  bool next() { __builtin_trap() /* STUB: not implemented */; }

  bool skip(SizeType n) { __builtin_trap() /* STUB: not implemented */; }

  template <bool kCanBeAtValue = true>
  bool skipTo(ValueType v) { __builtin_trap() /* STUB: not implemented */; }

  SizeType size() const { __builtin_trap() /* STUB: not implemented */; }

  bool valid() const { __builtin_trap() /* STUB: not implemented */; }

  SizeType position() const { __builtin_trap() /* STUB: not implemented */; }
  ValueType value() const { __builtin_trap() /* STUB: not implemented */; }

  bool jump(SizeType n) { __builtin_trap() /* STUB: not implemented */; }

  bool jumpTo(ValueType v) { __builtin_trap() /* STUB: not implemented */; }

  bool setDone() { __builtin_trap() /* STUB: not implemented */; }

 private:
  // Must hold kInvalidValue + 1 == 0.
  constexpr static ValueType kInvalidValue = -1;

  bool setValue(size_t inner) { __builtin_trap() /* STUB: not implemented */; }

  void reposition(size_t dest) { __builtin_trap() /* STUB: not implemented */; }

  constexpr static size_t kLinearScanThreshold = 4;

  const uint8_t* const bits_;
  uint64_t block_;
  SizeType outer_;
  SizeType position_;
  ValueType value_;

  const SizeType size_;
  const ValueType upperBound_;
};

} // namespace compression
} // namespace folly
