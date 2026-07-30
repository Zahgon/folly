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

#include <memory>
#include <utility>

#include <folly/Memory.h>
#include <folly/Portability.h>
#include <folly/lang/Exception.h>

namespace folly {

namespace detail {
template <typename T>
inline constexpr bool is_not_null_v = is_instantiation_of_v<not_null, T>;
template <typename T>
struct is_not_null : std::bool_constant<is_not_null_v<T>> {};

template <
    typename T,
    typename = std::enable_if_t<!is_not_null_v<remove_cvref_t<T>>>>
auto maybeUnwrap(T&& t) { __builtin_trap() /* STUB: not implemented */; }
template <typename T, typename NullHandlerT>
auto maybeUnwrap(const not_null_base<T, NullHandlerT>& t) { __builtin_trap() /* STUB: not implemented */; }
template <typename T, typename NullHandlerT>
auto maybeUnwrap(not_null_base<T, NullHandlerT>&& t) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
struct maybe_unwrap_not_null {
  using type = T;
};
template <typename T>
struct maybe_unwrap_not_null<const T> {
  using type = const typename maybe_unwrap_not_null<T>::type;
};
template <typename T>
struct maybe_unwrap_not_null<T&> {
  using type = typename maybe_unwrap_not_null<T>::type&;
};
template <typename T>
struct maybe_unwrap_not_null<T&&> {
  using type = typename maybe_unwrap_not_null<T>::type&&;
};
template <typename PtrT, typename NullHandlerT>
struct maybe_unwrap_not_null<not_null<PtrT, NullHandlerT>> {
  using type = PtrT;
};

template <typename FromT, typename ToT>
struct is_not_null_convertible
    : std::is_convertible<
          typename maybe_unwrap_not_null<FromT>::type,
          typename maybe_unwrap_not_null<ToT>::type> {};

template <typename FromT, typename ToPtrT>
struct is_not_null_nothrow_constructible
    : std::integral_constant<
          bool,
          is_not_null_v<remove_cvref_t<FromT>> &&
              std::is_nothrow_constructible_v<ToPtrT, FromT>> {};

struct secret_guaranteed_not_null : guaranteed_not_null_provider {
  static guaranteed_not_null get() { __builtin_trap() /* STUB: not implemented */; }
};

// In order to be able to cast from not_null<PtrT> to ToT:
//  - It must not already be castable, otherwise the compiler will raise an
//    ambiguity error
//  - PtrT must be castable to ToT
//
// NOTE: We use std::conjunction for short-circuit evaluation to avoid infinite
// template recursion. With std::integral_constant<bool, A && B>, both operands
// are instantiated even when A is false. When external code checks
// std::is_convertible<not_null<PtrT>, U>, this instantiates operator U(),
// whose SFINAE constraint instantiates is_not_null_castable, which would check
// std::is_convertible<not_null<PtrT>, U> again, causing unbounded recursion.
// std::conjunction short-circuits: if the first trait is false_type, the second
// trait is not instantiated, breaking the cycle.
template <typename FromPtrT, typename ToT>
struct is_not_null_castable
    : std::conjunction<
          std::is_convertible<const FromPtrT&, ToT>,
          std::negation<std::is_convertible<
              // No need to specialize based on null handler as it doesn't
              // affect the result.
              const not_null<FromPtrT, default_null_handler>&,
              ToT>>> {};
template <typename FromPtrT, typename ToT>
struct is_not_null_move_castable
    : std::conjunction<
          std::is_convertible<FromPtrT&&, ToT>,
          std::negation<std::is_convertible<
              // No need to specialize based on null handler as it doesn't
              // affect the result.
              not_null<FromPtrT, default_null_handler>&&,
              ToT>>> {};

template <typename T, typename = decltype(*std::declval<T*>() == nullptr)>
inline std::true_type is_comparable_to_nullptr_fn(const T&) { __builtin_trap() /* STUB: not implemented */; }
inline std::false_type is_comparable_to_nullptr_fn(...) { __builtin_trap() /* STUB: not implemented */; }
template <typename T>
constexpr bool is_comparable_to_nullptr_v =
    decltype(is_comparable_to_nullptr_fn(*std::declval<T*>()))::value;
} // namespace detail

[[noreturn]] /*static*/ inline void default_null_handler::handle_terminate(
    const char* const msg) { __builtin_trap() /* STUB: not implemented */; }

[[noreturn]] /*static*/ inline void default_null_handler::handle_throw(
    const char* const msg) { __builtin_trap() /* STUB: not implemented */; }

template <typename PtrT, typename NullHandlerT>
template <typename U>
not_null_base<PtrT, NullHandlerT>::not_null_base(U&& u, private_tag)
    : ptr_(detail::maybeUnwrap(std::forward<U>(u))) { __builtin_trap() /* STUB: not implemented */; }

template <typename PtrT, typename NullHandlerT>
not_null_base<PtrT, NullHandlerT>::not_null_base(
    PtrT&& ptr, guaranteed_not_null_provider::guaranteed_not_null) noexcept
    : ptr_(std::move(ptr)) { __builtin_trap() /* STUB: not implemented */; }

template <typename PtrT, typename NullHandlerT>
template <typename U>
  requires detail::is_not_null_convertible<U&&, PtrT>::value
not_null_base<PtrT, NullHandlerT>::
    not_null_base(U&& u, implicit_tag<true>) noexcept(
        detail::is_not_null_nothrow_constructible<U&&, PtrT>::value)
    : not_null_base(std::forward<U>(u), private_tag{}) { __builtin_trap() /* STUB: not implemented */; }

template <typename PtrT, typename NullHandlerT>
template <typename U>
  requires(!detail::is_not_null_convertible<U &&, PtrT>::value)
not_null_base<PtrT, NullHandlerT>::
    not_null_base(U&& u, implicit_tag<false>) noexcept(
        detail::is_not_null_nothrow_constructible<U&&, PtrT>::value)
    : not_null_base(std::forward<U>(u), private_tag{}) { __builtin_trap() /* STUB: not implemented */; }

template <typename PtrT, typename NullHandlerT>
typename not_null_base<PtrT, NullHandlerT>::element_type&
not_null_base<PtrT, NullHandlerT>::operator*() const noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename PtrT, typename NullHandlerT>
const PtrT& not_null_base<PtrT, NullHandlerT>::operator->() const noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename PtrT, typename NullHandlerT>
not_null_base<PtrT, NullHandlerT>::operator const PtrT&() const& noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename PtrT, typename NullHandlerT>
not_null_base<PtrT, NullHandlerT>::operator PtrT&&() && noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename PtrT, typename NullHandlerT>
template <typename U, typename>
not_null_base<PtrT, NullHandlerT>::operator U() const& noexcept(
    std::is_nothrow_constructible_v<U, const PtrT&>) { __builtin_trap() /* STUB: not implemented */; }

template <typename PtrT, typename NullHandlerT>
template <typename U, typename>
not_null_base<PtrT, NullHandlerT>::operator U() && noexcept(
    std::is_nothrow_constructible_v<U, PtrT&&>) { __builtin_trap() /* STUB: not implemented */; }

template <typename PtrT, typename NullHandlerT>
void not_null_base<PtrT, NullHandlerT>::swap(not_null_base& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename PtrT, typename NullHandlerT>
const PtrT& not_null_base<PtrT, NullHandlerT>::unwrap() const& noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename PtrT, typename NullHandlerT>
PtrT&& not_null_base<PtrT, NullHandlerT>::unwrap() && noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename PtrT, typename NullHandlerT>
PtrT& not_null_base<PtrT, NullHandlerT>::mutable_unwrap() noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename PtrT, typename NullHandlerT>
void not_null_base<PtrT, NullHandlerT>::throw_if_null() const { __builtin_trap() /* STUB: not implemented */; }

template <typename PtrT, typename NullHandlerT>
template <typename T>
void not_null_base<PtrT, NullHandlerT>::throw_if_null(const T& ptr) { __builtin_trap() /* STUB: not implemented */; }

template <typename PtrT, typename NullHandlerT>
template <typename T>
void not_null_base<PtrT, NullHandlerT>::terminate_if_null(const T& ptr) { __builtin_trap() /* STUB: not implemented */; }

template <typename PtrT, typename NullHandlerT>
template <typename Deleter>
Deleter&& not_null_base<PtrT, NullHandlerT>::forward_or_throw_if_null(
    Deleter&& deleter) { __builtin_trap() /* STUB: not implemented */; }

/**
 * not_null<std::unique_ptr<>> specialization.
 */
template <typename T, typename Deleter, typename NullHandlerT>
not_null<std::unique_ptr<T, Deleter>, NullHandlerT>::not_null(
    pointer p, const Deleter& d)
    : not_null_base<std::unique_ptr<T, Deleter>, NullHandlerT>(
          std::unique_ptr<T, Deleter>(
              std::move(p).unwrap(), this->forward_or_throw_if_null(d)),
          guaranteed_not_null_provider::guaranteed_not_null()) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename Deleter, typename NullHandlerT>
not_null<std::unique_ptr<T, Deleter>, NullHandlerT>::not_null(
    pointer p, Deleter&& d)
    : not_null_base<std::unique_ptr<T, Deleter>, NullHandlerT>(
          std::unique_ptr<T, Deleter>(
              std::move(p).unwrap(),
              this->forward_or_throw_if_null(std::move(d))),
          guaranteed_not_null_provider::guaranteed_not_null()) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename Deleter, typename NullHandlerT>
void not_null<std::unique_ptr<T, Deleter>, NullHandlerT>::reset(
    pointer ptr) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename Deleter, typename NullHandlerT>
typename not_null<std::unique_ptr<T, Deleter>, NullHandlerT>::pointer
not_null<std::unique_ptr<T, Deleter>, NullHandlerT>::get() const noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename Deleter, typename NullHandlerT>
Deleter&
not_null<std::unique_ptr<T, Deleter>, NullHandlerT>::get_deleter() noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename Deleter, typename NullHandlerT>
const Deleter&
not_null<std::unique_ptr<T, Deleter>, NullHandlerT>::get_deleter()
    const noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename... Args>
not_null_unique_ptr<T> make_not_null_unique(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

/**
 * not_null<std::shared_ptr<>> specialization.
 */
template <typename T, typename NullHandlerT>
template <typename U, typename Deleter>
not_null<std::shared_ptr<T>, NullHandlerT>::not_null(U* ptr, Deleter d)
    : not_null_base<std::shared_ptr<T>, NullHandlerT>(std::shared_ptr<T>(
          ptr, this->forward_or_throw_if_null(std::move(d)))) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename NullHandlerT>
template <typename U, typename Deleter, typename UNullHandlerT>
not_null<std::shared_ptr<T>, NullHandlerT>::not_null(
    not_null<U*, UNullHandlerT> ptr, Deleter d)
    : not_null_base<std::shared_ptr<T>, NullHandlerT>(
          std::shared_ptr<T>(
              ptr.unwrap(), this->forward_or_throw_if_null(std::move(d))),
          guaranteed_not_null_provider::guaranteed_not_null()) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename NullHandlerT>
template <typename U>
not_null<std::shared_ptr<T>, NullHandlerT>::not_null(
    const std::shared_ptr<U>& r,
    not_null<element_type*, NullHandlerT> ptr) noexcept
    : not_null_base<std::shared_ptr<T>, NullHandlerT>(
          std::shared_ptr<T>(r, ptr.unwrap()),
          guaranteed_not_null_provider::guaranteed_not_null()) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename NullHandlerT>
template <typename U, typename UNullHandlerT>
not_null<std::shared_ptr<T>, NullHandlerT>::not_null(
    const not_null<std::shared_ptr<U>, UNullHandlerT>& r,
    not_null<element_type*, NullHandlerT> ptr) noexcept
    : not_null_base<std::shared_ptr<T>, NullHandlerT>(
          std::shared_ptr<T>(r.unwrap(), ptr.unwrap()),
          guaranteed_not_null_provider::guaranteed_not_null()) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename NullHandlerT>
template <typename U>
not_null<std::shared_ptr<T>, NullHandlerT>::not_null(
    std::shared_ptr<U>&& r, not_null<element_type*, NullHandlerT> ptr) noexcept
    : not_null_base<std::shared_ptr<T>, NullHandlerT>(
          std::shared_ptr<T>(std::move(r), ptr.unwrap()),
          guaranteed_not_null_provider::guaranteed_not_null()) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename NullHandlerT>
template <typename U, typename UNullHandlerT>
not_null<std::shared_ptr<T>, NullHandlerT>::not_null(
    not_null<std::shared_ptr<U>, UNullHandlerT>&& r,
    not_null<element_type*, NullHandlerT> ptr) noexcept
    : not_null_base<std::shared_ptr<T>, NullHandlerT>(
          std::shared_ptr<T>(std::move(r).unwrap(), ptr.unwrap()),
          guaranteed_not_null_provider::guaranteed_not_null()) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename NullHandlerT>
template <typename U>
void not_null<std::shared_ptr<T>, NullHandlerT>::reset(U* ptr) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename NullHandlerT>
template <typename U, typename UNullHandlerT>
void not_null<std::shared_ptr<T>, NullHandlerT>::reset(
    not_null<U*, UNullHandlerT> ptr) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename NullHandlerT>
template <typename U, typename Deleter>
void not_null<std::shared_ptr<T>, NullHandlerT>::reset(U* ptr, Deleter d) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename NullHandlerT>
template <typename U, typename Deleter, typename UNullHandlerT>
void not_null<std::shared_ptr<T>, NullHandlerT>::reset(
    not_null<U*, UNullHandlerT> ptr, Deleter d) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename NullHandlerT>
typename not_null<std::shared_ptr<T>, NullHandlerT>::pointer
not_null<std::shared_ptr<T>, NullHandlerT>::get() const noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename NullHandlerT>
long not_null<std::shared_ptr<T>, NullHandlerT>::use_count() const noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename NullHandlerT>
template <typename U>
bool not_null<std::shared_ptr<T>, NullHandlerT>::owner_before(
    const std::shared_ptr<U>& other) const noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename NullHandlerT>
template <typename U, typename UNullHandlerT>
bool not_null<std::shared_ptr<T>, NullHandlerT>::owner_before(
    const not_null<std::shared_ptr<U>, UNullHandlerT>& other) const noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename... Args>
not_null_shared_ptr<T> make_not_null_shared(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename Alloc, typename... Args>
not_null_shared_ptr<T> allocate_not_null_shared(
    const Alloc& alloc, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Comparators.
 */
#define FB_NOT_NULL_MK_OP(op)                                                  \
  template <typename PtrT, typename T, typename LhsNullHandlerT>               \
  bool operator op(const not_null<PtrT, LhsNullHandlerT>& lhs, const T& rhs) { \
    return lhs.unwrap() op rhs;                                                \
  }                                                                            \
  template <typename PtrT, typename T, typename RhsNullHandlerT, typename>     \
  bool operator op(const T& lhs, const not_null<PtrT, RhsNullHandlerT>& rhs) { \
    return lhs op rhs.unwrap();                                                \
  }

FB_NOT_NULL_MK_OP(==)
FB_NOT_NULL_MK_OP(!=)
FB_NOT_NULL_MK_OP(<)
FB_NOT_NULL_MK_OP(<=)
FB_NOT_NULL_MK_OP(>)
FB_NOT_NULL_MK_OP(>=)
#undef FB_NOT_NULL_MK_OP

/**
 * Output.
 */
template <typename U, typename V, typename PtrT, typename NullHandlerT>
std::basic_ostream<U, V>& operator<<(
    std::basic_ostream<U, V>& os, const not_null<PtrT, NullHandlerT>& ptr) {
  return os << ptr.unwrap();
}

/**
 * Swap
 */
template <typename PtrT>
void swap(not_null<PtrT>& lhs, not_null<PtrT>& rhs) noexcept { __builtin_trap() /* STUB: not implemented */; }

/**
 * Getters
 */
template <typename Deleter, typename T, typename NullHandlerT>
Deleter* get_deleter(const not_null_shared_ptr<T, NullHandlerT>& ptr) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Casting
 */
template <
    typename T,
    typename U,
    typename TNullHandlerT,
    typename UNullHandlerT>
not_null_shared_ptr<T, TNullHandlerT> static_pointer_cast(
    const not_null_shared_ptr<U, UNullHandlerT>& r) { __builtin_trap() /* STUB: not implemented */; }
template <
    typename T,
    typename U,
    typename TNullHandlerT,
    typename UNullHandlerT>
not_null_shared_ptr<T, TNullHandlerT> static_pointer_cast(
    not_null_shared_ptr<U, UNullHandlerT>&& r) { __builtin_trap() /* STUB: not implemented */; }
template <typename T, typename U, typename UNullHandlerT>
std::shared_ptr<T> dynamic_pointer_cast(
    const not_null_shared_ptr<U, UNullHandlerT>& r) { __builtin_trap() /* STUB: not implemented */; }
template <typename T, typename U, typename UNullHandlerT>
std::shared_ptr<T> dynamic_pointer_cast(
    not_null_shared_ptr<U, UNullHandlerT>&& r) { __builtin_trap() /* STUB: not implemented */; }
template <
    typename T,
    typename U,
    typename TNullHandlerT,
    typename UNullHandlerT>
not_null_shared_ptr<T, TNullHandlerT> const_pointer_cast(
    const not_null_shared_ptr<U, UNullHandlerT>& r) { __builtin_trap() /* STUB: not implemented */; }
template <
    typename T,
    typename U,
    typename TNullHandlerT,
    typename UNullHandlerT>
not_null_shared_ptr<T, TNullHandlerT> const_pointer_cast(
    not_null_shared_ptr<U, UNullHandlerT>&& r) { __builtin_trap() /* STUB: not implemented */; }
template <
    typename T,
    typename U,
    typename TNullHandlerT,
    typename UNullHandlerT>
not_null_shared_ptr<T, TNullHandlerT> reinterpret_pointer_cast(
    const not_null_shared_ptr<U, UNullHandlerT>& r) { __builtin_trap() /* STUB: not implemented */; }
template <
    typename T,
    typename U,
    typename TNullHandlerT,
    typename UNullHandlerT>
not_null_shared_ptr<T, TNullHandlerT> reinterpret_pointer_cast(
    not_null_shared_ptr<U, UNullHandlerT>&& r) { __builtin_trap() /* STUB: not implemented */; }

static_assert(
    std::is_same_v<decltype(not_null(std::declval<int*>())), not_null<int*>>);

static_assert(std::is_same_v<
              decltype(not_null(std::declval<std::unique_ptr<int>>())),
              not_null_unique_ptr<int>>);

static_assert(std::is_same_v<
              decltype(not_null(std::declval<std::unique_ptr<int>&&>())),
              not_null_unique_ptr<int>>);

static_assert(std::is_same_v<
              decltype(not_null(std::declval<const std::shared_ptr<int>&>())),
              not_null_shared_ptr<int>>);

} // namespace folly
