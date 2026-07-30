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

#include <array>
#include <cstdint>
#include <istream>
#include <limits>
#include <ostream>

#include <folly/container/span.h>
#include <folly/functional/Invoke.h>
#include <folly/random/seed_seq.h>

namespace folly {

/// splitmix64
///
/// The raw SplitMix64 mixing step: advances state by the SplitMix64 increment
/// and returns the resulting mixed 64-bit value.
///
/// This is the primitive used to expand a single seed value into a larger
/// amount of uniformly-distributed state, e.g. when seeding a wider generator.
constexpr uint64_t splitmix64(uint64_t& state) noexcept { return {}; }

/// splitmix64_engine
///
/// A standard-conforming RandomNumberEngine wrapping the SplitMix64 mixing
/// step. Its 64-bit internal state advances by a fixed increment per draw, so
/// discard() is O(1) and the full state is recoverable via operator>>.
class splitmix64_engine {
 private:
  template <typename SeedSeq>
  static constexpr bool is_seed_seq =
      is_invocable_v<seed_seq_generate_fn, span<uint64_t, 1>, SeedSeq&>;

 public:
  using result_type = uint64_t;
  static constexpr result_type default_seed = 1u;

  explicit splitmix64_engine(result_type value = default_seed) noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename SeedSeq>
    requires is_seed_seq<SeedSeq>
  explicit splitmix64_engine(SeedSeq& seq) { __builtin_trap() /* STUB: not implemented */; }

  result_type operator()() noexcept { __builtin_trap() /* STUB: not implemented */; }

  static constexpr result_type min() noexcept { return {}; }
  static constexpr result_type max() noexcept { return {}; }

  /// seed
  ///
  /// Resets the internal state to the given value.
  void seed(result_type value = default_seed) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /// seed
  ///
  /// Resets the internal state with uniformly-distributed data generated from
  /// seq.
  template <typename SeedSeq>
    requires is_seed_seq<SeedSeq>
  void seed(SeedSeq& seq) { __builtin_trap() /* STUB: not implemented */; }

  /// discard
  ///
  /// Advances the state as if operator() had been called z times.
  void discard(unsigned long long z) noexcept { __builtin_trap() /* STUB: not implemented */; }

  friend bool operator==(
      const splitmix64_engine& a, const splitmix64_engine& b) noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename CharT, typename Traits>
  friend std::basic_ostream<CharT, Traits>& operator<<(
      std::basic_ostream<CharT, Traits>& os, const splitmix64_engine& e) { __builtin_trap() /* STUB: not implemented */; }

  template <typename CharT, typename Traits>
  friend std::basic_istream<CharT, Traits>& operator>>(
      std::basic_istream<CharT, Traits>& is, splitmix64_engine& e) { __builtin_trap() /* STUB: not implemented */; }

 private:
  result_type state_;
};

} // namespace folly
