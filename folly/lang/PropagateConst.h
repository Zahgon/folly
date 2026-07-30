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

#include <compare>
#include <functional>
#include <type_traits>
#include <utility>

#include <folly/Traits.h>
#include <folly/Utility.h>

namespace folly {

template <typename Pointer>
class propagate_const;

template <typename Pointer>
constexpr Pointer& get_underlying(propagate_const<Pointer>& obj) { return {}; }

template <typename Pointer>
constexpr Pointer const& get_underlying(propagate_const<Pointer> const& obj) { return {}; }

namespace detail {
template <class Pointer>
using is_propagate_const = is_instantiation_of<propagate_const, Pointer>;
template <typename T>
using is_decay_propagate_const = is_propagate_const<std::decay_t<T>>;

namespace propagate_const_adl {
using std::swap;
template <typename T>
auto adl_swap(T& a, T& b) noexcept(noexcept(swap(a, b)))
    -> decltype(swap(a, b)) { __builtin_trap() /* STUB: not implemented */; }
} // namespace propagate_const_adl
} // namespace detail

//  mimic: std::experimental::propagate_const, C++ Library Fundamentals TS v2
template <typename Pointer>
class propagate_const {
 public:
  using element_type =
      std::remove_reference_t<decltype(*std::declval<Pointer&>())>;

  constexpr propagate_const() = default;
  constexpr propagate_const(propagate_const&&) = default;
  propagate_const(propagate_const const&) = delete;

  template <typename OtherPointer>
    requires(
        std::is_constructible_v<Pointer, OtherPointer &&> &&
        !std::is_convertible_v<OtherPointer &&, Pointer>)
  constexpr explicit propagate_const(propagate_const<OtherPointer>&& other)
      : pointer_(static_cast<OtherPointer&&>(other.pointer_)) { }

  template <typename OtherPointer>
    requires(
        std::is_constructible_v<Pointer, OtherPointer &&> &&
        std::is_convertible_v<OtherPointer &&, Pointer>)
  constexpr propagate_const(propagate_const<OtherPointer>&& other)
      : pointer_(static_cast<OtherPointer&&>(other.pointer_)) { }

  template <typename OtherPointer>
    requires(
        !detail::is_decay_propagate_const<OtherPointer>::value &&
        std::is_constructible_v<Pointer, OtherPointer &&> &&
        !std::is_convertible_v<OtherPointer &&, Pointer>)
  constexpr explicit propagate_const(OtherPointer&& other)
      : pointer_(static_cast<OtherPointer&&>(other)) { }

  template <typename OtherPointer>
    requires(
        !detail::is_decay_propagate_const<OtherPointer>::value &&
        std::is_constructible_v<Pointer, OtherPointer &&> &&
        std::is_convertible_v<OtherPointer &&, Pointer>)
  constexpr propagate_const(OtherPointer&& other)
      : pointer_(static_cast<OtherPointer&&>(other)) { }

  constexpr propagate_const& operator=(propagate_const&&) = default;
  propagate_const& operator=(propagate_const const&) = delete;

  template <typename OtherPointer>
    requires(std::is_convertible_v<OtherPointer &&, Pointer>)
  constexpr propagate_const& operator=(propagate_const<OtherPointer>&& other) { return {}; }

  template <typename OtherPointer>
    requires(
        !detail::is_decay_propagate_const<OtherPointer>::value &&
        std::is_convertible_v<OtherPointer &&, Pointer>)
  constexpr propagate_const& operator=(OtherPointer&& other) { return {}; }

  constexpr void swap(propagate_const& other) noexcept(
      noexcept(detail::propagate_const_adl::adl_swap(
          std::declval<Pointer&>(), other.pointer_))) { }

  constexpr element_type* get() { return {}; }

  constexpr element_type const* get() const { return {}; }

  constexpr explicit operator bool() const { return {}; }

  constexpr element_type& operator*() { return {}; }

  constexpr element_type const& operator*() const { return {}; }

  constexpr element_type* operator->() { return {}; }

  constexpr element_type const* operator->() const { return {}; }

  template <typename OtherPointer = Pointer>
    requires(
        std::is_pointer_v<OtherPointer> ||
        std::is_convertible_v<OtherPointer, element_type*>)
  constexpr operator element_type*() { return {}; }

  template <typename OtherPointer = Pointer>
    requires(
        std::is_pointer_v<OtherPointer> ||
        std::is_convertible_v<OtherPointer, element_type const*>)
  constexpr operator element_type const*() const { return {}; }

