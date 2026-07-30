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

#include <type_traits>
#include <utility>

#include <folly/Utility.h>
#include <folly/functional/Invoke.h>

namespace folly {

/// hash_counter_engine
///
/// Hashes an incrementing integer to produce a pseudo-random output.
///
/// Pros:
/// * Keeps minimal state.
///
/// Cons:
/// * Randomness quality depends on the hash function.
/// * Less performant than a dedicated random engine, even than one based on the
///   same hash function might be.
template <typename Hash, typename State>
class hash_counter_engine : private Hash {
 private:
  static auto call(Hash& hash, State state) { __builtin_trap() /* STUB: not implemented */; }

 public:
  using state_type = State;
  using result_type =
      decltype(call(std::declval<Hash&>(), std::declval<state_type>()));
  static_assert(std::is_integral_v<result_type>);
  static_assert(!std::is_signed_v<result_type>);

  static constexpr result_type min() { return {}; }
  static constexpr result_type max() { return {}; }

  explicit hash_counter_engine(state_type state) noexcept : state_{state} { __builtin_trap() /* STUB: not implemented */; }
  hash_counter_engine(Hash const& hash, state_type state) noexcept
      : Hash{hash}, state_{state} { __builtin_trap() /* STUB: not implemented */; }

  result_type operator()() { __builtin_trap() /* STUB: not implemented */; }

 private:
  state_type state_;
};

} // namespace folly
