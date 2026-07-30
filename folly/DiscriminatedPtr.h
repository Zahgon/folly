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

/**
 * Discriminated pointer: Type-safe pointer to one of several types.
 *
 * Similar to std::variant, but has no space overhead over a raw pointer, as
 * it relies on the fact that (on x86_64) there are 16 unused bits in a
 * pointer.
 */

#pragma once

#include <limits>
#include <stdexcept>

#include <glog/logging.h>

#include <folly/Likely.h>
#include <folly/Portability.h>
#include <folly/detail/DiscriminatedPtrDetail.h>

#if !FOLLY_X64 && !FOLLY_AARCH64 && !FOLLY_PPC64 && !FOLLY_RISCV64
#error "DiscriminatedPtr is x64, arm64, ppc64 and riscv64 specific code."
#endif

namespace folly {

/**
 * Discriminated pointer.
 *
 * Given a list of types, a DiscriminatedPtr<Types...> may point to an object
 * of one of the given types, or may be empty.  DiscriminatedPtr is type-safe:
 * you may only get a pointer to the type that you put in, otherwise get
 * throws an exception (and get_nothrow returns nullptr)
 *
 * This pointer does not do any kind of lifetime management -- it's not a
 * "smart" pointer.  You are responsible for deallocating any memory used
 * to hold pointees, if necessary.
 */
template <typename... Types>
class DiscriminatedPtr {
  // <, not <=, as our indexes are 1-based (0 means "empty")
  static_assert(
      sizeof...(Types) < std::numeric_limits<uint16_t>::max(),
      "too many types");

 public:
  /**
   * Create an empty DiscriminatedPtr.
   */
  DiscriminatedPtr() : data_(0) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Create a DiscriminatedPtr that points to an object of type T.
   * Fails at compile time if T is not a valid type (listed in Types)
   */
  template <typename T>
  explicit DiscriminatedPtr(T* ptr) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Set this DiscriminatedPtr to point to an object of type T.
   * Fails at compile time if T is not a valid type (listed in Types)
   */
  template <typename T>
  void set(T* ptr) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get a pointer to the object that this DiscriminatedPtr points to, if it is
   * of type T.  Fails at compile time if T is not a valid type (listed in
   * Types), and returns nullptr if this DiscriminatedPtr is empty or points to
   * an object of a different type.
   */
  template <typename T>
  T* get_nothrow() noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename T>
  const T* get_nothrow() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get a pointer to the object that this DiscriminatedPtr points to, if it is
   * of type T.  Fails at compile time if T is not a valid type (listed in
   * Types), and throws std::invalid_argument if this DiscriminatedPtr is empty
   * or points to an object of a different type.
   */
  template <typename T>
  T* get() { __builtin_trap() /* STUB: not implemented */; }

  template <typename T>
  const T* get() const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Return true iff this DiscriminatedPtr is empty.
   */
  bool empty() const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Return true iff the object pointed by this DiscriminatedPtr has type T,
   * false otherwise.  Fails at compile time if T is not a valid type (listed
   * in Types...)
   */
  template <typename T>
  bool hasType() const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Clear this DiscriminatedPtr, making it empty.
   */
  void clear() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Assignment operator from a pointer of type T.
   */
  template <typename T>
  DiscriminatedPtr& operator=(T* ptr) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Apply a visitor to this object, calling the appropriate overload for
   * the type currently stored in DiscriminatedPtr.  Throws invalid_argument
   * if the DiscriminatedPtr is empty.
   *
   * The visitor must meet the following requirements:
   *
   * - The visitor must allow invocation as a function by overloading
   *   operator(), unambiguously accepting all values of type T* (or const T*)
   *   for all T in Types...
   * - All operations of the function object on T* (or const T*) must
   *   return the same type (or a static_assert will fire).
   */
  template <typename V>
  _t<dptr_detail::VisitorResult<V, Types...>> apply(V&& visitor) { __builtin_trap() /* STUB: not implemented */; }

  template <typename V>
  _t<dptr_detail::ConstVisitorResult<V, Types...>> apply(V&& visitor) const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get the 1-based type index of the type currently stored in this pointer.
   * Returns 0 if the pointer is empty.
   */
  size_t index() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  /**
   * Get the 1-based type index of T in Types.
   */
  template <typename T>
  uint16_t typeIndex() const { __builtin_trap() /* STUB: not implemented */; }
  void* ptr() const { __builtin_trap() /* STUB: not implemented */; }

  void set(void* p, uint16_t v) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * We store a pointer in the least significant 48 bits of data_, and a type
   * index (0 = empty, or 1-based index in Types) in the most significant 16
   * bits.  We rely on the fact that pointers have their most significant 16
   * bits clear on x86_64.
   */
  uintptr_t data_;
};

template <typename Visitor, typename... Args>
decltype(auto) apply_visitor(
    Visitor&& visitor, const DiscriminatedPtr<Args...>& variant) { __builtin_trap() /* STUB: not implemented */; }

template <typename Visitor, typename... Args>
decltype(auto) apply_visitor(
    Visitor&& visitor, DiscriminatedPtr<Args...>& variant) { __builtin_trap() /* STUB: not implemented */; }

template <typename Visitor, typename... Args>
decltype(auto) apply_visitor(
    Visitor&& visitor, DiscriminatedPtr<Args...>&& variant) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
