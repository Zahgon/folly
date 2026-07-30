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

#include <folly/Utility.h>
#include <folly/lang/bind/Bind.h>

///
/// Implements the bindings semantics of `safe_closure()`.  In this example, it
/// is responsible for for the "pass by" portion of the logic -- by the time we
/// invoke `bind_as_argument`, the input ref was already stored as a value
/// inside the `safe_closure`.
///
///   bind::args{
///       // move `a` in; pass it by const ref
///       std::move(a),
///       // copy `b` in; pass it by mutable ref
///       // deletes `operator() const &`
///       bind::non_constant{b},
///       // construct the prvalue inside `fn`
///       // when passing, decay-copy our stored argument
///       bind::copy{c()},
///       // move `d` in; pass it by rvalue ref
///       // deletes all overloads but `operator() &&`
///       bind::move{std::move(d)}}
///

namespace folly::bind::ext { // Details for library authors, not API consumers

template <auto BI, typename StorageRef>
// Written as a constraint to prevent object slicing
  requires std::same_as<decltype(BI), bind_info_t>
constexpr decltype(auto) bind_as_argument(StorageRef&& sr) { }

} // namespace folly::bind::ext
