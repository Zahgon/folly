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
#include <cstddef>
#include <cstdint>

#include <folly/Portability.h>
#include <folly/Utility.h>
#include <folly/algorithm/simd/Movemask.h>
#include <folly/container/SparseByteSet.h>
#include <folly/container/span.h>
#include <folly/lang/Align.h>
#include <folly/lang/Bits.h>
#include <folly/lang/Hint.h>

#if FOLLY_SSE
#include <immintrin.h>
#endif

#if FOLLY_NEON
#include <arm_neon.h>
#endif

#if FOLLY_ARM_FEATURE_SVE
#include <arm_sve.h>
#if __has_include(<arm_neon_sve_bridge.h>)
#include <arm_neon_sve_bridge.h> // @manual
#endif
#endif

namespace folly::simd {

namespace detail {

/// stdfind_scalar_finder_first_of
///
/// A find-first-of finder which simply wraps std::find.
template <typename CharT>
class stdfind_scalar_finder_first_of {
 private:
  using value_type = CharT;
  using view = span<CharT const>;

  alignas(sizeof(view)) view const alphabet_;

 public:
  constexpr explicit stdfind_scalar_finder_first_of(
      view const alphabet) noexcept
      : alphabet_{alphabet} { }

  size_t operator()(view const input, size_t const pos = 0) const noexcept { __builtin_trap() /* STUB: not implemented */; }
};

/// default_scalar_finder_first_of
///
/// A find-first-of finder which, for each element of the input, iterates the
/// search alphabet. Has complexity O(MN), with M the length of the alphabet and
/// with N the length of the input.
///
/// Requires no precomputation or storage.
template <typename CharT, bool Eq>
class default_scalar_finder_first_op_of {
 private:
  using value_type = CharT;
  using view = span<CharT const>;

  alignas(sizeof(view)) view alphabet_;

  bool match(value_type const c) const noexcept { __builtin_trap() /* STUB: not implemented */; }

 public:
  constexpr explicit default_scalar_finder_first_op_of(
      view const alphabet) noexcept
      : alphabet_{alphabet} { }

  size_t operator()(view const input, size_t const pos = 0) const noexcept { __builtin_trap() /* STUB: not implemented */; }
};

/// ltindex_scalar_finder_first_of
///
/// A find-first-of finder which, for each element of the input, looks up that
/// element in a lookup table. Has complexity O(N), with N the length of the
/// input.
///
/// Precomputes and stores a 256-byte lookup table. Precomputation has
/// complexity O(M), with M the length of the alphabet.
///
/// Restricted to elements which are 1 byte wide.
template <typename CharT, bool Eq>
class ltindex_scalar_finder_first_op_of {
 private:
  using value_type = CharT;
  using view = span<CharT const>;
  using index = std::array<bool, 256>;

  static_assert(sizeof(value_type) == 1);

  alignas(hardware_destructive_interference_size) index const ltindex_;

  static constexpr index make_index(view const alphabet) noexcept { return {}; }

  bool match(value_type const c) const noexcept { __builtin_trap() /* STUB: not implemented */; }

 public:
  constexpr explicit ltindex_scalar_finder_first_op_of(
      view const alphabet) noexcept
      : ltindex_{make_index(alphabet)} { }

  size_t operator()(view const input, size_t const pos = 0) const noexcept { __builtin_trap() /* STUB: not implemented */; }
};

/// ltsparse_scalar_finder_first_of
///
/// A find-first-of finder which, for each element of the input, looks up that
/// element in a lookup table. Has complexity O(M+N), with M the length of the
/// alphabet and with N the length of the input.
///
/// Similar to ltindex_scalar_finder_first_of, but where the precomputation is
/// instead done at the beginning of each search using an alternative set type.
/// This alternative set type has lower setup cost but higher lookup cost as
/// compared with the set type in ltindex_scalar_finder_first_of, making this
/// implementation more suitable for unpredictable alphabets.
///
/// Requires no precomputation or storage.
///
/// Restricted to elements which are 1 byte wide.
template <typename CharT, bool Eq>
class ltsparse_scalar_finder_first_op_of {
 private:
  using value_type = CharT;
  using view = span<CharT const>;

  static_assert(sizeof(value_type) == 1);

  alignas(sizeof(view)) view alphabet_;

  void prep(SparseByteSet& set) const noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool match(value_type const c, SparseByteSet const& set) const noexcept { __builtin_trap() /* STUB: not implemented */; }

 public:
  constexpr explicit ltsparse_scalar_finder_first_op_of(
      view const alphabet) noexcept
      : alphabet_{alphabet} { }

