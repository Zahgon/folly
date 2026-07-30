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

#include <folly/io/SocketOptionValue.h>

#include <ostream>

namespace folly {

int SocketOptionValue::asInt() const { __builtin_trap() /* STUB: not implemented */; }

const std::string& SocketOptionValue::asString() const { __builtin_trap() /* STUB: not implemented */; }

bool SocketOptionValue::hasInt() const { __builtin_trap() /* STUB: not implemented */; }

bool SocketOptionValue::hasString() const { __builtin_trap() /* STUB: not implemented */; }

std::string SocketOptionValue::toString() const { __builtin_trap() /* STUB: not implemented */; }

bool operator==(const SocketOptionValue& lhs, const SocketOptionValue& rhs) { __builtin_trap() /* STUB: not implemented */; }

bool operator==(const SocketOptionValue& lhs, int rhs) { __builtin_trap() /* STUB: not implemented */; }

bool operator==(const SocketOptionValue& lhs, const std::string& rhs) { __builtin_trap() /* STUB: not implemented */; }

bool operator!=(const SocketOptionValue& lhs, const SocketOptionValue& rhs) { __builtin_trap() /* STUB: not implemented */; }

bool operator!=(const SocketOptionValue& lhs, int rhs) { __builtin_trap() /* STUB: not implemented */; }

bool operator!=(const SocketOptionValue& lhs, const std::string& rhs) { __builtin_trap() /* STUB: not implemented */; }

void toAppend(const SocketOptionValue& val, std::string* result) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const SocketOptionValue& val) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
