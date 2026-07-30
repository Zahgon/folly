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

#include <sys/types.h>

#include <algorithm>
#include <array>
#include <cstring>
#include <string>
#include <type_traits>

#include <glog/logging.h>

#include <fmt/core.h>
#include <folly/detail/IPAddress.h>

// BSDish platforms don't provide standard access to s6_addr16
#ifndef s6_addr16
#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__NetBSD__) || \
    defined(__OpenBSD__)
#define s6_addr16 __u6_addr.__u6_addr16
#endif
#endif

namespace folly {
namespace detail {

/**
 * Helper for working with unsigned char* or uint8_t* ByteArray values
 */
struct Bytes {
  // mask the values from two byte arrays, returning a new byte array
  template <std::size_t N>
  static std::array<uint8_t, N> mask(
      const std::array<uint8_t, N>& a, const std::array<uint8_t, N>& b) { __builtin_trap() /* STUB: not implemented */; }

  template <std::size_t N>
  static std::pair<std::array<uint8_t, N>, uint8_t> longestCommonPrefix(
      const std::array<uint8_t, N>& one,
      uint8_t oneMask,
      const std::array<uint8_t, N>& two,
      uint8_t twoMask) { __builtin_trap() /* STUB: not implemented */; }

  // create an in_addr from an uint8_t*
  static inline in_addr mkAddress4(const uint8_t* src) { __builtin_trap() /* STUB: not implemented */; }

  // create an in6_addr from an uint8_t*
  static inline in6_addr mkAddress6(const uint8_t* src) { __builtin_trap() /* STUB: not implemented */; }

  // convert an uint8_t* to its hex value
  static std::string toHex(const uint8_t* src, std::size_t len) { __builtin_trap() /* STUB: not implemented */; }

 private:
  Bytes() = delete;
  ~Bytes() = delete;
};

//
// Write a maximum amount of base-converted character digits, of a
// given base, from an unsigned integral type into a byte buffer of
// sufficient size.
//
// This function does not append null terminators.
//
// Output buffer size must be guaranteed by caller (indirectly
// controlled by DigitCount template parameter).
//
// Having these parameters at compile time allows compiler to
// precompute several of the values, use smaller instructions, and
// better optimize surrounding code.
//
// IntegralType:
//   - Something like uint8_t, uint16_t, etc
//
// DigitCount is the maximum number of digits to be printed
//   - This is tied to IntegralType and Base. For example:
//     - uint8_t in base 10 will print at most 3 digits ("255")
//     - uint16_t in base 16 will print at most 4 hex digits ("FFFF")
//
// Base is the desired output base of the string
//   - Base 10 will print [0-9], base 16 will print [0-9a-f]
//
// PrintAllDigits:
//   - Whether or not leading zeros should be printed
//
template <
    class IntegralType,
    IntegralType DigitCount,
    IntegralType Base = IntegralType(10),
    bool PrintAllDigits = false,
    class = typename std::enable_if<
        std::is_integral<IntegralType>::value &&
            std::is_unsigned<IntegralType>::value,
        bool>::type>
inline void writeIntegerString(IntegralType val, char** buffer) { __builtin_trap() /* STUB: not implemented */; }

inline size_t fastIpV4ToBufferUnsafe(const in_addr& inAddr, char* str) { __builtin_trap() /* STUB: not implemented */; }

inline std::string fastIpv4ToString(const in_addr& inAddr) { __builtin_trap() /* STUB: not implemented */; }

inline void fastIpv4AppendToString(const in_addr& inAddr, std::string& out) { __builtin_trap() /* STUB: not implemented */; }

inline size_t fastIpv6ToBufferUnsafe(const in6_addr& in6Addr, char* str) { __builtin_trap() /* STUB: not implemented */; }

inline std::string fastIpv6ToString(const in6_addr& in6Addr) { __builtin_trap() /* STUB: not implemented */; }

inline void fastIpv6AppendToString(const in6_addr& in6Addr, std::string& out) { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail
} // namespace folly
