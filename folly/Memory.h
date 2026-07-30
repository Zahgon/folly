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

#include <cassert>
#include <cerrno>
#include <cstddef>
#include <cstdlib>
#include <exception>
#include <limits>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>

#include <folly/ConstexprMath.h>
#include <folly/Likely.h>
#include <folly/Portability.h>
#include <folly/Traits.h>
#include <folly/Utility.h>
#include <folly/functional/Invoke.h>
#include <folly/lang/Align.h>
#include <folly/lang/Exception.h>
#include <folly/lang/Thunk.h>
#include <folly/portability/Config.h>
#include <folly/portability/Constexpr.h>
#include <folly/portability/Malloc.h>

namespace folly {

namespace access {

/// to_address_fn
/// to_address
///
/// mimic: std::to_address (C++20)
///
/// adapted from: https://en.cppreference.com/w/cpp/memory/to_address, CC-BY-SA
struct to_address_fn {
 private:
  template <template <typename...> typename T, typename A, typename... B>
  static tag_t<A> get_first_arg(tag_t<T<A, B...>>);
  template <typename T>
  using first_arg_of = type_list_element_t<0, decltype(get_first_arg(tag<T>))>;
  template <typename T>
  using detect_element_type = typename T::element_type;
  template <typename T>
  using element_type_of =
      detected_or_t<first_arg_of<T>, detect_element_type, T>;

  template <typename T>
  using detect_to_address =
      decltype(std::pointer_traits<T>::to_address(FOLLY_DECLVAL(T const&)));

  template <typename T>
  static inline constexpr bool use_pointer_traits_to_address = Conjunction<
      is_detected<element_type_of, T>,
      is_detected<detect_to_address, T>>::value;

 public:
  template <typename T>
  constexpr T* operator()(T* p) const noexcept { return {}; }

