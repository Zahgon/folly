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
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <ranges>

#include <fmt/format.h>
#include <folly/ConstexprMath.h>

namespace folly {

/// Reproducible floating-point accumulator via binned floating-point
/// arithmetic.
///
/// Guarantees bitwise-identical sums regardless of summation order, assuming
/// IEEE 754 arithmetic. Based on the ReproBLAS algorithm by Ahrens, Nguyen,
/// and Demmel (https://bebop.cs.berkeley.edu/reproblas/).
///
/// Accuracy: the error has two components (see `error_bound()`). The first
/// grows as O(N * epsilon * max_abs_val), proportional to element count and
/// the largest element magnitude — not the condition number. The second is
/// O(epsilon * |sum|), independent of N. This is much more accurate than
/// naive summation (whose error grows as O(N * epsilon * |sum|) and is
/// sensitive to catastrophic cancellation), and comparable to Kahan
/// summation in practice — though the asymptotic bound has an N-dependent
/// term that Kahan lacks. The tradeoff is order-independence: unlike Kahan,
/// the result is bitwise identical regardless of summation order.
///
/// Note: `error_bound()` uses a tighter formula based on the internal bin
/// scale factor, which can be violated on highly ill-conditioned data
/// (condition number >> 1). The O(N * epsilon * max_abs_val) bound above
/// always holds.
///
/// Performance: `operator+=` (one-at-a-time) costs roughly 4x a naive FP add
/// due to the serial dependency chain through Fold bin levels. The batch
/// `add(first, last)` method uses multiple independent accumulators for
/// instruction-level parallelism, reducing this to roughly 3x for inputs of
/// 128 elements or more. For smaller inputs, `add()` falls back to the serial
/// path to avoid accumulator merge overhead.
///
/// Cross-type conversion (e.g., between `reproducible_accumulator<float>` and
/// `reproducible_accumulator<double>`) is intentionally not supported. The
/// internal bin structures are incompatible across types, so any conversion
/// must collapse the accumulator to a scalar, discarding the bin state. Use
/// `.value()` to extract the scalar and construct/assign from that explicitly:
///
///   reproducible_accumulator<double> d = acc_float.value();
///
/// @param ftype Floating-point data type; either `float` or `double`
/// @param Fold  The fold; use 3 as a default unless you understand it.
template <class ftype, int Fold = 3>
  requires std::is_floating_point_v<ftype>
class reproducible_accumulator {
  static_assert(Fold >= 2, "Fold must be at least 2");

 private:
  // Renormalization preserves the logical value while redistributing carry
  // bits. Mutable allows const methods (value(), operator==) to lazily flush
  // pending renormalizations without changing the observable result.
  mutable std::array<ftype, Fold> primary = {0};
  mutable std::array<ftype, Fold> carry = {0};
  mutable uint16_t deposit_count_ = 0;
  int16_t max_safe_exp_ = -1;

  /// Floating-point precision bin width
  static constexpr auto kBinWidth = std::is_same_v<ftype, double> ? 40 : 13;
  static constexpr auto kMinExp = std::numeric_limits<ftype>::min_exponent;
  static constexpr auto kMaxExp = std::numeric_limits<ftype>::max_exponent;
  static constexpr auto kMantDig = std::numeric_limits<ftype>::digits;
  /// Binned floating-point maximum index
  static constexpr auto kMaxIndex =
      ((kMaxExp - kMinExp + kMantDig - 1) / kBinWidth) - 1;
  // The maximum floating-point fold supported by the library
  static constexpr auto kMaxFold = kMaxIndex + 1;
  /// Binned floating-point compression factor
  static constexpr auto kCompression = 1.0 / (1 << (kMantDig - kBinWidth + 1));
  /// Binned double precision expansion factor
  static constexpr auto kExpansion = 1.0 * (1 << (kMantDig - kBinWidth + 1));
  static constexpr auto kExpBias = kMaxExp - 2;
  static constexpr auto kEpsilon = std::numeric_limits<ftype>::epsilon();
  /// Binned floating-point deposit endurance
  static constexpr auto kEndurance = 1 << (kMantDig - kBinWidth - 2);

