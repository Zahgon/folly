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
#include <iterator>
#include <type_traits>

#include <folly/io/IOBuf.h>
#include <folly/memory/Malloc.h>

namespace folly {

/**
 * Wrapper class to handle a IOBuf as a typed buffer (to a standard layout
 * class).
 *
 * This class punts on alignment, and assumes that you know what you're doing.
 *
 * All methods are wrappers around the corresponding IOBuf methods.  The
 * TypedIOBuf object is stateless, so it's perfectly okay to access the
 * underlying IOBuf in between TypedIOBuf method calls.
 */
template <class T>
class TypedIOBuf {
  static_assert(std::is_standard_layout<T>::value, "must be standard layout");

 public:
  using value_type = T;
  using reference = value_type&;
  using const_reference = const value_type&;
  using size_type = uint32_t;
  using iterator = value_type*;
  using const_iterator = const value_type*;

  explicit TypedIOBuf(IOBuf* buf) : buf_(buf) { __builtin_trap() /* STUB: not implemented */; }

  IOBuf* ioBuf() { __builtin_trap() /* STUB: not implemented */; }
  const IOBuf* ioBuf() const { __builtin_trap() /* STUB: not implemented */; }

  bool empty() const { __builtin_trap() /* STUB: not implemented */; }
  const T* data() const { __builtin_trap() /* STUB: not implemented */; }
  T* writableData() { __builtin_trap() /* STUB: not implemented */; }
  const T* tail() const { __builtin_trap() /* STUB: not implemented */; }
  T* writableTail() { __builtin_trap() /* STUB: not implemented */; }
  uint32_t length() const { __builtin_trap() /* STUB: not implemented */; }
  uint32_t size() const { __builtin_trap() /* STUB: not implemented */; }

  uint32_t headroom() const { __builtin_trap() /* STUB: not implemented */; }
  uint32_t tailroom() const { __builtin_trap() /* STUB: not implemented */; }
  const T* buffer() const { __builtin_trap() /* STUB: not implemented */; }
  T* writableBuffer() { __builtin_trap() /* STUB: not implemented */; }
  const T* bufferEnd() const { __builtin_trap() /* STUB: not implemented */; }
  uint32_t capacity() const { __builtin_trap() /* STUB: not implemented */; }
  void advance(uint32_t n) { __builtin_trap() /* STUB: not implemented */; }
  void retreat(uint32_t n) { __builtin_trap() /* STUB: not implemented */; }
  void prepend(uint32_t n) { __builtin_trap() /* STUB: not implemented */; }
  void append(uint32_t n) { __builtin_trap() /* STUB: not implemented */; }
  void trimStart(uint32_t n) { __builtin_trap() /* STUB: not implemented */; }
  void trimEnd(uint32_t n) { __builtin_trap() /* STUB: not implemented */; }
  void clear() { __builtin_trap() /* STUB: not implemented */; }
  void reserve(uint32_t minHeadroom, uint32_t minTailroom) { __builtin_trap() /* STUB: not implemented */; }
  void reserve(uint32_t minTailroom) { __builtin_trap() /* STUB: not implemented */; }

  const T* cbegin() const { __builtin_trap() /* STUB: not implemented */; }
  const T* cend() const { __builtin_trap() /* STUB: not implemented */; }
  const T* begin() const { __builtin_trap() /* STUB: not implemented */; }
  const T* end() const { __builtin_trap() /* STUB: not implemented */; }
  T* begin() { __builtin_trap() /* STUB: not implemented */; }
  T* end() { __builtin_trap() /* STUB: not implemented */; }

  const T& front() const { __builtin_trap() /* STUB: not implemented */; }
  T& front() { __builtin_trap() /* STUB: not implemented */; }
  const T& back() const { __builtin_trap() /* STUB: not implemented */; }
  T& back() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Simple wrapper to make it easier to treat this TypedIOBuf as an array of
   * T.
   */
  const T& operator[](ssize_t idx) const { __builtin_trap() /* STUB: not implemented */; }

  T& operator[](ssize_t idx) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Append one element.
   */
  void push(const T& data) { __builtin_trap() /* STUB: not implemented */; }
  void push_back(const T& data) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Append multiple elements in a sequence; will call distance().
   */
  template <class IT>
  void push(IT begin, IT end) { __builtin_trap() /* STUB: not implemented */; }

  // Movable
  TypedIOBuf(TypedIOBuf&&) = default;
  TypedIOBuf& operator=(TypedIOBuf&&) = default;

 private:
  // Non-copyable
  TypedIOBuf(const TypedIOBuf&) = delete;
  TypedIOBuf& operator=(const TypedIOBuf&) = delete;

  // cast to T*
  static T* cast(uint8_t* p) { __builtin_trap() /* STUB: not implemented */; }
  static const T* cast(const uint8_t* p) { __builtin_trap() /* STUB: not implemented */; }
  // divide by size
  static uint32_t sdiv(uint32_t n) { __builtin_trap() /* STUB: not implemented */; }
  // multiply by size
  static uint32_t smul(uint32_t n) { __builtin_trap() /* STUB: not implemented */; }

  IOBuf* buf_;
};

} // namespace folly
