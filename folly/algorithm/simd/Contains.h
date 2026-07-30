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

#include <folly/CPortability.h>
#include <folly/algorithm/simd/detail/Traits.h>

#include <iterator>
#include <span>

namespace folly::simd {
namespace detail {

// no overloading for easier profiling.

bool containsU8(
    std::span<const std::uint8_t> haystack, std::uint8_t needle) noexcept;
bool containsU16(
    std::span<const std::uint16_t> haystack, std::uint16_t needle) noexcept;
bool containsU32(
    std::span<const std::uint32_t> haystack, std::uint32_t needle) noexcept;
bool containsU64(
    std::span<const std::uint64_t> haystack, std::uint64_t needle) noexcept;

template <typename R>
using std_range_value_t = typename std::iterator_traits<decltype(std::begin(
    std::declval<R&>()))>::value_type;

// Constexpr check that we can always safely cast from From to To.
// If we don't require this, we might silently get different semantics from
// standard algorithms.
template <typename From, typename To>
constexpr bool convertible_with_no_loss() { return {}; }

// All the requirements to call contains(haystack, needle);
//  * both are simd friendly (contiguous range, primitive types)
//  * integrals only
//  * needle can be converted to the value_type of haystack and
//    the result of equality comparison will be the same.
template <typename R, typename T>
constexpr bool contains_haystack_needle_test() { return {}; }

} // namespace detail

/**
 * folly::simd::contains
 * folly::simd::contains_fn
 *
 * A vectorized version of `std::ranges::find(r, x) != r.end()`.
 * Only works for "simd friendly cases" -
 * specifically the ones where the type can be reasonably cast
 * to `uint8/16/32/64_t`.
 *
 **/
struct contains_fn {
  template <
      typename R,
      typename T,
      typename =
          std::enable_if_t<detail::contains_haystack_needle_test<R, T>()>>
  FOLLY_ERASE bool operator()(R&& r, T x) const { __builtin_trap() /* STUB: not implemented */; }
};

inline constexpr contains_fn contains;

} // namespace folly::simd