  /// Unsigned integer type matching the width of @p ftype, used for
  /// bit-level reinterpretation of floating-point values.
  using uint_type =
      std::conditional_t<std::is_same_v<ftype, float>, uint32_t, uint64_t>;

  /// Bitmask isolating the exponent field of an IEEE 754 floating-point
  /// value. Used by is_nan_or_inf() to detect special values in a single
  /// bitwise operation.
  static constexpr uint_type kExponentMask =
      static_cast<uint_type>(2 * kMaxExp - 1) << (kMantDig - 1);

  /// Generates binned floating-point reference bins at compile time
  static consteval std::array<ftype, kMaxIndex + kMaxFold> get_bins() { return {}; }

  static constexpr auto kBins = get_bins();

  /// Returns a pointer into the reference bins starting at index @p x.
  static constexpr ftype const* binned_bins(int const x) { return {}; }

  /// Reinterprets a floating-point value as its unsigned integer bit pattern.
  static constexpr uint_type get_bits(ftype const x) { return {}; }

  /// Sets the lowest bit of the floating-point representation of @p x.
  static constexpr void set_low_bit(ftype& x) { }

  /// Extracts the carry value encoded in the primary accumulator element @p x.
  static constexpr int extract_carry(ftype const x) { return {}; }

  /// Resets the primary accumulator element @p x after carry extraction,
  /// restoring its sentinel bit pattern.
  static constexpr ftype reset_primary(ftype const x) { return {}; }

  /// Returns true if @p x is NaN or infinity via exponent bit check.
  static constexpr bool is_nan_or_inf(ftype const x) { return {}; }

  /// Extracts the biased exponent from the bit representation of @p x.
  static constexpr int get_exponent(ftype const x) { return {}; }

  /// Returns the bin index for a given floating-point value @p x.
  /// Handles subnormals and zero as special cases.
  static int binned_dindex(ftype const x) { __builtin_trap() /* STUB: not implemented */; }

  /// Returns the bin index of this accumulator's primary element.
  int binned_index() const { __builtin_trap() /* STUB: not implemented */; }

  /// Returns true if this accumulator is in the highest (index-0) bin.
  bool binned_index0() const { __builtin_trap() /* STUB: not implemented */; }

  /// Returns the bin index for a primary accumulator element @p x.
  static int binned_index_of(ftype const x) { __builtin_trap() /* STUB: not implemented */; }

  /// Updates the cached exponent threshold for fast bin-check skip.
  void update_max_safe_exp(int index) { __builtin_trap() /* STUB: not implemented */; }

  /// Flushes any pending renormalization. Safe to call from const context
  /// because renormalization only redistributes carry bits without changing
  /// the logical value of the accumulator.
  ///
  /// With lazy renormalization, operator+= only renorms every kEndurance
  /// deposits. Between renorms, carry bits remain embedded in the primary
  /// array's mantissa. Depositing more values tolerates this (the algorithm
  /// allows up to kEndurance un-renormed deposits), but any operation that
  /// reads the separated primary/carry representation — conversion to
  /// scalar, equality comparison, merge, or negation — requires them to
  /// be consistent. Those operations must call flush_renorm() first.
  void flush_renorm() const { __builtin_trap() /* STUB: not implemented */; }

  /// Updates the bin index of this accumulator to accommodate a value
  /// whose absolute value is @p max_abs_val. Shifts existing bins down
  /// if the new value requires a higher-order bin.
  void binned_dmdupdate(ftype const max_abs_val) { __builtin_trap() /* STUB: not implemented */; }

