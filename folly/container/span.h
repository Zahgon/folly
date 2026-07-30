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
#include <cassert>
#include <cstddef>
#include <limits>
#include <type_traits>

#include <folly/CppAttributes.h>
#include <folly/Portability.h>
#include <folly/Traits.h>
#include <folly/Utility.h>
#include <folly/container/Access.h>
#include <folly/container/Iterator.h>
#include <folly/functional/Invoke.h>
#include <folly/portability/Constexpr.h>

#if __cpp_lib_span >= 202002L
#include <span>
#endif

namespace folly {

namespace detail {

namespace fallback_span {

inline constexpr auto dynamic_extent = std::size_t(-1);

template <std::size_t N>
struct span_extent {
  constexpr span_extent() = default;
  explicit constexpr span_extent(
      [[maybe_unused]] std::size_t const e) noexcept { }
  constexpr span_extent(span_extent const&) = default;
  constexpr span_extent& operator=(span_extent const&) = default;

  /* implicit */ constexpr operator std::size_t() const noexcept { return {}; }
};

template <>
struct span_extent<dynamic_extent> {
  std::size_t extent{};

  constexpr span_extent() = default;
  explicit constexpr span_extent(std::size_t const e) noexcept : extent{e} { }
  constexpr span_extent(span_extent const&) = default;
  constexpr span_extent& operator=(span_extent const&) = default;

  /* implicit */ constexpr operator std::size_t() const noexcept { return {}; }
};

/// span
///
/// mimic: std::span, C++20
template <typename T, std::size_t Extent = dynamic_extent>
class span {
 public:
  static_assert(!std::is_reference_v<T>);
  static_assert(!std::is_void_v<T>);
  static_assert(!std::is_function_v<T>);
  static_assert(sizeof(T) < size_t(-1));
  static_assert(!std::is_abstract_v<T>);

  using element_type = T;
  using value_type = std::remove_cv_t<element_type>;
  using size_type = std::size_t;
  using difference_type = std::ptrdiff_t;
  using pointer = element_type*;
  using const_pointer = element_type const*;
  using reference = element_type&;
  using const_reference = element_type const&;
  using iterator = pointer;
  using reverse_iterator = std::reverse_iterator<iterator>;

  static inline constexpr std::size_t extent = Extent;

 private:
  template <typename U, typename V = std::remove_cv_t<U>>
  static inline constexpr bool array_element_match_v =
      std::is_same_v<V, value_type> && std::is_convertible_v<U*, pointer>;

  template <
      typename Rng,
      typename Size = remove_cvref_t<invoke_result_t<access::size_fn, Rng>>,
      typename Data = invoke_result_t<access::data_fn, Rng>,
      typename U = std::remove_pointer_t<Data>>
  static constexpr bool is_range_v =
      !std::is_same_v<bool, Size> && std::is_unsigned_v<Size> &&
      std::is_pointer_v<Data> && array_element_match_v<U>;

  static constexpr size_type subspan_extent(
      size_type const offset, size_type const count) { return {}; }

  pointer data_;
  [[FOLLY_ATTR_NO_UNIQUE_ADDRESS]] span_extent<extent> extent_;

 public:
  template <size_type E = extent>
    requires(E == dynamic_extent || E == 0)
  constexpr span() noexcept : data_{}, extent_{} { }

  constexpr span(pointer const first, size_type const count)
      : data_{first}, extent_{count} { }

  constexpr span(pointer const first, pointer const last)
      : data_{first}, extent_{to_unsigned(last - first)} { }

  template <std::size_t N, std::size_t E = extent>
    requires(E == dynamic_extent || E == N)
  /* implicit */ constexpr span(type_t<element_type> (&arr)[N]) noexcept
      : data_{arr}, extent_{N} { }

  template <typename U, std::size_t N, std::size_t E = extent>
    requires((E == dynamic_extent || E == N) && array_element_match_v<U>)
  /* implicit */ constexpr span(std::array<U, N>& arr) noexcept
      : data_{arr.data()}, extent_{N} { }

  template <typename U, std::size_t N, std::size_t E = extent>
    requires((E == dynamic_extent || E == N) && array_element_match_v<U const>)
  /* implicit */ constexpr span(std::array<U, N> const& arr) noexcept
      : data_{arr.data()}, extent_{N} { }

  template <typename Rng>
    requires is_range_v<Rng&>
  /* implicit */ constexpr span(Rng&& range)
      : data_{access::data(range)}, extent_{access::size(range)} { }

  constexpr span(span const&) = default;

  constexpr span& operator=(span const&) = default;

  constexpr pointer data() const noexcept { return {}; }
  constexpr size_type size() const noexcept { return {}; }
  constexpr size_type size_bytes() const noexcept { return {}; }
  constexpr bool empty() const noexcept { return {}; }

