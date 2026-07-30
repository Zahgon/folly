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

#include <concepts>
#include <cstring>
#include <random>
#include <type_traits>

#include <folly/Traits.h>
#include <folly/container/span.h>
#include <folly/functional/Invoke.h>

namespace folly {

/// seed_seq_generate
///
/// Deterministically fills a fixed-size state buffer, represented as a span of
/// words, with uniformly-distributed data generated from a seed-sequence.
///
/// Handles mismatches between the seed-sequence result-type and the word type
/// of the buffer being filled.
struct seed_seq_generate_fn {
 private:
  FOLLY_CREATE_MEMBER_INVOKER(invoke_generate, generate);
  using traits = invoke_traits<invoke_generate>;
  template <typename T, typename R = typename T::result_type>
  static constexpr bool seq_inv_v = traits::is_invocable_v<T&, R*, R*>;
  template <typename T, typename R = typename T::result_type>
  static constexpr bool seq_nx_inv_v =
      traits::is_nothrow_invocable_v<T&, R*, R*>;

 public:
  template <typename SeedSeq, typename Word, std::size_t Size>
    requires(
        std::is_trivially_copyable_v<Word> && //
        (Size != dynamic_extent) && //
        seq_inv_v<SeedSeq>)
  void operator()(span<Word, Size> dst, SeedSeq& seq) const //
      noexcept(seq_nx_inv_v<SeedSeq>) { __builtin_trap() /* STUB: not implemented */; }
};
constexpr inline seed_seq_generate_fn seed_seq_generate{};

/// make_std_seed_seq
///
/// Constructs a std::seed_seq seed-sequence with a given seed value.
///
/// Handles mismatches between the std::seed_seq result-type and the input value
/// type.
struct make_std_seed_seq_fn {
  template <typename Word>
    requires is_non_bool_integral_v<Word>
  std::seed_seq operator()(Word word) const { __builtin_trap() /* STUB: not implemented */; }
};
constexpr inline make_std_seed_seq_fn make_std_seed_seq{};

} // namespace folly