  /// Deposits a single floating-point value @p X into the primary
  /// accumulator bins. The accumulator must already be updated to
  /// accommodate @p X via binned_dmdupdate().
  void binned_dmddeposit(ftype x) { __builtin_trap() /* STUB: not implemented */; }

  /// Renormalizes the accumulator by extracting carry bits from
  /// primary elements and resetting their sentinel bit patterns.
  /// Must be called periodically to prevent overflow of the carry
  /// encoding within the primary bins.
  void binned_dmrenorm() const { __builtin_trap() /* STUB: not implemented */; }

  /// Adds a single floating-point value @p X to this accumulator.
  /// Performs update, deposit, and renormalization in sequence.
  void binned_dmdadd(ftype const X) { __builtin_trap() /* STUB: not implemented */; }

  /// Converts the binned accumulator to its native floating-point result.
  /// Intermediate computation is performed in double precision. For float,
  /// this provides sufficient range to avoid overflow. For double, an
  /// additional scaling path (kScaleDown/kScaleUp) is needed when the
  /// accumulator bins are in the high exponent range.
  ftype binned_conv() const { __builtin_trap() /* STUB: not implemented */; }

  /// Merges another binned accumulator @p other into this one.
  /// Handles misaligned bin indices by shifting and combining
  /// primary and carry arrays appropriately.
  void binned_dmdmadd(reproducible_accumulator const& other) { __builtin_trap() /* STUB: not implemented */; }

  static constexpr double kMinVal = 0.5 * constexpr_pow(double(2), kMinExp - 1);
  static constexpr double kBinScale =
      0.5 * constexpr_pow(double(2), (1 - Fold) * kBinWidth + 1);
  static constexpr double kScaleDown =
      0.5 * constexpr_pow(double(2), 1 - (2 * kMantDig - kBinWidth));
  static constexpr double kScaleUp =
      0.5 * constexpr_pow(double(2), 1 + (2 * kMantDig - kBinWidth));

  /// Negates this accumulator in place by reflecting the primary
  /// elements around their corresponding bin values and negating
  /// the carry elements.
  void negate_in_place() { __builtin_trap() /* STUB: not implemented */; }

 public:
  /// Default-constructs a zero-valued accumulator.
  reproducible_accumulator() = default;

  /// Copy/move constructors and assignment. Cross-type conversion is
  /// intentionally omitted: the bin structures differ across ftype, so
  /// conversion must go through .value() to make the lossy collapse explicit.
  reproducible_accumulator(reproducible_accumulator const&) = default;
  reproducible_accumulator(reproducible_accumulator&&) = default;
  reproducible_accumulator& operator=(reproducible_accumulator const&) =
      default;
  reproducible_accumulator& operator=(reproducible_accumulator&&) = default;
  ~reproducible_accumulator() = default;

  /// Construct from an arithmetic scalar value
  /// NOTE: Casts @p x to the type of the binned fp
  template <typename U>
    requires std::is_arithmetic_v<U>
  /* implicit */ reproducible_accumulator(U const x) { __builtin_trap() /* STUB: not implemented */; }

  /// Sets this binned fp equal to the arithmetic value @p x
  /// NOTE: Casts @p x to the type of the binned fp
  template <typename U>
    requires std::is_arithmetic_v<U>
  reproducible_accumulator& operator=(U const x) { __builtin_trap() /* STUB: not implemented */; }

  /// Set the binned fp to zero
  void zero() { __builtin_trap() /* STUB: not implemented */; }

  /// Accumulate an arithmetic @p x into the binned fp.
  /// NOTE: Casts @p x to the type of the binned fp
  template <typename U>
    requires std::is_arithmetic_v<U>
  reproducible_accumulator& operator+=(U const x) { __builtin_trap() /* STUB: not implemented */; }

  /// Accumulate-subtract an arithmetic @p x into the binned fp.
  /// NOTE: Casts @p x to the type of the binned fp
  template <typename U>
    requires std::is_arithmetic_v<U>
  reproducible_accumulator& operator-=(U const x) { __builtin_trap() /* STUB: not implemented */; }

