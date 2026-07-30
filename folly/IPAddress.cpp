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

#include <folly/IPAddress.h>

#include <compare>
#include <limits>
#include <ostream>
#include <string>
#include <vector>

#include <fmt/core.h>

#include <folly/String.h>
#include <folly/detail/IPAddressSource.h>
#include <folly/small_vector.h>

using std::ostream;
using std::string;
using std::vector;

namespace folly {

// free functions
size_t hash_value(const IPAddress& addr) { __builtin_trap() /* STUB: not implemented */; }
ostream& operator<<(ostream& os, const IPAddress& addr) { __builtin_trap() /* STUB: not implemented */; }
void toAppend(IPAddress addr, string* result) { __builtin_trap() /* STUB: not implemented */; }
void toAppend(IPAddress addr, fbstring* result) { __builtin_trap() /* STUB: not implemented */; }

bool IPAddress::validate(StringPiece ip) noexcept { __builtin_trap() /* STUB: not implemented */; }

// public static
IPAddressV4 IPAddress::createIPv4(const IPAddress& addr) { __builtin_trap() /* STUB: not implemented */; }

// public static
IPAddressV6 IPAddress::createIPv6(const IPAddress& addr) { __builtin_trap() /* STUB: not implemented */; }

namespace {

auto splitIpSlashCidr(StringPiece ipSlashCidr) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

// public static
CIDRNetwork IPAddress::createNetwork(
    StringPiece ipSlashCidr,
    int defaultCidr, /* = -1 */
    bool applyMask /* = true */) { __builtin_trap() /* STUB: not implemented */; }

// public static
Expected<CIDRNetwork, CIDRNetworkError> IPAddress::tryCreateNetwork(
    StringPiece ipSlashCidr, int defaultCidr, bool applyMask) { __builtin_trap() /* STUB: not implemented */; }

// public static
std::string IPAddress::networkToString(const CIDRNetwork& network) { __builtin_trap() /* STUB: not implemented */; }

// public static
IPAddress IPAddress::fromBinary(ByteRange bytes) { __builtin_trap() /* STUB: not implemented */; }

Expected<IPAddress, IPAddressFormatError> IPAddress::tryFromBinary(
    ByteRange bytes) noexcept { __builtin_trap() /* STUB: not implemented */; }

// public static
IPAddress IPAddress::fromLong(uint32_t src) { __builtin_trap() /* STUB: not implemented */; }
IPAddress IPAddress::fromLongHBO(uint32_t src) { __builtin_trap() /* STUB: not implemented */; }

// default constructor
IPAddress::IPAddress() : addr_(), family_(AF_UNSPEC) { __builtin_trap() /* STUB: not implemented */; }

// public string constructor
IPAddress::IPAddress(StringPiece str) : addr_(), family_(AF_UNSPEC) { __builtin_trap() /* STUB: not implemented */; }

Expected<IPAddress, IPAddressFormatError> IPAddress::tryFromString(
    StringPiece str) noexcept { __builtin_trap() /* STUB: not implemented */; }

// public sockaddr constructor
IPAddress::IPAddress(const sockaddr* addr) : addr_(), family_(AF_UNSPEC) { __builtin_trap() /* STUB: not implemented */; }

folly::Expected<IPAddress, IPAddressFormatError> IPAddress::tryFromSockAddr(
    const sockaddr* addr) noexcept { __builtin_trap() /* STUB: not implemented */; }

// public ipv4 constructor
IPAddress::IPAddress(const IPAddressV4 ipV4Addr) noexcept
    : addr_(ipV4Addr), family_(AF_INET) { __builtin_trap() /* STUB: not implemented */; }

// public ipv4 constructor
IPAddress::IPAddress(const in_addr ipV4Addr) noexcept
    : addr_(IPAddressV4(ipV4Addr)), family_(AF_INET) { __builtin_trap() /* STUB: not implemented */; }

// public ipv6 constructor
IPAddress::IPAddress(const IPAddressV6& ipV6Addr) noexcept
    : addr_(ipV6Addr), family_(AF_INET6) { __builtin_trap() /* STUB: not implemented */; }

// public ipv6 constructor
IPAddress::IPAddress(const in6_addr& ipV6Addr) noexcept
    : addr_(IPAddressV6(ipV6Addr)), family_(AF_INET6) { __builtin_trap() /* STUB: not implemented */; }

// Assign from V4 address
IPAddress& IPAddress::operator=(const IPAddressV4& ipv4_addr) noexcept { __builtin_trap() /* STUB: not implemented */; }

// Assign from V6 address
IPAddress& IPAddress::operator=(const IPAddressV6& ipv6_addr) noexcept { __builtin_trap() /* STUB: not implemented */; }

// public
bool IPAddress::inSubnet(StringPiece cidrNetwork) const { __builtin_trap() /* STUB: not implemented */; }

// public
bool IPAddress::inSubnet(const IPAddress& subnet, uint8_t cidr) const { __builtin_trap() /* STUB: not implemented */; }

// public
bool IPAddress::inSubnetWithMask(
    const IPAddress& subnet, ByteRange mask) const { __builtin_trap() /* STUB: not implemented */; }

uint8_t IPAddress::getNthMSByte(size_t byteIndex) const { __builtin_trap() /* STUB: not implemented */; }

// public
bool operator==(const IPAddress& addr1, const IPAddress& addr2) { __builtin_trap() /* STUB: not implemented */; }

namespace {
std::strong_ordering compareV6(
    const IPAddressV6& a, const IPAddressV6& b) noexcept { __builtin_trap() /* STUB: not implemented */; }
} // namespace

std::strong_ordering operator<=>(
    const IPAddress& addr1, const IPAddress& addr2) noexcept { __builtin_trap() /* STUB: not implemented */; }

CIDRNetwork IPAddress::longestCommonPrefix(
    const CIDRNetwork& one, const CIDRNetwork& two) { __builtin_trap() /* STUB: not implemented */; }

// clang-format off
[[noreturn]] void IPAddress::asV4Throw() const { __builtin_trap() /* STUB: not implemented */; }

[[noreturn]] void IPAddress::asV6Throw() const { __builtin_trap() /* STUB: not implemented */; }
// clang-format on

} // namespace folly
