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

/*
 * Nicholas Ormrod      (njormrod)
 * Andrei Alexandrescu  (aalexandre)
 *
 * FBVector is Facebook's drop-in implementation of std::vector. It has special
 * optimizations for use with relocatable types and jemalloc.
 */

#pragma once

//=============================================================================
// headers

#include <algorithm>
#include <cassert>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>

#include <folly/CppAttributes.h>
#include <folly/FormatTraits.h>
#include <folly/Likely.h>
#include <folly/ScopeGuard.h>
#include <folly/Traits.h>
#include <folly/lang/CheckedMath.h>
#include <folly/lang/Exception.h>
#include <folly/lang/Hint.h>
#include <folly/memory/Malloc.h>

//=============================================================================
// forward declaration

namespace folly {
template <class T, class Allocator = std::allocator<T>>
class fbvector;
} // namespace folly

//=============================================================================
// unrolling

#define FOLLY_FBV_UNROLL_PTR(first, last, OP)     \
  do {                                            \
    for (; (last) - (first) >= 4; (first) += 4) { \
      OP(((first) + 0));                          \
      OP(((first) + 1));                          \
      OP(((first) + 2));                          \
      OP(((first) + 3));                          \
    }                                             \
    for (; (first) != (last); ++(first))          \
      OP((first));                                \
  } while (0)

//=============================================================================
///////////////////////////////////////////////////////////////////////////////
//                                                                           //
//                              fbvector class                               //
//                                                                           //
///////////////////////////////////////////////////////////////////////////////

namespace folly {

namespace detail {
inline void* thunk_return_nullptr() { __builtin_trap() /* STUB: not implemented */; }

template <class T>
inline constexpr bool fbvector_should_pass_by_value =
    std::is_trivially_copyable_v<T> &&
    sizeof(T) <= 16; // don't force large structures to be passed by value

template <class T>
using fbvector_value_param_t =
    std::conditional_t<fbvector_should_pass_by_value<T>, T, const T&>;
} // namespace detail

template <class T, class Allocator>
class fbvector {
  //===========================================================================
  //---------------------------------------------------------------------------
  // implementation
 private:
  using A = std::allocator_traits<Allocator>;

  struct Impl : public Allocator {
    // typedefs
    using pointer = typename A::pointer;
    using size_type = typename A::size_type;

    // data
    pointer b_, e_, z_;

    // constructors
    Impl() : Allocator(), b_(nullptr), e_(nullptr), z_(nullptr) { __builtin_trap() /* STUB: not implemented */; }
    /* implicit */ Impl(const Allocator& alloc)
        : Allocator(alloc), b_(nullptr), e_(nullptr), z_(nullptr) { __builtin_trap() /* STUB: not implemented */; }
    /* implicit */ Impl(Allocator&& alloc)
        : Allocator(std::move(alloc)), b_(nullptr), e_(nullptr), z_(nullptr) { __builtin_trap() /* STUB: not implemented */; }

    /* implicit */ Impl(size_type n, const Allocator& alloc = Allocator())
        : Allocator(alloc) { __builtin_trap() /* STUB: not implemented */; }

    Impl(Impl&& other) noexcept
        : Allocator(std::move(other)),
          b_(other.b_),
          e_(other.e_),
          z_(other.z_) { __builtin_trap() /* STUB: not implemented */; }

    // destructor
    ~Impl() { __builtin_trap() /* STUB: not implemented */; }

    // allocation
    // note that 'allocate' and 'deallocate' are inherited from Allocator
    T* D_allocate(size_type n) { __builtin_trap() /* STUB: not implemented */; }

    void D_deallocate(T* p, size_type n) noexcept { __builtin_trap() /* STUB: not implemented */; }

    // helpers
    void swapData(Impl& other) { __builtin_trap() /* STUB: not implemented */; }

    // data ops
    inline void destroy() noexcept { __builtin_trap() /* STUB: not implemented */; }

    void init(size_type n) { __builtin_trap() /* STUB: not implemented */; }

    void set(pointer newB, size_type newSize, size_type newCap) { __builtin_trap() /* STUB: not implemented */; }

    void reset(size_type newCap) { __builtin_trap() /* STUB: not implemented */; }
    void reset() { __builtin_trap() /* STUB: not implemented */; }
  } impl_;

