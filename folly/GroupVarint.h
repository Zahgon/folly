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

#include <cstdint>
#include <limits>

#include <glog/logging.h>

#include <folly/Portability.h>
#include <folly/Range.h>
#include <folly/detail/GroupVarintDetail.h>
#include <folly/lang/Bits.h>
#include <folly/portability/Builtins.h>

#if !defined(__GNUC__) && !defined(_MSC_VER)
#error GroupVarint.h requires GCC or MSVC
#endif

#if FOLLY_X64 || defined(__i386__) || FOLLY_PPC64 || FOLLY_AARCH64 || \
    FOLLY_RISCV64
#define FOLLY_HAVE_GROUP_VARINT 1
#else
#define FOLLY_HAVE_GROUP_VARINT 0
#endif

#if FOLLY_HAVE_GROUP_VARINT

#if FOLLY_SSE >= 4
#include <nmmintrin.h>
namespace folly {
namespace detail {
extern const std::array<std::array<std::uint32_t, 4>, 256> groupVarintSSEMasks;
} // namespace detail
} // namespace folly
#endif

namespace folly {
namespace detail {
extern const std::array<std::uint8_t, 256> groupVarintLengths;
} // namespace detail
} // namespace folly

namespace folly {

template <typename T>
class GroupVarint;

/**
 * GroupVarint encoding for 32-bit values.
 *
 * Encodes 4 32-bit integers at once, each using 1-4 bytes depending on size.
 * There is one byte of overhead.  (The first byte contains the lengths of
 * the four integers encoded as two bits each; 00=1 byte .. 11=4 bytes)
 *
 * This implementation assumes little-endian and does unaligned 32-bit
 * accesses, so it's basically not portable outside of the x86[_64] world.
 */
template <>
class GroupVarint<uint32_t> : public detail::GroupVarintBase<uint32_t> {
 public:
  /**
   * Return the number of bytes used to encode these four values.
   */
  static size_t size(uint32_t a, uint32_t b, uint32_t c, uint32_t d) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Return the number of bytes used to encode four uint32_t values stored
   * at consecutive positions in an array.
   */
  static size_t size(const uint32_t* p) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Return the number of bytes used to encode count (<= 4) values.
   * If you clip a buffer after these many bytes, you can still decode
   * the first "count" values correctly (if the remaining size() -
   * partialSize() bytes are filled with garbage).
   */
  static size_t partialSize(const type* p, size_t count) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Return the number of values from *p that are valid from an encoded
   * buffer of size bytes.
   */
  static size_t partialCount(const char* p, size_t size) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Given a pointer to the beginning of an GroupVarint32-encoded block,
   * return the number of bytes used by the encoding.
   */
  static size_t encodedSize(const char* p) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Encode four uint32_t values into the buffer pointed-to by p, and return
   * the next position in the buffer (that is, one character past the last
   * encoded byte).  p needs to have at least size()+4 bytes available.
   */
  static char* encode(char* p, uint32_t a, uint32_t b, uint32_t c, uint32_t d) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Encode four uint32_t values from the array pointed-to by src into the
   * buffer pointed-to by p, similar to encode(p,a,b,c,d) above.
   */
  static char* encode(char* p, const uint32_t* src) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Decode four uint32_t values from a buffer, and return the next position
   * in the buffer (that is, one character past the last encoded byte).
   * The buffer needs to have at least 3 extra bytes available (they
   * may be read but ignored).
   */
  static const char* decode_simple(
      const char* p, uint32_t* a, uint32_t* b, uint32_t* c, uint32_t* d) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Decode four uint32_t values from a buffer and store them in the array
   * pointed-to by dest, similar to decode(p,a,b,c,d) above.
   */
  static const char* decode_simple(const char* p, uint32_t* dest) { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_SSE >= 4
  /**
   * Just like the non-SSSE3 decode below, but with the additional constraint
   * that we must be able to read at least 17 bytes from the input pointer, p.
   */
  static const char* decode(const char* p, uint32_t* dest) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Just like decode_simple, but with the additional constraint that
   * we must be able to read at least 17 bytes from the input pointer, p.
   */
  static const char* decode(
      const char* p, uint32_t* a, uint32_t* b, uint32_t* c, uint32_t* d) { __builtin_trap() /* STUB: not implemented */; }

#else // FOLLY_SSE >= 4
  static const char* decode(
      const char* p, uint32_t* a, uint32_t* b, uint32_t* c, uint32_t* d) { __builtin_trap() /* STUB: not implemented */; }

  static const char* decode(const char* p, uint32_t* dest) { __builtin_trap() /* STUB: not implemented */; }
#endif // FOLLY_SSE >= 4

 private:
  static uint8_t key(uint32_t x) { __builtin_trap() /* STUB: not implemented */; }
  static size_t b0key(size_t x) { __builtin_trap() /* STUB: not implemented */; }
  static size_t b1key(size_t x) { __builtin_trap() /* STUB: not implemented */; }
  static size_t b2key(size_t x) { __builtin_trap() /* STUB: not implemented */; }
  static size_t b3key(size_t x) { __builtin_trap() /* STUB: not implemented */; }

  static const uint32_t kMask[];
};

/**
 * GroupVarint encoding for 64-bit values.
 *
 * Encodes 5 64-bit integers at once, each using 1-8 bytes depending on size.
 * There are two bytes of overhead.  (The first two bytes contain the lengths
 * of the five integers encoded as three bits each; 000=1 byte .. 111 = 8 bytes)
 *
 * This implementation assumes little-endian and does unaligned 64-bit
 * accesses, so it's basically not portable outside of the x86[_64] world.
 */
template <>
class GroupVarint<uint64_t> : public detail::GroupVarintBase<uint64_t> {
 public:
  /**
   * Return the number of bytes used to encode these five values.
   */
  static size_t size(
      uint64_t a, uint64_t b, uint64_t c, uint64_t d, uint64_t e) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Return the number of bytes used to encode five uint64_t values stored
   * at consecutive positions in an array.
   */
  static size_t size(const uint64_t* p) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Return the number of bytes used to encode count (<= 4) values.
   * If you clip a buffer after these many bytes, you can still decode
   * the first "count" values correctly (if the remaining size() -
   * partialSize() bytes are filled with garbage).
   */
  static size_t partialSize(const type* p, size_t count) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Return the number of values from *p that are valid from an encoded
   * buffer of size bytes.
   */
  static size_t partialCount(const char* p, size_t size) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Given a pointer to the beginning of an GroupVarint64-encoded block,
   * return the number of bytes used by the encoding.
   */
  static size_t encodedSize(const char* p) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Encode five uint64_t values into the buffer pointed-to by p, and return
   * the next position in the buffer (that is, one character past the last
   * encoded byte).  p needs to have at least size()+8 bytes available.
   */
  static char* encode(
      char* p, uint64_t a, uint64_t b, uint64_t c, uint64_t d, uint64_t e) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Encode five uint64_t values from the array pointed-to by src into the
   * buffer pointed-to by p, similar to encode(p,a,b,c,d,e) above.
   */
  static char* encode(char* p, const uint64_t* src) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Decode five uint64_t values from a buffer, and return the next position
   * in the buffer (that is, one character past the last encoded byte).
   * The buffer needs to have at least 7 bytes available (they may be read
   * but ignored).
   */
  static const char* decode(
      const char* p,
      uint64_t* a,
      uint64_t* b,
      uint64_t* c,
      uint64_t* d,
      uint64_t* e) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Decode five uint64_t values from a buffer and store them in the array
   * pointed-to by dest, similar to decode(p,a,b,c,d,e) above.
   */
  static const char* decode(const char* p, uint64_t* dest) { __builtin_trap() /* STUB: not implemented */; }

