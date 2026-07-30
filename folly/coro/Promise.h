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

#include <utility>

#include <folly/CancellationToken.h>
#include <folly/Try.h>
#include <folly/coro/Baton.h>
#include <folly/coro/Coroutine.h>
#include <folly/futures/Promise.h>
#include <folly/lang/SafeAlias-fwd.h>
#include <folly/synchronization/RelaxedAtomic.h>

#if FOLLY_HAS_COROUTINES

namespace folly::coro {
template <typename T>
class Promise;
template <typename T>
class Future;

// Creates promise and associated unfulfilled future
template <typename T>
std::pair<Promise<T>, Future<T>> makePromiseContract();

// Creates fulfilled future
template <typename T>
Future<remove_cvref_t<T>> makeFuture(T&&);
template <typename T>
Future<T> makeFuture(exception_wrapper&&);
Future<void> makeFuture();

namespace detail {
template <typename T>
struct PromiseState {
  PromiseState() = default;

  Try<T> result;
  // Must be exchanged to true before setting result
  folly::relaxed_atomic<bool> fulfilled{false};
  // Must be posted after setting result
  coro::Baton ready;
};
} // namespace detail

template <typename T>
class Promise {
 public:
  /**
   * Construct an empty Promise.
   *
   * This object is not valid use until you initialize it with move assignment.
   */
  Promise() = default;

  Promise(Promise&& other) noexcept
      : ct_(std::move(other.ct_)),
        state_(std::exchange(other.state_, nullptr)) { __builtin_trap() /* STUB: not implemented */; }
  Promise& operator=(Promise&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }
  Promise(const Promise&) = delete;
  Promise& operator=(const Promise&) = delete;

  ~Promise() { __builtin_trap() /* STUB: not implemented */; }

  bool valid() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool isFulfilled() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Args>
  void setValue(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Args>
  void setException(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  void setResult(Try<T>&& result) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Fulfills the promise with a value if not already fulfilled.
   * @returns Whether the fulfillment took place.
   */
  template <typename... Args>
  bool trySetValue(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Fulfills the promise with an exception if not already fulfilled.
   * @returns Whether the fulfillment took place.
   */
  template <typename... Args>
  bool trySetException(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Fulfills the promise with a Try if not already fulfilled.
   * @returns Whether the fulfillment took place.
   */
  bool trySetResult(Try<T>&& result) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Fulfills the promise with a value/Try returned from calling func if not
   * already fulfilled.
   *
   * If either the call to func or the result's constructor completes with an
   * exception then the exception is caught and stored as the result.
   *
   * @returns Whether the fulfillment took place.
   */
  template <typename Func>
  bool trySetWith(Func&& func) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Fulfills the promise with an exception returned from calling func if not
   * already fulfilled.
   *
   * If either the call to func or the result's constructor completes with an
   * exception then the exception is caught and stored as the result.
   *
   * @returns Whether the fulfillment took place.
   */
  template <typename Func>
  bool trySetExceptionWith(Func&& func) { __builtin_trap() /* STUB: not implemented */; }

  const CancellationToken& getCancellationToken() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  Promise(CancellationToken ct, detail::PromiseState<T>& state)
      : ct_(std::move(ct)), state_(&state) { __builtin_trap() /* STUB: not implemented */; }

  CancellationToken ct_;
  detail::PromiseState<T>* state_{nullptr};

  friend std::pair<Promise<T>, Future<T>> makePromiseContract<T>();
};

template <typename T>
class Future {
 public:
  /**
   * Construct an empty Future.
   *
   * This object is not valid use until you initialize it with move assignment.
   */
  Future() = default;

  Future(Future&& other) noexcept
      : cs_(std::move(other.cs_)),
        state_(std::exchange(other.state_, nullptr)),
        ct_(std::move(other.ct_)),
        hasCancelTokenOverride_(
            std::exchange(other.hasCancelTokenOverride_, false)) { __builtin_trap() /* STUB: not implemented */; }

  Future& operator=(Future&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  Future(const Future&) = delete;
  Future& operator=(const Future&) = delete;

  class WaitOperation : private Baton::WaitOperation {
   public:
    explicit WaitOperation(Future& future) noexcept
        : Baton::WaitOperation(future.state_->ready),
          future_(future),
          cb_(std::move(future.ct_), [&] { future_.cancel(); }) { __builtin_trap() /* STUB: not implemented */; }

    using Baton::WaitOperation::await_ready;
    using Baton::WaitOperation::await_suspend;

    T await_resume() { __builtin_trap() /* STUB: not implemented */; }

    folly::Try<T> await_resume_try() { __builtin_trap() /* STUB: not implemented */; }

   private:
    Future& future_;
    CancellationCallback cb_;
  };

  [[nodiscard]] WaitOperation operator co_await() && noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool valid() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  explicit operator bool() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool isReady() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  friend Future co_withCancellation(
      folly::CancellationToken ct, Future&& future) noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <safe_alias Default>
  using folly_private_safe_alias_t = safe_alias_of<T, Default>;

 private:
  Future(CancellationSource cs, detail::PromiseState<T>& state)
      : cs_(std::move(cs)), state_(&state) { __builtin_trap() /* STUB: not implemented */; }

  void cancel() { __builtin_trap() /* STUB: not implemented */; }

  CancellationSource cs_;
  detail::PromiseState<T>* state_{nullptr};
  // The token inherited when the future is awaited
  CancellationToken ct_;
  bool hasCancelTokenOverride_{false};

  friend std::pair<Promise<T>, Future<T>> makePromiseContract<T>();
};

/**
 * makePromiseContract can help you migrating your non-coroutine code base to
 * coroutine. If your code already uses Future/SemiFuture, you don't need this
 * tool. A common use case is with async callback functions. In the example, we
 * can pass a callback function into the legacy code sleepAndNotify and
 * sleepAndNotify sets the promise on completion. Consider to use detachOnCancel
 * with this makePromiseContract to handle long running (longer than your
 * timeout) tasks that don't handle cancellation properly.
 *
 * \refcode folly/docs/examples/folly/coro/Promise.cpp
 */
template <typename T>
std::pair<Promise<T>, Future<T>> makePromiseContract() { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
Future<remove_cvref_t<T>> makeFuture(T&& t) { __builtin_trap() /* STUB: not implemented */; }
template <typename T>
Future<T> makeFuture(exception_wrapper&& ex) { __builtin_trap() /* STUB: not implemented */; }
inline Future<void> makeFuture() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly::coro

#endif