  static void swap(Impl& a, Impl& b) { __builtin_trap() /* STUB: not implemented */; }

  //===========================================================================
  //---------------------------------------------------------------------------
  // types and constants
 public:
  using value_type = T;
  using reference = value_type&;
  using const_reference = const value_type&;
  using iterator = T*;
  using const_iterator = const T*;
  using size_type = size_t;
  using difference_type = typename std::make_signed<size_type>::type;
  using allocator_type = Allocator;
  using pointer = typename A::pointer;
  using const_pointer = typename A::const_pointer;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

 private:
  static constexpr bool kUsingStdAllocator =
      std::is_same<Allocator, std::allocator<T>>::value;
  using moveIsSwap = std::bool_constant<
      kUsingStdAllocator || A::propagate_on_container_move_assignment::value>;

  //===========================================================================
  //---------------------------------------------------------------------------
  // allocator helpers

  //---------------------------------------------------------------------------
  // allocate

  T* M_allocate(size_type n) { __builtin_trap() /* STUB: not implemented */; }

  //---------------------------------------------------------------------------
  // deallocate

  void M_deallocate(T* p, size_type n) noexcept { __builtin_trap() /* STUB: not implemented */; }

  //---------------------------------------------------------------------------
  // construct

  // GCC is very sensitive to the exact way that construct is called. For
  //  that reason there are several different specializations of construct.

