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

#include <folly/IPAddressV4.h>

#include <ostream>
#include <string>

#include <fmt/core.h>

#include <folly/Conv.h>
#include <folly/IPAddress.h>
#include <folly/IPAddressV6.h>
#include <folly/String.h>
#include <folly/detail/IPAddressSource.h>

using std::ostream;
using std::string;

namespace folly {

// free functions
size_t hash_value(const IPAddressV4& addr) { __builtin_trap() /* STUB: not implemented */; }
ostream& operator<<(ostream& os, const IPAddressV4& addr) { __builtin_trap() /* STUB: not implemented */; }
void toAppend(IPAddressV4 addr, string* result) { __builtin_trap() /* STUB: not implemented */; }
void toAppend(IPAddressV4 addr, fbstring* result) { __builtin_trap() /* STUB: not implemented */; }

bool IPAddressV4::validate(StringPiece ip) noexcept { __builtin_trap() /* STUB: not implemented */; }

// public static
IPAddressV4 IPAddressV4::fromLong(uint32_t src) { __builtin_trap() /* STUB: not implemented */; }

IPAddressV4 IPAddressV4::fromLongHBO(uint32_t src) { __builtin_trap() /* STUB: not implemented */; }

// static public
uint32_t IPAddressV4::toLong(StringPiece ip) { __builtin_trap() /* STUB: not implemented */; }

// static public
uint32_t IPAddressV4::toLongHBO(StringPiece ip) { __builtin_trap() /* STUB: not implemented */; }

// public default constructor
IPAddressV4::IPAddressV4() = default;

// ByteArray4 constructor
IPAddressV4::IPAddressV4(const ByteArray4& src) noexcept : addr_(src) { __builtin_trap() /* STUB: not implemented */; }

// public string constructor
IPAddressV4::IPAddressV4(StringPiece addr) : addr_() { __builtin_trap() /* STUB: not implemented */; }

Expected<IPAddressV4, IPAddressFormatError> IPAddressV4::tryFromString(
    StringPiece str) noexcept { __builtin_trap() /* STUB: not implemented */; }

// in_addr constructor
IPAddressV4::IPAddressV4(const in_addr src) noexcept : addr_(src) { __builtin_trap() /* STUB: not implemented */; }

IPAddressV4 IPAddressV4::fromBinary(ByteRange bytes) { __builtin_trap() /* STUB: not implemented */; }

Expected<IPAddressV4, IPAddressFormatError> IPAddressV4::tryFromBinary(
    ByteRange bytes) noexcept { __builtin_trap() /* STUB: not implemented */; }

Expected<Unit, IPAddressFormatError> IPAddressV4::trySetFromBinary(
    ByteRange bytes) noexcept { __builtin_trap() /* STUB: not implemented */; }

// static
IPAddressV4 IPAddressV4::fromInverseArpaName(const std::string& arpaname) { __builtin_trap() /* STUB: not implemented */; }
IPAddressV6 IPAddressV4::createIPv6() const { __builtin_trap() /* STUB: not implemented */; }

// public
IPAddressV6 IPAddressV4::getIPv6For6To4() const { __builtin_trap() /* STUB: not implemented */; }

// public
string IPAddressV4::toJson() const { __builtin_trap() /* STUB: not implemented */; }

// public
bool IPAddressV4::inSubnet(StringPiece cidrNetwork) const { __builtin_trap() /* STUB: not implemented */; }

// public
bool IPAddressV4::inSubnetWithMask(
    const IPAddressV4& subnet, const ByteArray4 cidrMask) const { __builtin_trap() /* STUB: not implemented */; }

// public
bool IPAddressV4::isLoopback() const { __builtin_trap() /* STUB: not implemented */; }

// public
bool IPAddressV4::isLinkLocal() const { __builtin_trap() /* STUB: not implemented */; }

// public
bool IPAddressV4::isNonroutable() const { __builtin_trap() /* STUB: not implemented */; }

// public
bool IPAddressV4::isPrivate() const { __builtin_trap() /* STUB: not implemented */; }

// public
bool IPAddressV4::isMulticast() const { __builtin_trap() /* STUB: not implemented */; }

// public
IPAddressV4 IPAddressV4::mask(size_t numBits) const { __builtin_trap() /* STUB: not implemented */; }

// public
string IPAddressV4::str() const { __builtin_trap() /* STUB: not implemented */; }

// public
void IPAddressV4::toFullyQualifiedAppend(std::string& out) const { __builtin_trap() /* STUB: not implemented */; }

// public
string IPAddressV4::toInverseArpaName() const { __builtin_trap() /* STUB: not implemented */; }

// public
uint8_t IPAddressV4::getNthMSByte(size_t byteIndex) const { __builtin_trap() /* STUB: not implemented */; }
// protected
ByteArray4 IPAddressV4::fetchMask(size_t numBits) { __builtin_trap() /* STUB: not implemented */; }
// public static
CIDRNetworkV4 IPAddressV4::longestCommonPrefix(
    const CIDRNetworkV4& one, const CIDRNetworkV4& two) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
