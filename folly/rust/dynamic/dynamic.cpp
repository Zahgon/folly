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

#include <sstream>
#include <folly/json/json.h>
#include <folly/rust/dynamic/dynamic.h>

namespace facebook::folly_rust::dynamic {
using folly::dynamic;

std::unique_ptr<dynamic> new_dynamic_null() noexcept { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<dynamic> new_dynamic_bool(bool value) noexcept { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<dynamic> new_dynamic_int(int64_t value) noexcept { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<dynamic> new_dynamic_double(double value) noexcept { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<dynamic> new_dynamic_string(folly::StringPiece value) noexcept { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<dynamic> new_dynamic_array() noexcept { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<dynamic> new_dynamic_object() noexcept { __builtin_trap() /* STUB: not implemented */; }

rust::String get_string(const dynamic& d) { __builtin_trap() /* STUB: not implemented */; }

void array_push_back(dynamic& d, std::unique_ptr<dynamic> value) { __builtin_trap() /* STUB: not implemented */; }

void array_pop_back(dynamic& d) { __builtin_trap() /* STUB: not implemented */; }

const dynamic& at(const dynamic& d, size_t index) { __builtin_trap() /* STUB: not implemented */; }

dynamic& at_mut(dynamic& d, size_t index) { __builtin_trap() /* STUB: not implemented */; }

void array_set(dynamic& d, size_t index, std::unique_ptr<dynamic> value) { __builtin_trap() /* STUB: not implemented */; }

bool object_contains(const dynamic& d, folly::StringPiece key) { __builtin_trap() /* STUB: not implemented */; }

const dynamic& get(const dynamic& d, folly::StringPiece key) { __builtin_trap() /* STUB: not implemented */; }

dynamic& get_mut(dynamic& d, folly::StringPiece key) { __builtin_trap() /* STUB: not implemented */; }

void object_set(
    dynamic& d, folly::StringPiece key, std::unique_ptr<dynamic> value) { __builtin_trap() /* STUB: not implemented */; }

bool object_erase(dynamic& d, folly::StringPiece key) { __builtin_trap() /* STUB: not implemented */; }

rust::Vec<rust::String> object_keys(const dynamic& d) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<dynamic> clone_dynamic(const dynamic& d) noexcept { __builtin_trap() /* STUB: not implemented */; }

void set_null(dynamic& d) noexcept { __builtin_trap() /* STUB: not implemented */; }

void set_bool(dynamic& d, bool value) noexcept { __builtin_trap() /* STUB: not implemented */; }

void set_int(dynamic& d, int64_t value) noexcept { __builtin_trap() /* STUB: not implemented */; }

void set_double(dynamic& d, double value) noexcept { __builtin_trap() /* STUB: not implemented */; }

void set_string(dynamic& d, folly::StringPiece value) noexcept { __builtin_trap() /* STUB: not implemented */; }

void set_dynamic(dynamic& d, const dynamic& value) noexcept { __builtin_trap() /* STUB: not implemented */; }

rust::String to_json(const dynamic& d) { __builtin_trap() /* STUB: not implemented */; }

rust::String to_pretty_json(const dynamic& d) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<dynamic> parse_json(folly::StringPiece json) { __builtin_trap() /* STUB: not implemented */; }

bool equals(const dynamic& lhs, const dynamic& rhs) noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace facebook::folly_rust::dynamic
