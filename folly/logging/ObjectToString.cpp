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

#include <folly/logging/ObjectToString.h>

#include <folly/Demangle.h>

namespace {

void appendHexdump(std::string& str, const uint8_t* data, size_t length) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

namespace folly {
namespace logging {
namespace detail {

void appendRawObjectInfo(
    std::string& result,
    const std::type_info* type,
    const uint8_t* data,
    size_t length) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail
} // namespace logging
} // namespace folly
