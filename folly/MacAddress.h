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

#include <compare>
#include <iosfwd>

#include <folly/Conv.h>
#include <folly/CppAttributes.h>
#include <folly/Expected.h>
#include <folly/Range.h>
#include <folly/Unit.h>
#include <folly/lang/Bits.h>

namespace folly {

class IPAddressV6;

enum class MacAddressFormatError {
  Invalid,
};

/*
 * MacAddress represents an IEEE 802 MAC address.
 */
class MacAddress {
 public:
  static constexpr size_t SIZE = 6;
  static const MacAddress BROADCAST;
  static const MacAddress ZERO;

  /*
   * Construct a zero-initialized MacAddress.
   */
  MacAddress() { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Parse a MacAddress from a human-readable string.
   * The string must contain 6 one- or two-digit hexadecimal
   * numbers, separated by dashes or colons.
   * Examples: 00:02:C9:C8:F9:68 or 0-2-c9-c8-f9-68
   */
  explicit MacAddress(StringPiece str);

  static Expected<MacAddress, MacAddressFormatError> tryFromString(
      StringPiece value) { __builtin_trap() /* STUB: not implemented */; }
  static MacAddress fromString(StringPiece value) { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Construct a MAC address from its 6-byte binary value
   */
  static Expected<MacAddress, MacAddressFormatError> tryFromBinary(
      ByteRange value) { __builtin_trap() /* STUB: not implemented */; }
  static MacAddress fromBinary(ByteRange value) { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Construct a MacAddress from a uint64_t in network byte order.
   *
   * The first two bytes are ignored, and the MAC address is taken from the
   * latter 6 bytes.
   *
   * This is a static method rather than a constructor to avoid confusion
   * between host and network byte order constructors.
   */
  static MacAddress fromNBO(uint64_t value) { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Construct a MacAddress from a uint64_t in host byte order.
   *
   * The most significant two bytes are ignored, and the MAC address is taken
   * from the least significant 6 bytes.
   *
   * This is a static method rather than a constructor to avoid confusion
   * between host and network byte order constructors.
   */
  static MacAddress fromHBO(uint64_t value) { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Construct the multicast MacAddress for the specified multicast IPv6
   * address.
   */
  static MacAddress createMulticast(IPAddressV6 addr);

  /*
   * Get a pointer to the MAC address' binary value.
   *
   * The returned value points to internal storage inside the MacAddress
   * object.  It is only valid as long as the MacAddress, and its contents may
   * change if the MacAddress is updated.
   */
  const uint8_t* bytes() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return bytes_ + 2;
  }

  /*
   * Return the address as a uint64_t, in network byte order.
   *
   * The first two bytes will be 0, and the subsequent 6 bytes will contain
   * the address in network byte order.
   */
  uint64_t u64NBO() const { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Return the address as a uint64_t, in host byte order.
   *
   * The two most significant bytes will be 0, and the remaining 6 bytes will
   * contain the address.  The most significant of these 6 bytes will contain
   * the first byte that appear on the wire, and the least significant byte
   * will contain the last byte.
   */
  uint64_t u64HBO() const { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Return a human-readable representation of the MAC address.
   */
  std::string toString() const;

  /*
   * Update the current MacAddress object from a human-readable string.
   */
  Expected<Unit, MacAddressFormatError> trySetFromString(StringPiece value);
  void setFromString(StringPiece value);
  void parse(StringPiece str) { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Update the current MacAddress object from a 6-byte binary representation.
   */
  Expected<Unit, MacAddressFormatError> trySetFromBinary(ByteRange value);
  void setFromBinary(ByteRange value);

  bool isBroadcast() const { __builtin_trap() /* STUB: not implemented */; }
  bool isMulticast() const { __builtin_trap() /* STUB: not implemented */; }
  bool isUnicast() const { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Return true if this MAC address is locally administered.
   *
   * Locally administered addresses are assigned by the local network
   * administrator, and are not guaranteed to be globally unique.  (It is
   * similar to IPv4's private address space.)
   *
   * Note that isLocallyAdministered() will return true for the broadcast
   * address, since it has the locally administered bit set.
   */
  bool isLocallyAdministered() const { __builtin_trap() /* STUB: not implemented */; }

  // Comparison operators.

  bool operator==(const MacAddress& other) const { __builtin_trap() /* STUB: not implemented */; }

  bool operator!=(const MacAddress& other) const { __builtin_trap() /* STUB: not implemented */; }

  auto operator<=>(const MacAddress& other) const noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  explicit MacAddress(uint64_t valueNBO) { __builtin_trap() /* STUB: not implemented */; }

  template <typename OnError>
  Expected<Unit, MacAddressFormatError> setFromString(
      StringPiece value, OnError err);

  template <typename OnError>
  Expected<Unit, MacAddressFormatError> setFromBinary(
      ByteRange value, OnError err);

  /* We store the 6 bytes starting at bytes_[2] (most significant)
     through bytes_[7] (least).
     bytes_[0] and bytes_[1] are always equal to 0 to simplify comparisons.
  */
  unsigned char bytes_[8];

  inline uint64_t getByte(size_t index) const { __builtin_trap() /* STUB: not implemented */; }

  uint64_t packedBytes() const { __builtin_trap() /* STUB: not implemented */; }
};

/* Define toAppend() so to<string> will work */
template <class Tgt>
typename std::enable_if<IsSomeString<Tgt>::value>::type toAppend(
    MacAddress address, Tgt* result) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, MacAddress address);

} // namespace folly

namespace std {

// Provide an implementation for std::hash<MacAddress>
template <>
struct hash<folly::MacAddress> {
  size_t operator()(const folly::MacAddress& address) const { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace std