  template <typename U, typename... Args>
  void M_construct(U* p, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  template <typename U, typename... Args>
  static void S_construct(U* p, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  template <typename U, typename... Args>
  static void S_construct_a(Allocator& a, U* p, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  // scalar optimization
  // TODO we can expand this optimization to: default copyable and assignable
  template <
      typename U,
      typename Enable = typename std::enable_if<std::is_scalar<U>::value>::type>
  void M_construct(U* p, U arg) { __builtin_trap() /* STUB: not implemented */; }

  template <
      typename U,
      typename Enable = typename std::enable_if<std::is_scalar<U>::value>::type>
  static void S_construct(U* p, U arg) { __builtin_trap() /* STUB: not implemented */; }

  template <
      typename U,
      typename Enable = typename std::enable_if<std::is_scalar<U>::value>::type>
  static void S_construct_a(Allocator& a, U* p, U arg) { __builtin_trap() /* STUB: not implemented */; }

  // const& optimization
  template <
      typename U,
      typename Enable =
          typename std::enable_if<!std::is_scalar<U>::value>::type>
  void M_construct(U* p, const U& value) { __builtin_trap() /* STUB: not implemented */; }

  template <
      typename U,
      typename Enable =
          typename std::enable_if<!std::is_scalar<U>::value>::type>
  static void S_construct(U* p, const U& value) { __builtin_trap() /* STUB: not implemented */; }

  template <
      typename U,
      typename Enable =
          typename std::enable_if<!std::is_scalar<U>::value>::type>
  static void S_construct_a(Allocator& a, U* p, const U& value) { __builtin_trap() /* STUB: not implemented */; }

  //---------------------------------------------------------------------------
  // destroy

  void M_destroy(T* p) noexcept { __builtin_trap() /* STUB: not implemented */; }

  //===========================================================================
  //---------------------------------------------------------------------------
  // algorithmic helpers
 private:
  //---------------------------------------------------------------------------
  // destroy_range

  // wrappers
  void M_destroy_range_e(T* pos) noexcept { __builtin_trap() /* STUB: not implemented */; }

  // dispatch
  // THIS DISPATCH CODE IS DUPLICATED IN IMPL. SEE IMPL FOR DETAILS.
  void D_destroy_range_a(T* first, T* last) noexcept { __builtin_trap() /* STUB: not implemented */; }

  // allocator
  static void S_destroy_range_a(Allocator& a, T* first, T* last) noexcept { __builtin_trap() /* STUB: not implemented */; }

  // optimized
  static void S_destroy_range(T* first, T* last) noexcept { __builtin_trap() /* STUB: not implemented */; }

  //---------------------------------------------------------------------------
  // uninitialized_fill_n

  // wrappers
  void M_uninitialized_fill_n_e(size_type sz) { __builtin_trap() /* STUB: not implemented */; }

  template <class U = T>
  void M_uninitialized_fill_n_e(
      size_type sz, detail::fbvector_value_param_t<U> value) { __builtin_trap() /* STUB: not implemented */; }

  // dispatch
  void D_uninitialized_fill_n_a(T* dest, size_type sz) { __builtin_trap() /* STUB: not implemented */; }

  template <class U = T>
  void D_uninitialized_fill_n_a(
      T* dest, size_type sz, detail::fbvector_value_param_t<U> value) { __builtin_trap() /* STUB: not implemented */; }

  // allocator
  template <typename... Args>
  static void S_uninitialized_fill_n_a(
      Allocator& a, T* dest, size_type sz, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  // optimized
  static void S_uninitialized_fill_n(T* dest, size_type n) { __builtin_trap() /* STUB: not implemented */; }

  static void S_uninitialized_fill_n(T* dest, size_type n, const T& value) { __builtin_trap() /* STUB: not implemented */; }

  //---------------------------------------------------------------------------
  // uninitialized_copy

  // it is possible to add an optimization for the case where
  // It = move(T*) and IsRelocatable<T> and Is0Initializeable<T>

  // wrappers
  template <typename It>
  void M_uninitialized_copy_e(It first, It last) { __builtin_trap() /* STUB: not implemented */; }

  template <typename It>
  void M_uninitialized_move_e(It first, It last) { __builtin_trap() /* STUB: not implemented */; }

  // dispatch
  template <typename It>
  void D_uninitialized_copy_a(T* dest, It first, It last) { __builtin_trap() /* STUB: not implemented */; }

  template <typename It>
  void D_uninitialized_move_a(T* dest, It first, It last) { __builtin_trap() /* STUB: not implemented */; }

  // allocator
  template <typename It>
  static void S_uninitialized_copy_a(Allocator& a, T* dest, It first, It last) { __builtin_trap() /* STUB: not implemented */; }

  // optimized
  template <typename It>
  static void S_uninitialized_copy(T* dest, It first, It last) { __builtin_trap() /* STUB: not implemented */; }

  static void S_uninitialized_copy_bits(
      T* dest, const T* first, const T* last) { __builtin_trap() /* STUB: not implemented */; }

  static void S_uninitialized_copy_bits(
      T* dest, std::move_iterator<T*> first, std::move_iterator<T*> last) { __builtin_trap() /* STUB: not implemented */; }

  template <typename It>
  static void S_uninitialized_copy_bits(T* dest, It first, It last) { __builtin_trap() /* STUB: not implemented */; }

  //---------------------------------------------------------------------------
  // copy_n

  // This function is "unsafe": it assumes that the iterator can be advanced at
  //  least n times. However, as a private function, that unsafety is managed
  //  wholly by fbvector itself.

  template <typename It>
  static It S_copy_n(T* dest, It first, size_type n) { __builtin_trap() /* STUB: not implemented */; }

  static const T* S_copy_n(T* dest, const T* first, size_type n) { __builtin_trap() /* STUB: not implemented */; }

  static std::move_iterator<T*> S_copy_n(
      T* dest, std::move_iterator<T*> mIt, size_type n) { __builtin_trap() /* STUB: not implemented */; }

  //===========================================================================
  //---------------------------------------------------------------------------
  // relocation helpers
 private:
  // Relocation is divided into three parts:
  //
  //  1: relocate_move
  //     Performs the actual movement of data from point a to point b.
  //
  //  2: relocate_done
  //     Destroys the old data.
  //
  //  3: relocate_undo
  //     Destroys the new data and restores the old data.
  //
  // The three steps are used because there may be an exception after part 1
  //  has completed. If that is the case, then relocate_undo can nullify the
  //  initial move. Otherwise, relocate_done performs the last bit of tidying
  //  up.
  //
  // The relocation trio may use either memcpy, move, or copy. It is decided
  //  by the following case statement:
  //
  //  IsRelocatable && kUsingStdAllocator    -> memcpy
  //  has_nothrow_move && kUsingStdAllocator -> move
  //  cannot copy                            -> move
  //  default                                -> copy
  //
  // If the class is non-copyable then it must be movable. However, if the
  //  move constructor is not noexcept, i.e. an error could be thrown, then
  //  relocate_undo will be unable to restore the old data, for fear of a
  //  second exception being thrown. This is a known and unavoidable
  //  deficiency. In lieu of a strong exception guarantee, relocate_undo does
  //  the next best thing: it provides a weak exception guarantee by
  //  destroying the new data, but leaving the old data in an indeterminate
  //  state. Note that that indeterminate state will be valid, since the
  //  old data has not been destroyed; it has merely been the source of a
  //  move, which is required to leave the source in a valid state.

  // wrappers
  void M_relocate(T* newB) { __builtin_trap() /* STUB: not implemented */; }

  // move
  void relocate_move(T* dest, T* first, T* last) { __builtin_trap() /* STUB: not implemented */; }

  // done
  void relocate_done(T* /*dest*/, T* first, T* last) noexcept { __builtin_trap() /* STUB: not implemented */; }

  // undo
  void relocate_undo(T* dest, T* first, T* last) noexcept { __builtin_trap() /* STUB: not implemented */; }

  //===========================================================================
  //---------------------------------------------------------------------------
  // construct/copy/destroy
 public:
  fbvector() = default;

  explicit fbvector(const Allocator& a) : impl_(a) { __builtin_trap() /* STUB: not implemented */; }

  explicit fbvector(size_type n, const Allocator& a = Allocator())
      : impl_(n, a) { __builtin_trap() /* STUB: not implemented */; }

  template <class U = T>
  fbvector(
      size_type n,
      detail::fbvector_value_param_t<U> value,
      const Allocator& a = Allocator())
      : impl_(n, a) { __builtin_trap() /* STUB: not implemented */; }

  template <
      class It,
      class Category = typename std::iterator_traits<It>::iterator_category>
  fbvector(It first, It last, const Allocator& a = Allocator())
      : fbvector(first, last, a, Category()) { __builtin_trap() /* STUB: not implemented */; }

  fbvector(const fbvector& other)
      : impl_(
            other.size(),
            A::select_on_container_copy_construction(other.impl_)) { __builtin_trap() /* STUB: not implemented */; }

  fbvector(fbvector&& other) noexcept : impl_(std::move(other.impl_)) { __builtin_trap() /* STUB: not implemented */; }

  fbvector(const fbvector& other, const Allocator& a)
      : fbvector(other.begin(), other.end(), a) { __builtin_trap() /* STUB: not implemented */; }

  /* may throw */ fbvector(fbvector&& other, const Allocator& a) : impl_(a) { __builtin_trap() /* STUB: not implemented */; }

  fbvector(std::initializer_list<T> il, const Allocator& a = Allocator())
      : fbvector(il.begin(), il.end(), a) { __builtin_trap() /* STUB: not implemented */; }

  ~fbvector() = default; // the cleanup occurs in impl_

  fbvector& operator=(const fbvector& other) { __builtin_trap() /* STUB: not implemented */; }

  fbvector& operator=(fbvector&& other) { __builtin_trap() /* STUB: not implemented */; }

  fbvector& operator=(std::initializer_list<T> il) { __builtin_trap() /* STUB: not implemented */; }

  template <
      class It,
      class Category = typename std::iterator_traits<It>::iterator_category>
  void assign(It first, It last) { __builtin_trap() /* STUB: not implemented */; }

  template <class U = T>
  void assign(size_type n, detail::fbvector_value_param_t<U> value) { __builtin_trap() /* STUB: not implemented */; }

  void assign(std::initializer_list<T> il) { __builtin_trap() /* STUB: not implemented */; }

  allocator_type get_allocator() const noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  // contract dispatch for iterator types fbvector(It first, It last)
  template <class ForwardIterator>
  fbvector(
      ForwardIterator first,
      ForwardIterator last,
      const Allocator& a,
      std::forward_iterator_tag)
      : impl_(size_type(std::distance(first, last)), a) { __builtin_trap() /* STUB: not implemented */; }

  template <class InputIterator>
  fbvector(
      InputIterator first,
      InputIterator last,
      const Allocator& a,
      std::input_iterator_tag)
      : impl_(a) { __builtin_trap() /* STUB: not implemented */; }

  // contract dispatch for allocator movement in operator=(fbvector&&)
  void moveFrom(fbvector&& other, std::true_type) { __builtin_trap() /* STUB: not implemented */; }
  void moveFrom(fbvector&& other, std::false_type) { __builtin_trap() /* STUB: not implemented */; }

  // contract dispatch for iterator types in assign(It first, It last)
  template <class ForwardIterator>
  void assign(
      ForwardIterator first, ForwardIterator last, std::forward_iterator_tag) { __builtin_trap() /* STUB: not implemented */; }

  template <class InputIterator>
  void assign(
      InputIterator first, InputIterator last, std::input_iterator_tag) { __builtin_trap() /* STUB: not implemented */; }

  // contract dispatch for aliasing under VT optimization
  bool dataIsInternalAndNotVT(const T& t) { __builtin_trap() /* STUB: not implemented */; }
  bool dataIsInternal(const T& t) { __builtin_trap() /* STUB: not implemented */; }

  //===========================================================================
  //---------------------------------------------------------------------------
  // iterators
 public:
  iterator begin() noexcept { __builtin_trap() /* STUB: not implemented */; }
  const_iterator begin() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  iterator end() noexcept { __builtin_trap() /* STUB: not implemented */; }
  const_iterator end() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  reverse_iterator rbegin() noexcept { __builtin_trap() /* STUB: not implemented */; }
  const_reverse_iterator rbegin() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  reverse_iterator rend() noexcept { __builtin_trap() /* STUB: not implemented */; }
  const_reverse_iterator rend() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  const_iterator cbegin() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  const_iterator cend() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  const_reverse_iterator crbegin() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  const_reverse_iterator crend() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  //===========================================================================
  //---------------------------------------------------------------------------
  // capacity
 public:
  size_type size() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  size_type max_size() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  void resize(size_type n) { __builtin_trap() /* STUB: not implemented */; }

  template <class U = T>
  void resize(size_type n, detail::fbvector_value_param_t<U> t) { __builtin_trap() /* STUB: not implemented */; }

  size_type capacity() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool empty() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  void reserve(size_type n) { __builtin_trap() /* STUB: not implemented */; }

  void shrink_to_fit() noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  bool reserve_in_place(size_type n) { __builtin_trap() /* STUB: not implemented */; }

  //===========================================================================
  //---------------------------------------------------------------------------
  // element access
 public:
  reference operator[](size_type n) [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    assert(n < size());
    return impl_.b_[n];
  }
  const_reference operator[](size_type n) const
      [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    assert(n < size());
    return impl_.b_[n];
  }
  const_reference at(size_type n) const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    if (FOLLY_UNLIKELY(n >= size())) {
      throw_exception<std::out_of_range>(
          "fbvector: index is greater than size.");
    }
    return (*this)[n];
  }
  reference at(size_type n) [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    auto const& cThis = *this;
    return const_cast<reference>(cThis.at(n));
  }
  reference front() [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    assert(!empty());
    return *impl_.b_;
  }
  const_reference front() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    assert(!empty());
    return *impl_.b_;
  }
  reference back() [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    assert(!empty());
    return impl_.e_[-1];
  }
  const_reference back() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    assert(!empty());
    return impl_.e_[-1];
  }

  //===========================================================================
  //---------------------------------------------------------------------------
  // data access
 public:
  T* data() noexcept { __builtin_trap() /* STUB: not implemented */; }
  const T* data() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  //===========================================================================
  //---------------------------------------------------------------------------
  // modifiers (common)
 public:
  template <class... Args>
  reference emplace_back(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  void push_back(const T& value) { __builtin_trap() /* STUB: not implemented */; }

  void push_back(T&& value) { __builtin_trap() /* STUB: not implemented */; }

  void pop_back() { __builtin_trap() /* STUB: not implemented */; }

  void swap(fbvector& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  void clear() noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  // std::vector implements a similar function with a different growth
  //  strategy: empty() ? 1 : capacity() * 2.
  //
  // fbvector grows differently on two counts:
  //
  // (1) initial size
  //     Instead of growing to size 1 from empty, fbvector allocates at least
  //     64 bytes. You may still use reserve to reserve a lesser amount of
  //     memory.
  // (2) 1.5x
  //     For medium-sized vectors, the growth strategy is 1.5x. See the docs
  //     for details.
  //     This does not apply to very small or very large fbvectors. This is a
  //     heuristic.
  //     A nice addition to fbvector would be the capability of having a user-
  //     defined growth strategy, probably as part of the allocator.
  //

  size_type computePushBackCapacity() const { __builtin_trap() /* STUB: not implemented */; }

  static bool emplace_back_aux_xallocx(
      size_type& byte_sz,
      size_type current_size,
      size_type push_back_capacity,
      pointer& z,
      pointer b) { __builtin_trap() /* STUB: not implemented */; }

  template <class... Args>
  void emplace_back_aux(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  //===========================================================================
  //---------------------------------------------------------------------------
  // modifiers (erase)
 public:
  iterator erase(const_iterator position) { __builtin_trap() /* STUB: not implemented */; }

  iterator erase(const_iterator first, const_iterator last) { __builtin_trap() /* STUB: not implemented */; }

  //===========================================================================
  //---------------------------------------------------------------------------
  // modifiers (insert)
 private: // we have the private section first because it defines some macros
  bool isValid(const_iterator it) { __builtin_trap() /* STUB: not implemented */; }

  size_type computeInsertCapacity(size_type n) { __builtin_trap() /* STUB: not implemented */; }

  //---------------------------------------------------------------------------
  //
  // make_window takes an fbvector, and creates an uninitialized gap (a
  //  window) at the given position, of the given size. The fbvector must
  //  have enough capacity.
  //
  // Explanation by picture.
  //
  //    123456789______
  //        ^
  //        make_window here of size 3
  //
  //    1234___56789___
  //
  // If something goes wrong and the window must be destroyed, use
  //  undo_window to provide a weak exception guarantee. It destroys
  //  the right ledge.
  //
  //    1234___________
  //
  //---------------------------------------------------------------------------
  //
  // wrap_frame takes an inverse window and relocates an fbvector around it.
  //  The fbvector must have at least as many elements as the left ledge.
  //
  // Explanation by picture.
  //
  //        START
  //    fbvector:             inverse window:
  //    123456789______       _____abcde_______
  //                          [idx][ n ]
  //
  //        RESULT
  //    _______________       12345abcde6789___
  //
  //---------------------------------------------------------------------------
  //
  // insert_use_fresh_memory returns true iff the fbvector should use a fresh
  //  block of memory for the insertion. If the fbvector does not have enough
  //  spare capacity, then it must return true. Otherwise either true or false
  //  may be returned.
  //
  //---------------------------------------------------------------------------
  //
  // These three functions, make_window, wrap_frame, and
  //  insert_use_fresh_memory, can be combined into a uniform interface.
  // Since that interface involves a lot of case-work, it is built into
  //  some macros: FOLLY_FBVECTOR_INSERT_(PRE|START|TRY|END)
  // Macros are used in an attempt to let GCC perform better optimizations,
  //  especially control flow optimization.
  //

  //---------------------------------------------------------------------------
  // window

  void make_window(iterator position, size_type n) { __builtin_trap() /* STUB: not implemented */; }

  void undo_window(iterator position, size_type n) noexcept { __builtin_trap() /* STUB: not implemented */; }

  //---------------------------------------------------------------------------
  // frame

  void wrap_frame(T* ledge, size_type idx, size_type n) { __builtin_trap() /* STUB: not implemented */; }

  //---------------------------------------------------------------------------
  // use fresh?

  bool insert_use_fresh(bool at_end, size_type n) { __builtin_trap() /* STUB: not implemented */; }

  //---------------------------------------------------------------------------
  // interface

  template <
      typename IsInternalFunc,
      typename InsertInternalFunc,
      typename ConstructFunc,
      typename DestroyFunc>
  iterator do_real_insert(
      const_iterator cpos,
      size_type n,
      IsInternalFunc&& isInternalFunc,
      InsertInternalFunc&& insertInternalFunc,
      ConstructFunc&& constructFunc,
      DestroyFunc&& destroyFunc) { __builtin_trap() /* STUB: not implemented */; }

 public:
  template <class... Args>
  iterator emplace(const_iterator cpos, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  iterator insert(const_iterator cpos, const T& value) { __builtin_trap() /* STUB: not implemented */; }

  iterator insert(const_iterator cpos, T&& value) { __builtin_trap() /* STUB: not implemented */; }

  template <class U = T>
  iterator insert(
      const_iterator cpos,
      size_type n,
      detail::fbvector_value_param_t<U> value) { __builtin_trap() /* STUB: not implemented */; }

  template <
      class It,
      class Category = typename std::iterator_traits<It>::iterator_category>
  iterator insert(const_iterator cpos, It first, It last) { __builtin_trap() /* STUB: not implemented */; }

  iterator insert(const_iterator cpos, std::initializer_list<T> il) { __builtin_trap() /* STUB: not implemented */; }

  //---------------------------------------------------------------------------
  // insert dispatch for iterator types
 private:
  template <class FIt>
  iterator insert(
      const_iterator cpos, FIt first, FIt last, std::forward_iterator_tag) { __builtin_trap() /* STUB: not implemented */; }

  template <class IIt>
  iterator insert(
      const_iterator cpos, IIt first, IIt last, std::input_iterator_tag) { __builtin_trap() /* STUB: not implemented */; }

  //===========================================================================
  //---------------------------------------------------------------------------
  // lexicographical functions
 public:
  bool operator==(const fbvector& other) const { __builtin_trap() /* STUB: not implemented */; }

  bool operator!=(const fbvector& other) const { __builtin_trap() /* STUB: not implemented */; }

  bool operator<(const fbvector& other) const { __builtin_trap() /* STUB: not implemented */; }

  bool operator>(const fbvector& other) const { __builtin_trap() /* STUB: not implemented */; }

  bool operator<=(const fbvector& other) const { __builtin_trap() /* STUB: not implemented */; }

  bool operator>=(const fbvector& other) const { __builtin_trap() /* STUB: not implemented */; }

  //===========================================================================
  //---------------------------------------------------------------------------
  // friends
 private:
  template <class _T, class _A>
  friend _T* relinquish(fbvector<_T, _A>&);

  template <class _T, class _A>
  friend void attach(fbvector<_T, _A>&, _T* data, size_t sz, size_t cap);

}; // class fbvector

//=============================================================================
//-----------------------------------------------------------------------------
// specialized functions

template <class T, class A>
void swap(fbvector<T, A>& lhs, fbvector<T, A>& rhs) noexcept { __builtin_trap() /* STUB: not implemented */; }

//=============================================================================
//-----------------------------------------------------------------------------
// other

namespace detail {

// Format support.
template <class T, class A>
struct IndexableTraits<fbvector<T, A>>
    : public IndexableTraitsSeq<fbvector<T, A>> {};

} // namespace detail

template <class T, class A>
void compactResize(fbvector<T, A>* v, size_t sz) { __builtin_trap() /* STUB: not implemented */; }

// DANGER
//
// relinquish and attach are not a members function specifically so that it is
//  awkward to call them. It is very easy to shoot yourself in the foot with
//  these functions.
//
// If you call relinquish, then it is your responsibility to free the data
//  and the storage, both of which may have been generated in a non-standard
//  way through the fbvector's allocator.
//
// If you call attach, it is your responsibility to ensure that the fbvector
//  is fresh (size and capacity both zero), and that the supplied data is
//  capable of being manipulated by the allocator.
// It is acceptable to supply a stack pointer IF:
//  (1) The vector's data does not outlive the stack pointer. This includes
//      extension of the data's life through a move operation.
//  (2) The pointer has enough capacity that the vector will never be
//      relocated.
//  (3) Insert is not called on the vector; these functions have leeway to
//      relocate the vector even if there is enough capacity.
//  (4) A stack pointer is compatible with the fbvector's allocator.
//

template <class T, class A>
T* relinquish(fbvector<T, A>& v) { __builtin_trap() /* STUB: not implemented */; }

template <class T, class A>
void attach(fbvector<T, A>& v, T* data, size_t sz, size_t cap) { __builtin_trap() /* STUB: not implemented */; }

template <
    class InputIt,
    class Allocator =
        std::allocator<typename std::iterator_traits<InputIt>::value_type>>
fbvector(InputIt, InputIt, Allocator = Allocator())
    -> fbvector<typename std::iterator_traits<InputIt>::value_type, Allocator>;

template <class T, class A, class U>
void erase(fbvector<T, A>& v, U value) { __builtin_trap() /* STUB: not implemented */; }

template <class T, class A, class Predicate>
void erase_if(fbvector<T, A>& v, Predicate predicate) { __builtin_trap() /* STUB: not implemented */; }
} // namespace folly
