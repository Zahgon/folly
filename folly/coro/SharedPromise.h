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

#include <cstddef>
#include <type_traits>
#include <utility>

#include <folly/Likely.h>
#include <folly/Synchronized.h>
#include <folly/Utility.h>
#include <folly/coro/Promise.h>
#include <folly/futures/Promise.h>
#include <folly/small_vector.h>

#if FOLLY_HAS_COROUTINES

namespace folly::coro {

/**
 * SharedPromise is a simple wrapper around folly::coro::Promise and
 * folly::coro::Future that allows for fetching cancellable and awaitable
 * futures from a single promise.
 *
 * It has the same behavior as folly::SharedPromise<>.  This includes the
 * difference in behavior of folly::SharedPromise and folly::Promise with
 * regards to invalid promise exceptions -- when SharedPromise<> is
 * moved from, calling setValue(), setTry(), or setException() don't result in
 * a PromiseInvalid exception.
 */
template <typename T>
class SharedPromise {
  using TryType = Try<lift_unit_t<T>>;

 public:
  /**
   * Constructors have behavior identical to folly::SharedPromise.
   */
  SharedPromise() = default;
  SharedPromise(SharedPromise&&) noexcept;
  SharedPromise& operator=(SharedPromise&&) noexcept;
  SharedPromise(const SharedPromise&) = delete;
  SharedPromise& operator=(const SharedPromise&) = delete;

  /**
   * Returns a future that is fulfilled when the user sets a value on the
   * promise.  Because this is a coro::Future, it supports cancellation.
   */
  folly::coro::Future<T> getFuture() const;

  /**
   * Returns the number of futures associated with the SharedPromise.
   */
  std::size_t size() const;

  /**
   * Returns true if the promise has either a value or an exception set.
   */
  bool isFulfilled() const;

  /*
   * Returns either an optional holding the result or an empty optional
   * depending on whether or not (respectively) the promise has been
   * fulfilled (i.e., `isFulfilled() == true`).
   */
  std::optional<TryType> poll() const;

  /**
   * Sets an exception in the promise.
   */
  void setException(folly::exception_wrapper&&);

  /**
   * Sets a value in the promise.
   */
  template <typename U = T>
  void setValue(U&&);
  template <typename U = T>
    requires std::is_void_v<U>
  void setValue();

  /**
   * Sets a folly::Try object in the promise.
   */
  void setTry(TryType&&);

 private:
  struct State {
    TryType result;
    folly::small_vector<folly::coro::Promise<T>> promises;
  };

  static bool isFulfilled(const State&);
  static void setTry(State&, TryType&&);

  mutable folly::Synchronized<State> state_;
};

template <typename T>
SharedPromise<T>::SharedPromise(SharedPromise&& other) noexcept
    : state_{std::exchange(*other.state_.wlock(), {})} { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
SharedPromise<T>& SharedPromise<T>::operator=(SharedPromise&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
folly::coro::Future<T> SharedPromise<T>::getFuture() const { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
std::size_t SharedPromise<T>::size() const { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
bool SharedPromise<T>::isFulfilled() const { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
auto SharedPromise<T>::poll() const -> std::optional<TryType> { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
void SharedPromise<T>::setException(folly::exception_wrapper&& exception) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
template <typename U>
void SharedPromise<T>::setValue(U&& input) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
template <typename U>
  requires std::is_void_v<U>
void SharedPromise<T>::setValue() { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
void SharedPromise<T>::setTry(TryType&& result) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
bool SharedPromise<T>::isFulfilled(const SharedPromise<T>::State& state) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
void SharedPromise<T>::setTry(
    SharedPromise<T>::State& state, TryType&& result) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly::coro

#endif
