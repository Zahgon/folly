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

#include <algorithm>
#include <array>
#include <bit>
#include <concepts>
#include <cstdint>
#include <cstring>
#include <optional>
#include <span>
#include <type_traits>

#include <folly/Portability.h>
#include <folly/algorithm/simd/Movemask.h>
#include <folly/algorithm/simd/detail/Traits.h>

#if FOLLY_X64
#include <immintrin.h>
#endif

#if FOLLY_AARCH64
#include <arm_neon.h>
#endif

namespace folly {

namespace detail {

// Note: using std::same_as will just be slower to compile than is_same_v
template <typename T>
concept SimdFriendlyType =
    (std::is_same_v<std::int8_t, T> || std::is_same_v<std::uint8_t, T> ||
     std::is_same_v<std::int16_t, T> || std::is_same_v<std::uint16_t, T> ||
     std::is_same_v<std::int32_t, T> || std::is_same_v<std::uint32_t, T> ||
     std::is_same_v<std::int64_t, T> || std::is_same_v<std::uint64_t, T>);

} // namespace detail

template <typename T>
concept FollyFindFixedSupportedType = detail::SimdFriendlyType<T> ||
    (std::is_enum_v<T> && detail::SimdFriendlyType<std::underlying_type_t<T>>);

/*
 * # folly::findFixed
 *
 * A function to linear search in number of elements, known at compiled time.
 *
 * Example:
 *   std::vector<int> v {1, 3, 1, 2};
 *   std::span<const int, 4> vspan(v.data(), 4);
 *   auto m0 = folly::findFixed(vspan, 3); // m0 == 1;
 *   auto m1 = folly::findFixed(vspan, 5); // m0 == std::nullopt;
 *
 * Supported types:
 *  any 8,16,32,64 bit integers
 *  enums
 *
 * Max supported size of the range is 64 bytes.
 */
template <
    FollyFindFixedSupportedType T,
    std::convertible_to<T> U,
    std::size_t N>
constexpr std::optional<std::size_t> findFixed(std::span<const T, N> where, U x)
  requires(sizeof(T) * N <= 64);

// implementation ---------------------------------------------------------

namespace find_fixed_detail {

template <typename T>
constexpr std::optional<std::size_t> findFixedConstexpr(
    std::span<const T> where, T x) { return {}; }

// clang just checks all elements one by one, without any vectorization.
// even for not very friendly to SIMD cases we could do better but for
// now only special powers of 2 were interesting.
template <typename T, std::size_t N>
std::optional<std::size_t> findFixedLetTheCompilerDoIt(
    std::span<const T, N> where, T x) { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_X64
#if defined(__AVX2__)
constexpr std::size_t kMaxSimdRegister = 32;
#else
constexpr std::size_t kMaxSimdRegister = 16;
#endif
#elif FOLLY_AARCH64
constexpr std::size_t kMaxSimdRegister = 16;
#else
constexpr std::size_t kMaxSimdRegister = 1;
#endif

template <typename T>
std::optional<std::size_t> find8bytes(const T* from, T x);
template <typename T>
std::optional<std::size_t> find16bytes(const T* from, T x);
template <typename T>
std::optional<std::size_t> find32bytes(const T* from, T x);

template <typename T, std::size_t N>
std::optional<std::size_t> find2Overlaping(std::span<const T, N> where, T x);

template <typename T, std::size_t N>
std::optional<std::size_t> findSplitFirstRegister(
    std::span<const T, N> where, T x);

template <typename T, std::size_t N>
std::optional<std::size_t> findFixedDispatch(std::span<const T, N> where, T x) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, std::size_t N>
std::optional<std::size_t> find2Overlaping(std::span<const T, N> where, T x) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, std::size_t N>
std::optional<std::size_t> findSplitFirstRegister(
    std::span<const T, N> where, T x) { __builtin_trap() /* STUB: not implemented */; }

template <typename Scalar, typename Reg>
std::optional<std::size_t> firstTrue(Reg reg) { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_X64

template <typename T>
std::optional<std::size_t> find16ByteReg(__m128i reg, T x) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
std::optional<std::size_t> find8bytes(const T* from, T x) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
std::optional<std::size_t> find16bytes(const T* from, T x) { __builtin_trap() /* STUB: not implemented */; }

#if defined(__AVX2__)
template <typename T>
std::optional<std::size_t> find32ByteReg(__m256i reg, T x) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
std::optional<std::size_t> find32bytes(const T* from, T x) { __builtin_trap() /* STUB: not implemented */; }

#endif
#endif

#if FOLLY_AARCH64

template <typename T>
std::optional<std::size_t> find8bytes(const T* from, T x) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
std::optional<std::size_t> find16bytes(const T* from, T x) { __builtin_trap() /* STUB: not implemented */; }

#endif

} // namespace find_fixed_detail

template <
    FollyFindFixedSupportedType T,
    std::convertible_to<T> U,
    std::size_t N>
constexpr std::optional<std::size_t> findFixed(std::span<const T, N> where, U x)
  requires(sizeof(T) * N <= 64)
{ return {}; }

} // namespace folly