 private:
  enum { kHeaderBytes = 2 };

  static uint8_t key(uint64_t x) { __builtin_trap() /* STUB: not implemented */; }

  static uint8_t b0key(uint16_t x) { __builtin_trap() /* STUB: not implemented */; }
  static uint8_t b1key(uint16_t x) { __builtin_trap() /* STUB: not implemented */; }
  static uint8_t b2key(uint16_t x) { __builtin_trap() /* STUB: not implemented */; }
  static uint8_t b3key(uint16_t x) { __builtin_trap() /* STUB: not implemented */; }
  static uint8_t b4key(uint16_t x) { __builtin_trap() /* STUB: not implemented */; }

  static const uint64_t kMask[];
};

using GroupVarint32 = GroupVarint<uint32_t>;
using GroupVarint64 = GroupVarint<uint64_t>;

/**
 * Simplify use of GroupVarint* for the case where data is available one
 * entry at a time (instead of one group at a time).  Handles buffering
 * and an incomplete last chunk.
 *
 * Output is a function object that accepts character ranges:
 * out(StringPiece) appends the given character range to the output.
 */
template <class T, class Output>
class GroupVarintEncoder {
 public:
  using Base = GroupVarint<T>;
  using type = T;

  explicit GroupVarintEncoder(Output out) : out_(out), count_(0) { __builtin_trap() /* STUB: not implemented */; }

  ~GroupVarintEncoder() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Add a value to the encoder.
   */
  void add(type val) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Finish encoding, flushing any buffered values if necessary.
   * After finish(), the encoder is immediately ready to encode more data
   * to the same output.
   */
  void finish() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Return the appender that was used.
   */
  Output& output() { __builtin_trap() /* STUB: not implemented */; }
  const Output& output() const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Reset the encoder, disregarding any state (except what was already
   * flushed to the output, of course).
   */
  void clear() { __builtin_trap() /* STUB: not implemented */; }

 private:
  Output out_;
  char tmp_[Base::kMaxSize];
  type buf_[Base::kGroupSize];
  size_t count_;
};

/**
 * Simplify use of GroupVarint* for the case where the last group in the
 * input may be incomplete (but the exact size of the input is known).
 * Allows for extracting values one at a time.
 */
template <typename T>
class GroupVarintDecoder {
 public:
  using Base = GroupVarint<T>;
  using type = T;

  GroupVarintDecoder() = default;

  explicit GroupVarintDecoder(StringPiece data, size_t maxCount = (size_t)-1)
      : rrest_(data.end()),
        p_(data.data()),
        end_(data.end()),
        limit_(end_),
        pos_(0),
        count_(0),
        remaining_(maxCount) { __builtin_trap() /* STUB: not implemented */; }

  void reset(StringPiece data, size_t maxCount = (size_t)-1) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Read and return the next value.
   */
  bool next(type* val) { __builtin_trap() /* STUB: not implemented */; }

  StringPiece rest() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  const char* rrest_;
  const char* p_;
  const char* end_;
  const char* limit_;
  char tmp_[2 * Base::kMaxSize];
  type buf_[Base::kGroupSize];
  size_t pos_;
  size_t count_;
  size_t remaining_;
};

using GroupVarint32Decoder = GroupVarintDecoder<uint32_t>;
using GroupVarint64Decoder = GroupVarintDecoder<uint64_t>;

} // namespace folly

#endif // FOLLY_HAVE_GROUP_VARINT
