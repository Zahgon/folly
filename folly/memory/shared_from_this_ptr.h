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

#include <cstring>
#include <memory>
#include <new>
#include <utility>

#include <folly/Traits.h>

namespace folly {

/// shared_from_this_ptr
///
/// Like std::shared_ptr, but one pointer wide rather than two pointers wide.
/// Suitable for types publicly inheritng std::enable_shared_from_this. However,
/// only requires the type publicly to expose member shared_from_this.
///
/// Useful for cases which may hold large numbers of shared-ptr copies to the
/// same managed object, which implements shared-from-this.
///
/// Necessary as v.s. boost::intrusive_ptr for cases which use weak-ptr to the
/// managed objects as well as shared-ptr, and for cases which already use
/// shared-ptr in the interface in a way which is difficult to change.
///
/// TODO: Optimize refcount ops. Likely requires manipulating std::shared_ptr
/// internals in non-portable, library-specific ways.
template <typename T>
class shared_from_this_ptr {
 private:
  using holder = shared_from_this_ptr;
  using shared = std::shared_ptr<T>;

  T* ptr_{};

  static void incr(T& ref) noexcept { __builtin_trap() /* STUB: not implemented */; }
  static void decr(T& ref) noexcept { __builtin_trap() /* STUB: not implemented */; }
  static void incr(T* ptr) noexcept { __builtin_trap() /* STUB: not implemented */; }
  static void decr(T* ptr) noexcept { __builtin_trap() /* STUB: not implemented */; }

  void assign(T* ptr) noexcept { __builtin_trap() /* STUB: not implemented */; }

 public:
  using element_type = typename shared::element_type;

  shared_from_this_ptr() = default;
  explicit shared_from_this_ptr(shared&& ptr) noexcept
      : ptr_{std::exchange(ptr, {}).get()} { __builtin_trap() /* STUB: not implemented */; }
  explicit shared_from_this_ptr(shared const& ptr) noexcept : ptr_{ptr.get()} { __builtin_trap() /* STUB: not implemented */; }
  shared_from_this_ptr(holder&& that) noexcept
      : ptr_{std::exchange(that.ptr_, {})} { __builtin_trap() /* STUB: not implemented */; }
  shared_from_this_ptr(holder const& that) noexcept : ptr_{that.ptr_} { __builtin_trap() /* STUB: not implemented */; }
  ~shared_from_this_ptr() { __builtin_trap() /* STUB: not implemented */; }

  holder& operator=(holder&& that) noexcept { __builtin_trap() /* STUB: not implemented */; }
  holder& operator=(holder const& that) noexcept { __builtin_trap() /* STUB: not implemented */; }
  holder& operator=(shared&& ptr) noexcept { __builtin_trap() /* STUB: not implemented */; }
  holder& operator=(shared const& ptr) noexcept { __builtin_trap() /* STUB: not implemented */; }

  explicit operator bool() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  T* get() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  T* operator->() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  T& operator*() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  explicit operator shared() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  void reset() noexcept { __builtin_trap() /* STUB: not implemented */; }
  void reset(shared const& ptr) noexcept { __builtin_trap() /* STUB: not implemented */; }
  void swap(holder& that) noexcept { __builtin_trap() /* STUB: not implemented */; }

  friend bool operator==(holder const& holder, std::nullptr_t) noexcept { __builtin_trap() /* STUB: not implemented */; }
  friend bool operator!=(holder const& holder, std::nullptr_t) noexcept { __builtin_trap() /* STUB: not implemented */; }
  friend bool operator==(std::nullptr_t, holder const& holder) noexcept { __builtin_trap() /* STUB: not implemented */; }
  friend bool operator!=(std::nullptr_t, holder const& holder) noexcept { __builtin_trap() /* STUB: not implemented */; }

  friend void swap(holder& a, holder& b) noexcept { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace folly