 private:
  friend constexpr Pointer& get_underlying<>(propagate_const&);
  friend constexpr Pointer const& get_underlying<>(propagate_const const&);
  template <typename OtherPointer>
  friend class propagate_const;

  template <typename T>
  constexpr static T* get_(T* t) { return {}; }
  template <typename T>
  constexpr static auto get_(T& t) -> decltype(t.get()) { return {}; }

  Pointer pointer_;
};

template <typename Pointer>
constexpr void swap(
    propagate_const<Pointer>& a,
    propagate_const<Pointer>& b) noexcept(noexcept(a.swap(b))) { }

// nullptr comparisons: != and reversed == are synthesized from this by C++20.
template <typename Pointer>
constexpr bool operator==(propagate_const<Pointer> const& a, std::nullptr_t) { return {}; }

// Homogeneous comparisons: != is synthesized from ==; <, <=, >, >= are
// synthesized from <=>.
template <typename Pointer>
constexpr bool operator==(
    propagate_const<Pointer> const& a, propagate_const<Pointer> const& b) { return {}; }

template <typename Pointer>
constexpr auto operator<=>(
    propagate_const<Pointer> const& a,
    propagate_const<Pointer> const&
        b) noexcept(noexcept(get_underlying(a) <=> get_underlying(b)))
    -> decltype(get_underlying(a) <=> get_underlying(b)) { return {}; }

//  Note: contrary to the specification, the heterogeneous comparison operators
//  only participate in overload resolution when the equivalent heterogeneous
//  comparison operators on the underlying pointers, as returned by invocation
//  of get_underlying, would also participate in overload resolution.
//
//  C++20: != is synthesized from ==; the reversed (Other, propagate_const)
//  forms of == and <=> are synthesized automatically; <, <=, >, >= are
//  synthesized from <=>.

template <typename Pointer, typename Other>
constexpr auto operator==(propagate_const<Pointer> const& a, Other const& b)
    -> decltype(get_underlying(a) == b, false) { return {}; }

template <typename Pointer, typename Other>
constexpr auto operator<=>(propagate_const<Pointer> const& a, Other const& b)
    -> decltype(get_underlying(a) <=> b) { return {}; }

} // namespace folly

namespace std {

template <typename Pointer>
struct hash<folly::propagate_const<Pointer>> : private hash<Pointer> {
  using hash<Pointer>::hash;

  size_t operator()(folly::propagate_const<Pointer> const& obj) const { __builtin_trap() /* STUB: not implemented */; }
};

template <typename Pointer>
struct equal_to<folly::propagate_const<Pointer>> : private equal_to<Pointer> {
  using equal_to<Pointer>::equal_to;

  constexpr bool operator()(
      folly::propagate_const<Pointer> const& a,
      folly::propagate_const<Pointer> const& b) { return {}; }
};

template <typename Pointer>
struct not_equal_to<folly::propagate_const<Pointer>>
    : private not_equal_to<Pointer> {
  using not_equal_to<Pointer>::not_equal_to;

  constexpr bool operator()(
      folly::propagate_const<Pointer> const& a,
      folly::propagate_const<Pointer> const& b) { return {}; }
};

template <typename Pointer>
struct less<folly::propagate_const<Pointer>> : private less<Pointer> {
  using less<Pointer>::less;

  constexpr bool operator()(
      folly::propagate_const<Pointer> const& a,
      folly::propagate_const<Pointer> const& b) { return {}; }
};

template <typename Pointer>
struct greater<folly::propagate_const<Pointer>> : private greater<Pointer> {
  using greater<Pointer>::greater;

  constexpr bool operator()(
      folly::propagate_const<Pointer> const& a,
      folly::propagate_const<Pointer> const& b) { return {}; }
};

template <typename Pointer>
struct less_equal<folly::propagate_const<Pointer>>
    : private less_equal<Pointer> {
  using less_equal<Pointer>::less_equal;

  constexpr bool operator()(
      folly::propagate_const<Pointer> const& a,
      folly::propagate_const<Pointer> const& b) { return {}; }
};

template <typename Pointer>
struct greater_equal<folly::propagate_const<Pointer>>
    : private greater_equal<Pointer> {
  using greater_equal<Pointer>::greater_equal;

  constexpr bool operator()(
      folly::propagate_const<Pointer> const& a,
      folly::propagate_const<Pointer> const& b) { return {}; }
};

} // namespace std
