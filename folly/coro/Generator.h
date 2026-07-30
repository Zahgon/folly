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
#include <exception>
#include <functional>
#include <type_traits>
#include <utility>

#include <folly/coro/Coroutine.h>
#include <folly/coro/Invoke.h>
#include <folly/lang/Exception.h>

#if FOLLY_HAS_COROUTINES

namespace folly {
namespace coro {

template <typename T>
class Generator {
 public:
  class promise_type final {
   public:
    promise_type() noexcept
        : m_value(nullptr),
          m_exception(nullptr),
          m_root(this),
          m_parentOrLeaf(this) { __builtin_trap() /* STUB: not implemented */; }

    promise_type(const promise_type&) = delete;
    promise_type(promise_type&&) = delete;

    auto get_return_object() noexcept { __builtin_trap() /* STUB: not implemented */; }

    suspend_always initial_suspend() noexcept { __builtin_trap() /* STUB: not implemented */; }

    suspend_always final_suspend() noexcept { __builtin_trap() /* STUB: not implemented */; }

    void unhandled_exception() noexcept { __builtin_trap() /* STUB: not implemented */; }

    void return_void() noexcept { __builtin_trap() /* STUB: not implemented */; }

    suspend_always yield_value(T& value) noexcept { __builtin_trap() /* STUB: not implemented */; }

    suspend_always yield_value(T&& value) noexcept { __builtin_trap() /* STUB: not implemented */; }

    auto yield_value(Generator&& generator) noexcept { __builtin_trap() /* STUB: not implemented */; }

    auto yield_value(Generator& generator) noexcept { __builtin_trap() /* STUB: not implemented */; }

    // Don't allow any use of 'co_await' inside the Generator
    // coroutine.
    template <typename U>
    void await_transform(U&& value) = delete;

    void destroy() noexcept { __builtin_trap() /* STUB: not implemented */; }

    void throw_if_exception() { __builtin_trap() /* STUB: not implemented */; }

    bool is_complete() noexcept { __builtin_trap() /* STUB: not implemented */; }

    T& value() noexcept { __builtin_trap() /* STUB: not implemented */; }

    void pull() noexcept { __builtin_trap() /* STUB: not implemented */; }

   private:
    void resume() noexcept { __builtin_trap() /* STUB: not implemented */; }

    std::add_pointer_t<T> m_value;
    std::exception_ptr m_exception;

    promise_type* m_root;

    // If this is the promise of the root generator then this field
    // is a pointer to the leaf promise.
    // For non-root generators this is a pointer to the parent promise.
    promise_type* m_parentOrLeaf;
  };

  Generator() noexcept : m_promise(nullptr) { __builtin_trap() /* STUB: not implemented */; }

  Generator(promise_type& promise) noexcept : m_promise(&promise) { __builtin_trap() /* STUB: not implemented */; }

  Generator(Generator&& other) noexcept : m_promise(other.m_promise) { __builtin_trap() /* STUB: not implemented */; }

  Generator(const Generator& other) = delete;
  Generator& operator=(const Generator& other) = delete;

  ~Generator() { __builtin_trap() /* STUB: not implemented */; }

  Generator& operator=(Generator&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  class iterator {
   public:
    using iterator_category = std::input_iterator_tag;
    // What type should we use for counting elements of a potentially infinite
    // sequence?
    using difference_type = std::ptrdiff_t;
    using value_type = std::remove_reference_t<T>;
    using reference = std::conditional_t<std::is_reference_v<T>, T, T&>;
    using pointer = std::add_pointer_t<T>;

    iterator() noexcept : m_promise(nullptr) { __builtin_trap() /* STUB: not implemented */; }

    explicit iterator(promise_type* promise) noexcept : m_promise(promise) { __builtin_trap() /* STUB: not implemented */; }

    bool operator==(const iterator& other) const noexcept { __builtin_trap() /* STUB: not implemented */; }

    bool operator!=(const iterator& other) const noexcept { __builtin_trap() /* STUB: not implemented */; }

    iterator& operator++() { __builtin_trap() /* STUB: not implemented */; }

    void operator++(int) { __builtin_trap() /* STUB: not implemented */; }

    reference operator*() const noexcept { __builtin_trap() /* STUB: not implemented */; }

    pointer operator->() const noexcept { __builtin_trap() /* STUB: not implemented */; }

   private:
    promise_type* m_promise;
  };

  iterator begin() { __builtin_trap() /* STUB: not implemented */; }

  iterator end() noexcept { __builtin_trap() /* STUB: not implemented */; }

  void swap(Generator& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename F, typename... A, typename F_, typename... A_>
  friend Generator tag_invoke(
      tag_t<co_invoke_fn>, tag_t<Generator, F, A...>, F_ f, A_... a) { __builtin_trap() /* STUB: not implemented */; }

 private:
  friend class promise_type;

  promise_type* m_promise;
};

template <typename T>
void swap(Generator<T>& a, Generator<T>& b) noexcept { __builtin_trap() /* STUB: not implemented */; }
} // namespace coro
} // namespace folly

#endif // FOLLY_HAS_COROUTINES
