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

#include <folly/IPAddressV6.h>

#include <algorithm>
#include <ostream>
#include <string>

#include <fmt/core.h>

#include <folly/IPAddress.h>
#include <folly/IPAddressV4.h>
#include <folly/MacAddress.h>
#include <folly/ScopeGuard.h>
#include <folly/String.h>
#include <folly/detail/IPAddressSource.h>

#ifdef _WIN32
// Because of the massive pain that is libnl, this can't go into the socket
// portability header as you can't include <linux/if.h> and <net/if.h> in
// the same translation unit without getting errors -_-...
#include <iphlpapi.h> // @manual
#include <ntddndis.h> // @manual

// Alias the max size of an interface name to what posix expects.
#define IFNAMSIZ IF_NAMESIZE
#else
#include <net/if.h>
#endif

using std::ostream;
using std::string;

namespace folly {

// public static const
const uint32_t IPAddressV6::PREFIX_TEREDO = 0x20010000;
const uint32_t IPAddressV6::PREFIX_6TO4 = 0x2002;

// free functions
size_t hash_value(const IPAddressV6& addr) { __builtin_trap() /* STUB: not implemented */; }
ostream& operator<<(ostream& os, const IPAddressV6& addr) { __builtin_trap() /* STUB: not implemented */; }
void toAppend(IPAddressV6 addr, string* result) { __builtin_trap() /* STUB: not implemented */; }
void toAppend(IPAddressV6 addr, fbstring* result) { __builtin_trap() /* STUB: not implemented */; }

bool IPAddressV6::validate(StringPiece ip) noexcept { __builtin_trap() /* STUB: not implemented */; }

// public default constructor
IPAddressV6::IPAddressV6() = default;

// public string constructor
IPAddressV6::IPAddressV6(StringPiece addr) { __builtin_trap() /* STUB: not implemented */; }

Expected<IPAddressV6, IPAddressFormatError> IPAddressV6::tryFromString(
    StringPiece str) noexcept { __builtin_trap() /* STUB: not implemented */; }

// in6_addr constructor
IPAddressV6::IPAddressV6(const in6_addr& src) noexcept : addr_(src) { __builtin_trap() /* STUB: not implemented */; }

// sockaddr_in6 constructor
IPAddressV6::IPAddressV6(const sockaddr_in6& src) noexcept
    : addr_(src.sin6_addr), scope_(uint16_t(src.sin6_scope_id)) { __builtin_trap() /* STUB: not implemented */; }

// ByteArray16 constructor
IPAddressV6::IPAddressV6(const ByteArray16& src) noexcept : addr_(src) { __builtin_trap() /* STUB: not implemented */; }

// link-local constructor
IPAddressV6::IPAddressV6(LinkLocalTag, MacAddress mac) : addr_(mac) { __builtin_trap() /* STUB: not implemented */; }

IPAddressV6::AddressStorage::AddressStorage(MacAddress mac) { __builtin_trap() /* STUB: not implemented */; }

Optional<MacAddress> IPAddressV6::getMacAddressFromLinkLocal() const { __builtin_trap() /* STUB: not implemented */; }

Optional<MacAddress> IPAddressV6::getMacAddressFromEUI64() const { __builtin_trap() /* STUB: not implemented */; }

IPAddressV6 IPAddressV6::fromBinary(ByteRange bytes) { __builtin_trap() /* STUB: not implemented */; }

Expected<IPAddressV6, IPAddressFormatError> IPAddressV6::tryFromBinary(
    ByteRange bytes) noexcept { __builtin_trap() /* STUB: not implemented */; }

Expected<Unit, IPAddressFormatError> IPAddressV6::trySetFromBinary(
    ByteRange bytes) noexcept { __builtin_trap() /* STUB: not implemented */; }

// static
IPAddressV6 IPAddressV6::fromInverseArpaName(const std::string& arpaname) { __builtin_trap() /* STUB: not implemented */; }

// public
IPAddressV4 IPAddressV6::createIPv4() const { __builtin_trap() /* STUB: not implemented */; }

// convert two uint8_t bytes into a uint16_t as hibyte.lobyte
static inline uint16_t unpack(uint8_t lobyte, uint8_t hibyte) { __builtin_trap() /* STUB: not implemented */; }

// given a src string, unpack count*2 bytes into dest
// dest must have as much storage as count
static inline void unpackInto(
    const unsigned char* src, uint16_t* dest, size_t count) { __builtin_trap() /* STUB: not implemented */; }

// public
IPAddressV4 IPAddressV6::getIPv4For6To4() const { __builtin_trap() /* STUB: not implemented */; }

// public
bool IPAddressV6::isIPv4Mapped() const { __builtin_trap() /* STUB: not implemented */; }

// public
IPAddressV6::Type IPAddressV6::type() const { __builtin_trap() /* STUB: not implemented */; }

// public
string IPAddressV6::toJson() const { __builtin_trap() /* STUB: not implemented */; }

// public
size_t IPAddressV6::hash() const { __builtin_trap() /* STUB: not implemented */; }

// public
bool IPAddressV6::inSubnet(StringPiece cidrNetwork) const { __builtin_trap() /* STUB: not implemented */; }

// public
bool IPAddressV6::inSubnetWithMask(
    const IPAddressV6& subnet, const ByteArray16& cidrMask) const { __builtin_trap() /* STUB: not implemented */; }

// public
bool IPAddressV6::isLoopback() const { __builtin_trap() /* STUB: not implemented */; }

bool IPAddressV6::isRoutable() const { __builtin_trap() /* STUB: not implemented */; }

bool IPAddressV6::isLinkLocalBroadcast() const { __builtin_trap() /* STUB: not implemented */; }

// public
bool IPAddressV6::isPrivate() const { __builtin_trap() /* STUB: not implemented */; }

// public
bool IPAddressV6::isLinkLocal() const { __builtin_trap() /* STUB: not implemented */; }

bool IPAddressV6::isMulticast() const { __builtin_trap() /* STUB: not implemented */; }

uint8_t IPAddressV6::getMulticastFlags() const { __builtin_trap() /* STUB: not implemented */; }

uint8_t IPAddressV6::getMulticastScope() const { __builtin_trap() /* STUB: not implemented */; }

IPAddressV6 IPAddressV6::getSolicitedNodeAddress() const { __builtin_trap() /* STUB: not implemented */; }

// public
IPAddressV6 IPAddressV6::mask(size_t numBits) const { __builtin_trap() /* STUB: not implemented */; }

// public
string IPAddressV6::str() const { __builtin_trap() /* STUB: not implemented */; }

// public
string IPAddressV6::toFullyQualified() const { __builtin_trap() /* STUB: not implemented */; }

// public
void IPAddressV6::toFullyQualifiedAppend(std::string& out) const { __builtin_trap() /* STUB: not implemented */; }

// public
string IPAddressV6::toInverseArpaName() const { __builtin_trap() /* STUB: not implemented */; }

// public
uint8_t IPAddressV6::getNthMSByte(size_t byteIndex) const { __builtin_trap() /* STUB: not implemented */; }

// protected
ByteArray16 IPAddressV6::fetchMask(size_t numBits) { __builtin_trap() /* STUB: not implemented */; }

// public static
CIDRNetworkV6 IPAddressV6::longestCommonPrefix(
    const CIDRNetworkV6& one, const CIDRNetworkV6& two) { __builtin_trap() /* STUB: not implemented */; }

// protected
bool IPAddressV6::inBinarySubnet(
    const std::array<uint8_t, 2> addr, size_t numBits) const { __builtin_trap() /* STUB: not implemented */; }
} // namespace folly