  template <typename T>
  constexpr auto operator()(T const& p) const noexcept { return {}; }
};
inline constexpr to_address_fn to_address;

} // namespace access

#if (defined(_POSIX_C_SOURCE) && _POSIX_C_SOURCE >= 200112L) || \
    (defined(_XOPEN_SOURCE) && _XOPEN_SOURCE >= 600) ||         \
    (defined(__ANDROID__) && (__ANDROID_API__ > 16)) ||         \
    (defined(__APPLE__)) || defined(__FreeBSD__) || defined(__wasm__)

inline void* aligned_malloc(size_t size, size_t align) { __builtin_trap() /* STUB: not implemented */; }

inline void aligned_free(void* aligned_ptr) { __builtin_trap() /* STUB: not implemented */; }

#elif defined(_WIN32)

inline void* aligned_malloc(size_t size, size_t align) { __builtin_trap() /* STUB: not implemented */; }

inline void aligned_free(void* aligned_ptr) { __builtin_trap() /* STUB: not implemented */; }

#else

inline void* aligned_malloc(size_t size, size_t align) { __builtin_trap() /* STUB: not implemented */; }

inline void aligned_free(void* aligned_ptr) { __builtin_trap() /* STUB: not implemented */; }

#endif

namespace detail {
template <typename Alloc, size_t kAlign, bool kAllocate>
void rawOverAlignedImpl(Alloc const& alloc, size_t n, void*& raw) { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail

// Works like std::allocator_traits<Alloc>::allocate, but handles
// over-aligned types.  Feel free to manually specify any power of two as
// the Align template arg.  Must be matched with deallocateOverAligned.
// allocationBytesForOverAligned will give you the number of bytes that
// this function actually requests.
template <
    typename Alloc,
    size_t kAlign = alignof(typename std::allocator_traits<Alloc>::value_type)>
typename std::allocator_traits<Alloc>::pointer allocateOverAligned(
    Alloc const& alloc, size_t n) { __builtin_trap() /* STUB: not implemented */; }

template <
    typename Alloc,
    size_t kAlign = alignof(typename std::allocator_traits<Alloc>::value_type)>
void deallocateOverAligned(
    Alloc const& alloc,
    typename std::allocator_traits<Alloc>::pointer ptr,
    size_t n) { __builtin_trap() /* STUB: not implemented */; }

template <
    typename Alloc,
    size_t kAlign = alignof(typename std::allocator_traits<Alloc>::value_type)>
size_t allocationBytesForOverAligned(size_t n) { __builtin_trap() /* STUB: not implemented */; }

/**
 * static_function_deleter
 *
 * So you can write this:
 *
 *      using RSA_deleter = folly::static_function_deleter<RSA, &RSA_free>;
 *      auto rsa = std::unique_ptr<RSA, RSA_deleter>(RSA_new());
 *      RSA_generate_key_ex(rsa.get(), bits, exponent, nullptr);
 *      rsa = nullptr;  // calls RSA_free(rsa.get())
 *
 * This would be sweet as well for BIO, but unfortunately BIO_free has signature
 * int(BIO*) while we require signature void(BIO*). So you would need to make a
 * wrapper for it:
 *
 *      inline void BIO_free_fb(BIO* bio) { CHECK_EQ(1, BIO_free(bio)); }
 *      using BIO_deleter = folly::static_function_deleter<BIO, &BIO_free_fb>;
 *      auto buf = std::unique_ptr<BIO, BIO_deleter>(BIO_new(BIO_s_mem()));
 *      buf = nullptr;  // calls BIO_free(buf.get())
 */

template <typename T, void (*f)(T*)>
struct static_function_deleter {
  void operator()(T* t) const { __builtin_trap() /* STUB: not implemented */; }
};

/**
 *  to_shared_ptr
 *
 *  Convert unique_ptr to shared_ptr without specifying the template type
 *  parameter and letting the compiler deduce it.
 *
 *  So you can write this:
 *
 *      auto sptr = to_shared_ptr(getSomethingUnique<T>());
 *
 *  Instead of this:
 *
 *      auto sptr = shared_ptr<T>(getSomethingUnique<T>());
 *
 *  Useful when `T` is long, such as:
 *
 *      using T = foobar::FooBarAsyncClient;
 */
template <typename T, typename D>
std::shared_ptr<T> to_shared_ptr(std::unique_ptr<T, D>&& ptr) { __builtin_trap() /* STUB: not implemented */; }

/**
 *  to_shared_ptr_aliasing
 */
template <typename T, typename U>
std::shared_ptr<U> to_shared_ptr_aliasing(std::shared_ptr<T> const& r, U* ptr) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename U>
std::shared_ptr<U> to_shared_ptr_aliasing(std::shared_ptr<T>&& r, U* ptr) { __builtin_trap() /* STUB: not implemented */; }

/**
 *  to_shared_ptr_non_owning
 */
template <typename U>
std::shared_ptr<U> to_shared_ptr_non_owning(U* ptr) { __builtin_trap() /* STUB: not implemented */; }

/**
 *  to_weak_ptr
 *
 *  Make a weak_ptr and return it from a shared_ptr without specifying the
 *  template type parameter and letting the compiler deduce it.
 *
 *  So you can write this:
 *
 *      auto wptr = to_weak_ptr(getSomethingShared<T>());
 *
 *  Instead of this:
 *
 *      auto wptr = weak_ptr<T>(getSomethingShared<T>());
 *
 *  Useful when `T` is long, such as:
 *
 *      using T = foobar::FooBarAsyncClient;
 */
template <typename T>
std::weak_ptr<T> to_weak_ptr(const std::shared_ptr<T>& ptr) { __builtin_trap() /* STUB: not implemented */; }

#if defined(__GLIBCXX__)
namespace detail {
void weak_ptr_set_stored_ptr(std::weak_ptr<void>& w, void* ptr);

template <typename Tag, void* std::__weak_ptr<void>::* WeakPtr_Ptr_Field>
struct GenerateWeakPtrInternalsAccessor {
  friend void weak_ptr_set_stored_ptr(std::weak_ptr<void>& w, void* ptr) { __builtin_trap() /* STUB: not implemented */; }
};

// Each template instantiation of GenerateWeakPtrInternalsAccessor must
// be a new type, to avoid ODR problems.  We do this by tagging it with
// a type from an anon namespace.
namespace {
struct MemoryAnonTag {};
} // namespace

template struct GenerateWeakPtrInternalsAccessor<
    MemoryAnonTag,
    &std::__weak_ptr<void>::_M_ptr>;
} // namespace detail
#endif

/**
 *  to_weak_ptr_aliasing
 *
 *  Like to_weak_ptr, but arranges that lock().get() on the returned
 *  pointer points to ptr rather than r.get().
 *
 *  Equivalent to:
 *
 *      to_weak_ptr(std::shared_ptr<U>(r, ptr))
 *
 *  For libstdc++, ABI-specific tricks are used to optimize the
 *  implementation.
 */
template <typename T, typename U>
std::weak_ptr<U> to_weak_ptr_aliasing(const std::shared_ptr<T>& r, U* ptr) { __builtin_trap() /* STUB: not implemented */; }

/**
 * fmap_shared_ptr_aliasing
 *
 * This is a helper method that allows one to get aliased shared_ptr to an inner
 * object inside another shared_ptr. For example, if you have an object of type
 * T that contains field of type U, you can use this method to get a shared
 * pointer to the field U by calling `fmap_shared_ptr_aliasing(ptrToT, getU)`
 * where `getU` is a function that returns a pointer to that field.
 * @param getU a function that returns a const pointer to the field of type U by
 * taking a `const T*` as an argument.
 * @return a shared_ptr to the field U or nullptr if the owner is
 * nullptr or getU returns nullptr.
 */
template <
    typename T,
    typename GetU,
    typename U = std::remove_pointer_t<std::invoke_result_t<GetU&, const T*>>>
std::shared_ptr<U> fmap_shared_ptr_aliasing(
    const std::shared_ptr<T>& owner, GetU getU) { __builtin_trap() /* STUB: not implemented */; }

template <
    typename T,
    typename GetU,
    typename U = std::remove_pointer_t<std::invoke_result_t<GetU&, const T*>>>
std::shared_ptr<U> fmap_shared_ptr_aliasing(
    std::shared_ptr<T>&& owner, GetU getU) { __builtin_trap() /* STUB: not implemented */; }

template <typename GetU>
auto fmap_shared_ptr_aliasing(std::nullptr_t owner, GetU&& getU) = delete;

/**
 *  copy_to_unique_ptr
 *
 *  Move or copy the argument to the heap and return it owned by a unique_ptr.
 *
 *  Like std::make_unique, but deduces the type of the owned object.
 */
template <typename T>
std::unique_ptr<remove_cvref_t<T>> copy_to_unique_ptr(T&& t) { __builtin_trap() /* STUB: not implemented */; }

/**
 *  copy_to_shared_ptr
 *
 *  Move or copy the argument to the heap and return it owned by a shared_ptr.
 *
 *  Like make_shared, but deduces the type of the owned object.
 */
template <typename T>
std::shared_ptr<remove_cvref_t<T>> copy_to_shared_ptr(T&& t) { __builtin_trap() /* STUB: not implemented */; }

/**
 *  copy_through_unique_ptr
 *
 *  If the argument is nonnull, allocates a copy of its pointee.
 */
template <typename T>
std::unique_ptr<T> copy_through_unique_ptr(const std::unique_ptr<T>& t) { __builtin_trap() /* STUB: not implemented */; }

/**
 *  copy_through_shared_ptr
 *
 *  If the argument is nonnull, allocates a copy of its pointee.
 */
template <typename T>
std::shared_ptr<T> copy_through_shared_ptr(const std::shared_ptr<T>& t) { __builtin_trap() /* STUB: not implemented */; }

//  erased_unique_ptr
//
//  A type-erased smart-ptr with unique ownership to a heap-allocated object.
using erased_unique_ptr = std::unique_ptr<void, void (*)(void*)>;

namespace detail {
// for erased_unique_ptr with types that specialize default_delete
template <typename T>
void erased_unique_ptr_delete(void* ptr) { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail

//  to_erased_unique_ptr
//
//  Converts an owning pointer to an object to an erased_unique_ptr.
template <typename T>
erased_unique_ptr to_erased_unique_ptr(T* const ptr) noexcept { __builtin_trap() /* STUB: not implemented */; }

//  to_erased_unique_ptr
//
//  Converts an owning std::unique_ptr to an erased_unique_ptr.
template <typename T>
erased_unique_ptr to_erased_unique_ptr(std::unique_ptr<T> ptr) noexcept { __builtin_trap() /* STUB: not implemented */; }

//  make_erased_unique
//
//  Allocate an object of the T on the heap, constructed with a..., and return
//  an owning erased_unique_ptr to it.
template <typename T, typename... A>
erased_unique_ptr make_erased_unique(A&&... a) { __builtin_trap() /* STUB: not implemented */; }

//  copy_to_erased_unique_ptr
//
//  Copy an object to the heap and return an owning erased_unique_ptr to it.
template <typename T>
erased_unique_ptr copy_to_erased_unique_ptr(T&& obj) { __builtin_trap() /* STUB: not implemented */; }

//  empty_erased_unique_ptr
//
//  Return an empty erased_unique_ptr.
inline erased_unique_ptr empty_erased_unique_ptr() { __builtin_trap() /* STUB: not implemented */; }

/*
 * allocator_delete
 *
 * A deleter which automatically works with a given allocator.
 *
 * Derives from the allocator to take advantage of the empty base
 * optimization when possible.
 */
template <typename Alloc>
class allocator_delete : private std::remove_reference<Alloc>::type {
 private:
  using allocator_type = typename std::remove_reference<Alloc>::type;
  using allocator_traits = std::allocator_traits<allocator_type>;
  using value_type = typename allocator_traits::value_type;
  using pointer = typename allocator_traits::pointer;

 public:
  allocator_delete() = default;
  allocator_delete(allocator_delete const&) = default;
  allocator_delete(allocator_delete&&) = default;
  allocator_delete& operator=(allocator_delete const&) = default;
  allocator_delete& operator=(allocator_delete&&) = default;

  explicit allocator_delete(const allocator_type& alloc)
      : allocator_type(alloc) { __builtin_trap() /* STUB: not implemented */; }

  explicit allocator_delete(allocator_type&& alloc)
      : allocator_type(std::move(alloc)) { __builtin_trap() /* STUB: not implemented */; }

  template <typename U>
  allocator_delete(const allocator_delete<U>& other)
      : allocator_type(other.get_allocator()) { __builtin_trap() /* STUB: not implemented */; }

  allocator_type const& get_allocator() const { __builtin_trap() /* STUB: not implemented */; }

  void operator()(pointer p) const { __builtin_trap() /* STUB: not implemented */; }
};

/**
 * allocate_unique, like std::allocate_shared but for std::unique_ptr
 */
template <typename T, typename Alloc, typename... Args>
std::unique_ptr<
    T,
    allocator_delete<
        typename std::allocator_traits<Alloc>::template rebind_alloc<T>>>
allocate_unique(Alloc const& alloc, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

struct SysBufferDeleter {
  void operator()(void* ptr) { __builtin_trap() /* STUB: not implemented */; }
};
using SysBufferUniquePtr = std::unique_ptr<void, SysBufferDeleter>;

inline SysBufferUniquePtr allocate_sys_buffer(std::size_t size) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
