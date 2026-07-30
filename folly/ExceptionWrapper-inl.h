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

#include <folly/Portability.h>

namespace folly {

struct exception_wrapper::with_exception_from_fn_ {
  struct impl_var_ {
    template <typename>
    using apply = void;
  };
  struct impl_arg_ {
    template <typename F>
    using apply = function_arguments_element_t<0, F>;
  };
  struct impl_bye_;
  template <typename Sig, std::size_t NArgs = function_arguments_size_v<Sig>>
  using impl_ = conditional_t<
      function_is_variadic_v<Sig>,
      impl_var_,
      conditional_t<NArgs == 1, impl_arg_, impl_bye_>>;

  template <typename T>
  using member_ = typename member_pointer_traits<T>::member_type;

  template <typename Void, typename>
  struct arg_type_;
  template <class Sig>
  struct arg_type_<std::enable_if_t<std::is_function<Sig>::value>, Sig> {
    using type = typename impl_<Sig>::template apply<Sig>;
  };
  template <class Ptr>
  struct arg_type_<std::enable_if_t<std::is_pointer<Ptr>::value>, Ptr>
      : arg_type_<void, std::remove_pointer_t<Ptr>> {};
  template <class Obj>
  struct arg_type_<void_t<decltype(&Obj::operator())>, Obj>
      : arg_type_<void, member_<decltype(&Obj::operator())>> {};

  // void if Fn is a variadic callable; otherwise the first arg type
  template <typename, typename Fn>
  using apply = _t<arg_type_<void, Fn>>;
};

struct exception_wrapper::with_exception_from_ex_ {
  template <typename Ex, typename>
  using apply = Ex;
};

inline exception_wrapper::exception_wrapper(exception_wrapper&& that) noexcept
    : ptr_{detail::extract_exception_ptr(std::move(that.ptr_))} { __builtin_trap() /* STUB: not implemented */; }

inline exception_wrapper::exception_wrapper(
    std::exception_ptr const& ptr) noexcept
    : ptr_{ptr} { __builtin_trap() /* STUB: not implemented */; }

inline exception_wrapper::exception_wrapper(std::exception_ptr&& ptr) noexcept
    : ptr_{detail::extract_exception_ptr(std::move(ptr))} { __builtin_trap() /* STUB: not implemented */; }

template <
    class Ex,
    class Ex_,
    FOLLY_REQUIRES_DEF(
        Conjunction<
            exception_wrapper::IsStdException<Ex_>,
            exception_wrapper::IsRegularExceptionType<Ex_>>::value)>
inline exception_wrapper::exception_wrapper(Ex&& ex)
    : ptr_{make_exception_ptr_with(std::in_place, std::forward<Ex>(ex))} { __builtin_trap() /* STUB: not implemented */; }

template <
    class Ex,
    class Ex_,
    FOLLY_REQUIRES_DEF(exception_wrapper::IsRegularExceptionType<Ex_>::value)>
inline exception_wrapper::exception_wrapper(std::in_place_t, Ex&& ex)
    : ptr_{make_exception_ptr_with(std::in_place, std::forward<Ex>(ex))} { __builtin_trap() /* STUB: not implemented */; }

template <
    class Ex,
    typename... As,
    FOLLY_REQUIRES_DEF(exception_wrapper::IsRegularExceptionType<Ex>::value)>
inline exception_wrapper::exception_wrapper(
    std::in_place_type_t<Ex>, As&&... as)
    : ptr_{make_exception_ptr_with(
          std::in_place_type<Ex>, std::forward<As>(as)...)} { __builtin_trap() /* STUB: not implemented */; }

inline exception_wrapper& exception_wrapper::operator=(
    exception_wrapper&& that) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void exception_wrapper::swap(exception_wrapper& that) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline exception_wrapper::operator bool() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline bool exception_wrapper::operator!() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void exception_wrapper::reset() { __builtin_trap() /* STUB: not implemented */; }

inline bool exception_wrapper::has_exception_ptr() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline std::exception* exception_wrapper::get_mutable_exception()
    const noexcept { __builtin_trap() /* STUB: not implemented */; }
inline std::exception const* exception_wrapper::get_exception() const noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename Ex>
inline Ex* exception_wrapper::get_mutable_exception() const noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename Ex>
inline Ex const* exception_wrapper::get_exception() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline std::exception_ptr exception_wrapper::to_exception_ptr()
    const& noexcept { __builtin_trap() /* STUB: not implemented */; }

inline std::exception_ptr& exception_wrapper::exception_ptr() & noexcept { __builtin_trap() /* STUB: not implemented */; }
inline std::exception_ptr const& exception_wrapper::exception_ptr()
    const& noexcept { __builtin_trap() /* STUB: not implemented */; }
inline std::exception_ptr&& exception_wrapper::exception_ptr() && noexcept { __builtin_trap() /* STUB: not implemented */; }
inline std::exception_ptr const&& exception_wrapper::exception_ptr()
    const&& noexcept { __builtin_trap() /* STUB: not implemented */; }

inline std::type_info const* exception_wrapper::type() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline folly::fbstring exception_wrapper::what() const { __builtin_trap() /* STUB: not implemented */; }

inline folly::fbstring exception_wrapper::class_name() const { __builtin_trap() /* STUB: not implemented */; }

template <class Ex>
inline bool exception_wrapper::is_compatible_with() const noexcept { __builtin_trap() /* STUB: not implemented */; }

[[noreturn]] inline void exception_wrapper::throw_exception() const { __builtin_trap() /* STUB: not implemented */; }

template <class Ex>
[[noreturn]] inline void exception_wrapper::throw_with_nested(Ex&& ex) const { __builtin_trap() /* STUB: not implemented */; }

template <class This, class Fn>
inline bool exception_wrapper::with_exception_(This&, Fn fn_, tag_t<void>) { __builtin_trap() /* STUB: not implemented */; }

template <class This, class Fn, typename Ex>
inline bool exception_wrapper::with_exception_(This& this_, Fn fn_, tag_t<Ex>) { __builtin_trap() /* STUB: not implemented */; }

template <class Ex, class This, class Fn>
inline bool exception_wrapper::with_exception_(This& this_, Fn fn_) { __builtin_trap() /* STUB: not implemented */; }

template <class This, class... CatchFns>
inline void exception_wrapper::handle_(
    This& this_, char const* name, CatchFns&... fns) { __builtin_trap() /* STUB: not implemented */; }

template <class Ex, class Fn>
inline bool exception_wrapper::with_exception(Fn fn) { __builtin_trap() /* STUB: not implemented */; }
template <class Ex, class Fn>
inline bool exception_wrapper::with_exception(Fn fn) const { __builtin_trap() /* STUB: not implemented */; }

template <class... CatchFns>
inline void exception_wrapper::handle(CatchFns... fns) { __builtin_trap() /* STUB: not implemented */; }
template <class... CatchFns>
inline void exception_wrapper::handle(CatchFns... fns) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