  size_t operator()(view const input, size_t const pos = 0) const noexcept { __builtin_trap() /* STUB: not implemented */; }
};

/// default_vector_finder_first_of
///
/// A find-first-of finder which, for each element of the input, iterates the
/// search alphabet. Has complexity O(MN), with M the length of the alphabet and
/// with N the length of the input.
///
/// Like default_scalar_finder_first_of, but accelerated with simd instructions
/// to search up to 16 elements of the input at a time.
///
/// Requires no precomputation or storage.
///
/// Restricted to elements which are 1 byte wide.
///
/// Implemented for x86-64 and aarch64 architectures.
///
/// Requires a fallback scalar finder for not-implemented-architecture and for
/// near-end-of-input.
template <typename CharT, bool Eq>
class default_vector_finder_first_op_of {
 private:
  using value_type = CharT;
  using view = span<CharT const>;

  static_assert(sizeof(value_type) == 1);

  alignas(sizeof(view)) view const alphabet_;

 public:
  constexpr explicit default_vector_finder_first_op_of(
      view const alphabet) noexcept
      : alphabet_{alphabet} { }

  template <typename Scalar>
  size_t operator()(
      Scalar const& scalar,
      view const input,
      size_t const pos = 0) const noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename Scalar>
  size_t operator()(
      Scalar const& scalar,
      bool const vector,
      view const input,
      size_t const pos = 0) const noexcept { __builtin_trap() /* STUB: not implemented */; }
};

/// shuffle_vector_finder_first_of
///
/// A find-first-of finder which, for each element of the input, looks up that
/// element in a lookup table. Has complexity O(MN), with M the length of the
/// alphabet after deduplication and with N the length of the input.
///
/// Precomputes and stores a 256-byte lookup table. Precomputation has
/// complexity O(M), with M the length of the alphabet.
///
/// Like ltindex_scalar_finder_first_of, but accelerated with simd instructions
/// to search up to 16 elements of the input at a time and decelerated by
/// splitting the lookup table into a sequence of lookup tables of length O(M).
///
/// Restricted to elements which are 1 byte wide.
///
/// Implemented for x86-64 and aarch64 architectures.
///
/// Requires a fallback scalar finder for not-implemented-architecture and for
/// near-end-of-input.
template <typename CharT, bool Eq>
class shuffle_vector_finder_first_op_of {
 private:
  using value_type = CharT;
  using view = span<CharT const>;
  using shufvec = std::array<value_type, 256>;

  struct shuffle {
    shufvec table;
    size_t rounds;
  };

  static_assert(sizeof(value_type) == 1);

  //  invariant: (a in alphabet) <=> (exists k : shufvec[k * 16 + a % 16] = a)
  alignas(hardware_destructive_interference_size) shuffle const shuffle_;

  //  mimic: std::exchange (constexpr), C++20
  template <typename T, typename U = T>
  static constexpr T exchange(T& obj, U&& val) noexcept { return {}; }

  static constexpr shuffle make_shuffle(view const alphabet) noexcept { return {}; }

 public:
  constexpr explicit shuffle_vector_finder_first_op_of(
      view const alphabet) noexcept
      : shuffle_{make_shuffle(alphabet)} { }

  template <typename Scalar>
  size_t operator()(
      Scalar const& scalar,
      view const input,
      size_t const pos = 0) const noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename Scalar>
  size_t operator()(
      Scalar const& scalar,
      bool const vector,
      view const input,
      size_t const pos = 0) const noexcept { __builtin_trap() /* STUB: not implemented */; }
};

/// azmatch_vector_finder_first_of
///
/// A find-first-of finder which, for each element of the input, looks up that
/// element in a lookup table. Has complexity O(MN), with M the length of the
/// alphabet after deduplication and with N the length of the input.
///
/// Precomputes and stores a 256-byte lookup table. Precomputation has
/// complexity O(M), with M the length of the alphabet.
///
/// Like ltindex_scalar_finder_first_of, but accelerated with simd instructions
/// to search up to 16 elements of the input at a time and decelerated by
/// splitting the lookup table into a sequence of lookup tables of length O(M).
///
/// Like ltindex_vector_finder_first_of, but with a different technique.
///
/// Restricted to elements which are 1 byte wide.
///
/// Implemented for aarch64 architectures with sve.
///
/// Requires a fallback scalar finder for not-implemented-architecture and for
/// near-end-of-input.
template <typename CharT, bool Eq>
class azmatch_vector_finder_first_op_of {
 private:
  using value_type = CharT;
  using view = span<CharT const>;
  using matchvec = std::array<value_type, 256>;

  struct meta {
    matchvec table;
    size_t rounds;
  };

  static_assert(sizeof(value_type) == 1);

  alignas(hardware_destructive_interference_size) meta const meta_;

  //  mimic: std::exchange (constexpr), C++20
  template <typename T, typename U = T>
  static constexpr T exchange(T& obj, U&& val) noexcept { return {}; }

