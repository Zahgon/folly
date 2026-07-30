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
#include <folly/Portability.h>

#include <bit>
#include <bitset>
#include <cassert>
#include <folly/Likely.h>

namespace folly {

#ifdef _LIBCPP_VERSION

constexpr size_t kWordSize = 64;

namespace libcpp_detail {
struct std_bit_reference_layout {
  size_t* address;
  size_t mask;
};

// Return the content of the 64-bit word, given an index.
template <size_t N>
size_t* get_underlying_data_region(const std::bitset<N>& bitset) { __builtin_trap() /* STUB: not implemented */; }

template <size_t N>
size_t std_bitset_find_next(const std::bitset<N>& bitset, size_t start) { __builtin_trap() /* STUB: not implemented */; }
} // namespace libcpp_detail

#endif // _LIBCPP_VERSION

struct std_bitset_find_first_fn {
  /// Return the index of the first set bit in a bitset, or bitset.size() if
  /// none.
  template <size_t N>
  FOLLY_ALWAYS_INLINE size_t
  operator()(const std::bitset<N>& bitset) const noexcept { __builtin_trap() /* STUB: not implemented */; }
};

inline constexpr std_bitset_find_first_fn std_bitset_find_first{};

struct std_bitset_find_next_fn {
  /// Return the index of the first set bit in a bitset after the given index,
  /// or bitset.size() if none.
  template <size_t N>
  FOLLY_ALWAYS_INLINE size_t
  operator()(const std::bitset<N>& bitset, size_t prev) const noexcept { __builtin_trap() /* STUB: not implemented */; }
};

inline constexpr std_bitset_find_next_fn std_bitset_find_next{};

} // namespace folly
