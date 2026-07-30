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

#include <folly/MacAddress.h>

#include <cassert>
#include <ostream>

#include <folly/Exception.h>
#include <folly/Format.h>
#include <folly/IPAddressV6.h>
#include <folly/String.h>

using std::invalid_argument;
using std::string;

namespace folly {

const MacAddress MacAddress::BROADCAST{Endian::big(uint64_t(0xffffffffffffU))};
const MacAddress MacAddress::ZERO;

MacAddress::MacAddress(StringPiece str) { __builtin_trap() /* STUB: not implemented */; }

MacAddress MacAddress::createMulticast(IPAddressV6 v6addr) { __builtin_trap() /* STUB: not implemented */; }

string MacAddress::toString() const { __builtin_trap() /* STUB: not implemented */; }

Expected<Unit, MacAddressFormatError> MacAddress::trySetFromString(
    StringPiece value) { __builtin_trap() /* STUB: not implemented */; }

void MacAddress::setFromString(StringPiece value) { __builtin_trap() /* STUB: not implemented */; }

Expected<Unit, MacAddressFormatError> MacAddress::trySetFromBinary(
    ByteRange value) { __builtin_trap() /* STUB: not implemented */; }

void MacAddress::setFromBinary(ByteRange value) { __builtin_trap() /* STUB: not implemented */; }

template <typename OnError>
Expected<Unit, MacAddressFormatError> MacAddress::setFromString(
    StringPiece str, OnError err) { __builtin_trap() /* STUB: not implemented */; }

template <typename OnError>
Expected<Unit, MacAddressFormatError> MacAddress::setFromBinary(
    ByteRange value, OnError err) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, MacAddress address) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