  static constexpr size_t next_segment(
      view& alphabet, span<value_type, 16> out, span<bool, 256> seen) noexcept { return {}; }

  static constexpr meta make_meta(view alphabet) noexcept { return {}; }

#if FOLLY_ARM_FEATURE_SVE
  static auto svld1_u8_nopred_16(uint8_t const* p) noexcept { __builtin_trap() /* STUB: not implemented */; }
#endif

 public:
  constexpr explicit azmatch_vector_finder_first_op_of(
      view const alphabet) noexcept
      : meta_{make_meta(alphabet)} { }

  template <typename Scalar>
  size_t operator()(
      Scalar const& scalar,
      view const input,
      size_t const pos = 0) const noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename Scalar>
  size_t operator()(
      Scalar const& scalar,
      bool const vector,
      view const input,
      size_t const pos = 0) const noexcept { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace detail

template <typename CharT>
using basic_stdfind_scalar_finder_first_of =
    detail::stdfind_scalar_finder_first_of<CharT>;

template <typename CharT>
using basic_default_scalar_finder_first_of =
    detail::default_scalar_finder_first_op_of<CharT, true>;
template <typename CharT>
using basic_default_scalar_finder_first_not_of =
    detail::default_scalar_finder_first_op_of<CharT, false>;

template <typename CharT>
using basic_ltindex_scalar_finder_first_of =
    detail::ltindex_scalar_finder_first_op_of<CharT, true>;
template <typename CharT>
using basic_ltindex_scalar_finder_first_not_of =
    detail::ltindex_scalar_finder_first_op_of<CharT, false>;

template <typename CharT>
using basic_ltsparse_scalar_finder_first_of =
    detail::ltsparse_scalar_finder_first_op_of<CharT, true>;
template <typename CharT>
using basic_ltsparse_scalar_finder_first_not_of =
    detail::ltsparse_scalar_finder_first_op_of<CharT, false>;

template <typename CharT>
using basic_default_vector_finder_first_of =
    detail::default_vector_finder_first_op_of<CharT, true>;
template <typename CharT>
using basic_default_vector_finder_first_not_of =
    detail::default_vector_finder_first_op_of<CharT, false>;

template <typename CharT>
using basic_shuffle_vector_finder_first_of =
    detail::shuffle_vector_finder_first_op_of<CharT, true>;
template <typename CharT>
using basic_shuffle_vector_finder_first_not_of =
    detail::shuffle_vector_finder_first_op_of<CharT, false>;

template <typename CharT>
using basic_azmatch_vector_finder_first_of =
    detail::azmatch_vector_finder_first_op_of<CharT, true>;
template <typename CharT>
using basic_azmatch_vector_finder_first_not_of =
    detail::azmatch_vector_finder_first_op_of<CharT, false>;

using stdfind_scalar_finder_first_of =
    basic_stdfind_scalar_finder_first_of<char>;

using default_scalar_finder_first_of =
    basic_default_scalar_finder_first_of<char>;
using default_scalar_finder_first_not_of =
    basic_default_scalar_finder_first_not_of<char>;

using ltindex_scalar_finder_first_of =
    basic_ltindex_scalar_finder_first_of<char>;
using ltindex_scalar_finder_first_not_of =
    basic_ltindex_scalar_finder_first_not_of<char>;

using ltsparse_scalar_finder_first_of =
    basic_ltsparse_scalar_finder_first_of<char>;
using ltsparse_scalar_finder_first_not_of =
    basic_ltsparse_scalar_finder_first_not_of<char>;

using default_vector_finder_first_of =
    basic_default_vector_finder_first_of<char>;
using default_vector_finder_first_not_of =
    basic_default_vector_finder_first_not_of<char>;

using shuffle_vector_finder_first_of =
    basic_shuffle_vector_finder_first_of<char>;
using shuffle_vector_finder_first_not_of =
    basic_shuffle_vector_finder_first_not_of<char>;

using azmatch_vector_finder_first_of =
    basic_azmatch_vector_finder_first_of<char>;
using azmatch_vector_finder_first_not_of =
    basic_azmatch_vector_finder_first_not_of<char>;

/// composite_finder
///
/// A find-first-of finder which composes a vector finder with a scalar finder.
///
/// A vector finder requires a scalar finder for not-implemented-architecture
/// and for near-end-of-input. This combinator producers a finder which uses the
/// vector finder where possible and otherwise falls back to the scalar finder.
template <typename Vector, typename Scalar>
class composite_finder_first_of : private Vector, Scalar {
 private:
  using view = span<char const>;

 public:
  constexpr explicit composite_finder_first_of(view const alphabet) noexcept
      : Vector{alphabet}, Scalar{alphabet} { }

  size_t operator()(view const input, size_t const pos = 0) const noexcept { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace folly::simd