  constexpr iterator begin() const noexcept { return {}; }
  constexpr iterator end() const noexcept { return {}; }
  constexpr reverse_iterator rbegin() const noexcept { return {}; }
  constexpr reverse_iterator rend() const noexcept { return {}; }

  constexpr reference front() const { return {}; }
  constexpr reference back() const { return {}; }
  constexpr reference operator[](size_type const idx) const { return {}; }

  template <
      size_type Offset,
      size_type Count = dynamic_extent,
      typename...,
      size_type E = subspan_extent(Offset, Count)>
  constexpr span<element_type, E> subspan() const { return {}; }

  constexpr span<element_type, dynamic_extent> subspan(
      size_type const offset, size_type const count = dynamic_extent) const { return {}; }

  template <size_type Count>
  constexpr span<element_type, Count> first() const { return {}; }
  constexpr span<element_type, dynamic_extent> first(
      size_type const count) const { return {}; }

  template <size_type Count>
  constexpr span<element_type, Count> last() const { return {}; }
  constexpr span<element_type, dynamic_extent> last(
      size_type const count) const { return {}; }
};

template <typename T, typename EndOrSize>
span(T*, EndOrSize) -> span<T>;

template <typename T, std::size_t N>
span(T (&)[N]) -> span<T, N>;

template <typename T, std::size_t N>
span(std::array<T, N>&) -> span<T, N>;

template <typename T, std::size_t N>
span(const std::array<T, N>&) -> span<const T, N>;

template <typename R>
span(R&&) -> span<std::remove_reference_t<
    iterator_reference_t<decltype(std::begin(std::declval<R&>()))>>>;

} // namespace fallback_span

} // namespace detail

#if __cpp_lib_span >= 202002L

using std::dynamic_extent;
using std::span;

#else

using detail::fallback_span::dynamic_extent;
using detail::fallback_span::span;

#endif

namespace detail {

struct span_cast_impl_fn {
  template <
      template <typename, std::size_t> class Span,
      typename U,
      typename T,
      std::size_t Extent>
  constexpr auto operator()(Span<T, Extent> in, U* castData) const { return {}; }
};

inline constexpr span_cast_impl_fn span_cast_impl;

} // namespace detail

/// static_span_cast
/// static_span_cast_fn
/// reinterpret_span_cast
/// reinterpret_span_cast_fn
/// const_span_cast
/// const_span_cast_fn
///
/// Casts a span to a different span. The result is a span referring to the same
/// region in memory but as a different type.
///
/// Example:
///
///   std::span<std::byte> bytes = ...
///   std::span<int> ints = folly::reinterpret_span_cast<int>(bytes);

template <typename U>
struct static_span_cast_fn {
  template <typename T, std::size_t Extent>
  constexpr auto operator()(detail::fallback_span::span<T, Extent> in) const { return {}; }
#if __cpp_lib_span >= 202002L
  template <typename T, std::size_t Extent>
  constexpr auto operator()(std::span<T, Extent> in) const { return {}; }
#endif
};
template <typename U>
inline constexpr static_span_cast_fn<U> static_span_cast;

template <typename U>
struct reinterpret_span_cast_fn {
  template <typename T, std::size_t Extent>
  constexpr auto operator()(detail::fallback_span::span<T, Extent> in) const { return {}; }
#if __cpp_lib_span >= 202002L
  template <typename T, std::size_t Extent>
  constexpr auto operator()(std::span<T, Extent> in) const { return {}; }
#endif
};
template <typename U>
inline constexpr reinterpret_span_cast_fn<U> reinterpret_span_cast;

template <typename U>
struct const_span_cast_fn {
  template <typename T, std::size_t Extent>
  constexpr auto operator()(detail::fallback_span::span<T, Extent> in) const { return {}; }
#if __cpp_lib_span >= 202002L
  template <typename T, std::size_t Extent>
  constexpr auto operator()(std::span<T, Extent> in) const { return {}; }
#endif
};
template <typename U>
inline constexpr const_span_cast_fn<U> const_span_cast;

namespace detail {

namespace fallback_span {

/// as_bytes
///
/// mimic: std::as_bytes, C++20
template <typename T, std::size_t Extent>
auto as_bytes(span<T, Extent> s) noexcept { __builtin_trap() /* STUB: not implemented */; }

/// as_writable_bytes
///
/// mimic: std::as_writable_bytes, C++20
template <typename T, std::size_t Extent>
  requires(!std::is_const_v<T>)
auto as_writable_bytes(span<T, Extent> s) noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace fallback_span

} // namespace detail

} // namespace folly