  /// Accumulate a binned fp @p x into the binned fp.
  reproducible_accumulator& operator+=(reproducible_accumulator const& other) { __builtin_trap() /* STUB: not implemented */; }

  /// Accumulate-subtract a binned fp @p x into the binned fp.
  reproducible_accumulator& operator-=(reproducible_accumulator other) { __builtin_trap() /* STUB: not implemented */; }

  /// Determines if two binned fp are equal
  bool operator==(reproducible_accumulator const& other) const { __builtin_trap() /* STUB: not implemented */; }

  /// Returns the sum of two accumulators.
  friend reproducible_accumulator operator+(
      reproducible_accumulator lhs, reproducible_accumulator const& rhs) { __builtin_trap() /* STUB: not implemented */; }

  /// Returns the difference of two accumulators.
  friend reproducible_accumulator operator-(
      reproducible_accumulator lhs, reproducible_accumulator const& rhs) { __builtin_trap() /* STUB: not implemented */; }

  /// Returns the negative of this binned fp
  reproducible_accumulator operator-() const { __builtin_trap() /* STUB: not implemented */; }

  /// Convert this binned fp into its native floating-point representation
  ftype value() const { __builtin_trap() /* STUB: not implemented */; }

  /// Explicitly convert this binned fp to its native floating-point type
  explicit operator ftype() const { __builtin_trap() /* STUB: not implemented */; }

  ///@brief Get binned fp summation error bound
  static constexpr ftype error_bound(
      uint64_t const n, ftype const max_abs_val, ftype const binned_sum) { return {}; }

  /// Add @p x to the binned fp
  void add(ftype const x) { __builtin_trap() /* STUB: not implemented */; }

  /// Add arithmetics in the range [first, last) to the binned fp.
  /// For random-access iterators, uses multiple independent accumulators
  /// to exploit instruction-level parallelism. The [[gnu::flatten]]
  /// attribute forces full inlining so the compiler and OOO engine can
  /// see across all deposits simultaneously.
  template <typename InputIt>
  [[gnu::flatten]] void add(InputIt first, InputIt last) { __builtin_trap() /* STUB: not implemented */; }

  /// Add elements from a range to the binned fp.
  template <std::ranges::input_range R>
    requires std::is_arithmetic_v<std::ranges::range_value_t<R>>
  void add(R&& range) { __builtin_trap() /* STUB: not implemented */; }

  //////////////////////////////////////
  // MANUAL OPERATIONS; USE WISELY
  //////////////////////////////////////

  /// Updates the accumulator's bin structure to accommodate values up to
  /// @p mav in absolute value. Must be called before unsafe_add() when the
  /// maximum absolute value of subsequent deposits is known in advance.
  template <typename T>
    requires std::is_arithmetic_v<T>
  void set_max_abs_val(T const mav) { __builtin_trap() /* STUB: not implemented */; }

  /// Deposits @p x into the accumulator without updating bins or
  /// renormalizing. The caller must ensure set_max_abs_val() has been
  /// called and renorm() is called every endurance() deposits.
  void unsafe_add(ftype const x) { __builtin_trap() /* STUB: not implemented */; }

  /// Renormalizes the accumulator. Must be called at least every
  /// endurance() deposits when using unsafe_add().
  void renorm() { __builtin_trap() /* STUB: not implemented */; }

  /// Returns the maximum number of unsafe_add() deposits allowed
  /// between renorm() calls.
  static constexpr size_t endurance() { return {}; }
};

} // namespace folly

template <class ftype, int Fold>
struct fmt::formatter<folly::reproducible_accumulator<ftype, Fold>>
    : fmt::formatter<ftype> {
  template <typename FormatContext>
  auto format(
      folly::reproducible_accumulator<ftype, Fold> const& rfa,
      FormatContext& ctx) const { __builtin_trap() /* STUB: not implemented */; }
};
