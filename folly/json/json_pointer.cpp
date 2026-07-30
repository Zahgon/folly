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

#include <folly/json/json_pointer.h>

#include <folly/String.h>

namespace folly {

// static, public
Expected<json_pointer, json_pointer::parse_error> json_pointer::try_parse(
    StringPiece const str) { __builtin_trap() /* STUB: not implemented */; }

// static, public
json_pointer json_pointer::parse(StringPiece const str) { __builtin_trap() /* STUB: not implemented */; }

bool json_pointer::is_prefix_of(json_pointer const& other) const noexcept { __builtin_trap() /* STUB: not implemented */; }

std::vector<std::string> const& json_pointer::tokens() const { __builtin_trap() /* STUB: not implemented */; }

// private
json_pointer::json_pointer(std::vector<std::string> tokens) noexcept
    : tokens_{std::move(tokens)} { __builtin_trap() /* STUB: not implemented */; }

// private, static
bool json_pointer::unescape(std::string& str) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
