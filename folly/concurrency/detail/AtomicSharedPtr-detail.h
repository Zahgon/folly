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

#include <limits.h>
#include <atomic>
#include <memory>

#include <folly/lang/SafeAssert.h>

#if defined(__GLIBCXX__)

namespace folly {
namespace detail {

// This implementation is specific to libstdc++, now accepting
// diffs for other libraries.

// Specifically, this adds support for two things:
// 1) incrementing/decrementing the shared count by more than 1 at a time
// 2) Getting the thing the shared_ptr points to, which may be different from
//    the aliased pointer.

class shared_ptr_internals {
 public:
  template <typename T, typename... Args>
  static std::shared_ptr<T> make_ptr(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }
  using shared_count = std::__shared_count<std::_S_atomic>;
  using counted_base = std::_Sp_counted_base<std::_S_atomic>;
  template <typename T>
  using CountedPtr = std::shared_ptr<T>;

  template <typename T>
  static counted_base* get_counted_base(const std::shared_ptr<T>& bar);

  static void inc_shared_count(counted_base* base, long count);

  template <typename T>
  static void release_shared(counted_base* base, long count);

  template <typename T>
  static T* get_shared_ptr(counted_base* base);

  template <typename T>
  static T* release_ptr(std::shared_ptr<T>& p);

  template <typename T>
  static std::shared_ptr<T> get_shared_ptr_from_counted_base(
      counted_base* base, bool inc = true);

 private:
  /* Accessors for private members using explicit template instantiation */
  struct access_shared_ptr {
    using type = shared_count std::__shared_ptr<const void, std::_S_atomic>::*;
    friend type fieldPtr(access_shared_ptr);
  };

  struct access_base {
    using type = counted_base* shared_count::*;
    friend type fieldPtr(access_base);
  };

  struct access_use_count {
    using type = _Atomic_word counted_base::*;
    friend type fieldPtr(access_use_count);
  };

  struct access_weak_count {
    using type = _Atomic_word counted_base::*;
    friend type fieldPtr(access_weak_count);
  };

  struct access_counted_ptr_ptr {
    using type =
        const void* std::_Sp_counted_ptr<const void*, std::_S_atomic>::*;
    friend type fieldPtr(access_counted_ptr_ptr);
  };

  struct access_shared_ptr_ptr {
    using type = const void* std::__shared_ptr<const void, std::_S_atomic>::*;
    friend type fieldPtr(access_shared_ptr_ptr);
  };

  struct access_refcount {
    using type = shared_count std::__shared_ptr<const void, std::_S_atomic>::*;
    friend type fieldPtr(access_refcount);
  };

  template <typename Tag, typename Tag::type M>
  struct Rob {
    friend typename Tag::type fieldPtr(Tag) { __builtin_trap() /* STUB: not implemented */; }
  };
};

template struct shared_ptr_internals::Rob<
    shared_ptr_internals::access_shared_ptr,
    &std::__shared_ptr<const void, std::_S_atomic>::_M_refcount>;
template struct shared_ptr_internals::Rob<
    shared_ptr_internals::access_base,
    &shared_ptr_internals::shared_count::_M_pi>;
template struct shared_ptr_internals::Rob<
    shared_ptr_internals::access_use_count,
    &shared_ptr_internals::counted_base::_M_use_count>;
template struct shared_ptr_internals::Rob<
    shared_ptr_internals::access_weak_count,
    &shared_ptr_internals::counted_base::_M_weak_count>;
template struct shared_ptr_internals::Rob<
    shared_ptr_internals::access_counted_ptr_ptr,
    &std::_Sp_counted_ptr<const void*, std::_S_atomic>::_M_ptr>;
template struct shared_ptr_internals::Rob<
    shared_ptr_internals::access_shared_ptr_ptr,
    &std::__shared_ptr<const void, std::_S_atomic>::_M_ptr>;
template struct shared_ptr_internals::Rob<
    shared_ptr_internals::access_refcount,
    &std::__shared_ptr<const void, std::_S_atomic>::_M_refcount>;

template <typename T>
inline shared_ptr_internals::counted_base*
shared_ptr_internals::get_counted_base(const std::shared_ptr<T>& bar) { __builtin_trap() /* STUB: not implemented */; }

inline void shared_ptr_internals::inc_shared_count(
    counted_base* base, long count) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline void shared_ptr_internals::release_shared(
    counted_base* base, long count) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline T* shared_ptr_internals::get_shared_ptr(counted_base* base) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline T* shared_ptr_internals::release_ptr(std::shared_ptr<T>& p) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline std::shared_ptr<T>
shared_ptr_internals::get_shared_ptr_from_counted_base(
    counted_base* base, bool inc) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail
} // namespace folly

#endif // defined(__GLIBCXX__)
