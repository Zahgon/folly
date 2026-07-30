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

#include <folly/CancellationToken.h>
#include <folly/Synchronized.h>
#include <folly/channels/detail/ChannelBridge.h>
#include <folly/coro/Coroutine.h>

namespace folly {
namespace channels {

namespace detail {
template <typename TValue>
ChannelBridgePtr<TValue>& senderGetBridge(Sender<TValue>& sender) { __builtin_trap() /* STUB: not implemented */; }

template <typename TValue>
bool receiverWait(
    Receiver<TValue>& receiver, detail::IChannelCallback* callback) { __builtin_trap() /* STUB: not implemented */; }

template <typename TValue>
detail::IChannelCallback* cancelReceiverWait(Receiver<TValue>& receiver) { __builtin_trap() /* STUB: not implemented */; }

template <typename TValue>
std::optional<Try<TValue>> receiverGetValue(Receiver<TValue>& receiver) { __builtin_trap() /* STUB: not implemented */; }

template <typename TValue>
std::pair<detail::ChannelBridgePtr<TValue>, detail::ReceiverQueue<TValue>>
receiverUnbuffer(Receiver<TValue>&& receiver) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

template <typename TValue>
class Receiver<TValue>::Waiter : public detail::IChannelCallback {
 public:
  Waiter(
      Receiver<TValue>* receiver,
      folly::CancellationToken cancelToken,
      bool closeOnCancel)
      : state_(State{.receiver = receiver}),
        cancelCallback_(
            makeCancellationCallback(std::move(cancelToken), closeOnCancel)) { __builtin_trap() /* STUB: not implemented */; }

  bool await_ready() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool await_suspend(
      folly::coro::coroutine_handle<> awaitingCoroutine) noexcept { __builtin_trap() /* STUB: not implemented */; }

  std::optional<TValue> await_resume() { __builtin_trap() /* STUB: not implemented */; }

  // FIXME: The default implementation of `value_or_error_or_stopped` will
  // convert the `getResult()` branch below that returns an empty `Try` into an
  // error state.  That's because the normal `folly::coro` contract does not
  // allow producing an empty `Try`.  Therefore, any future
  // `await_resume_result()` implementation should investigate the intended
  // semantics of this `getResult()` logic, and provide better handling:
  //
  //   if (!state.receiver) {
  //     return Try<TValue>();
  //   }
  //
  // Also, after D73731681 (rich_error), supporting `await_resume_result()`
  // will be also motivated by better perf for signaling cancellation.
  Try<TValue> await_resume_try() { __builtin_trap() /* STUB: not implemented */; }

 protected:
  struct State {
    Receiver<TValue>* receiver;
    folly::coro::coroutine_handle<> awaitingCoroutine{};
    bool cancelled{false};
  };

  std::unique_ptr<folly::CancellationCallback> makeCancellationCallback(
      folly::CancellationToken cancelToken, bool closeOnCancel) { __builtin_trap() /* STUB: not implemented */; }

  void consume(detail::ChannelBridgeBase*) override { __builtin_trap() /* STUB: not implemented */; }

  void canceled(detail::ChannelBridgeBase*) override { __builtin_trap() /* STUB: not implemented */; }

  void resume() { __builtin_trap() /* STUB: not implemented */; }

  Try<TValue> getResult() { __builtin_trap() /* STUB: not implemented */; }

  folly::Synchronized<State> state_;
  std::unique_ptr<folly::CancellationCallback> cancelCallback_;
};

template <typename TValue>
struct Receiver<TValue>::NextSemiAwaitable {
 public:
  explicit NextSemiAwaitable(
      Receiver<TValue>* receiver,
      bool closeOnCancel,
      std::optional<folly::CancellationToken> cancelToken = std::nullopt)
      : receiver_(receiver),
        closeOnCancel_(closeOnCancel),
        cancelToken_(std::move(cancelToken)) { __builtin_trap() /* STUB: not implemented */; }

  [[nodiscard]] Waiter operator co_await() { __builtin_trap() /* STUB: not implemented */; }

  friend NextSemiAwaitable co_withCancellation(
      folly::CancellationToken cancelToken, NextSemiAwaitable&& awaitable) { __builtin_trap() /* STUB: not implemented */; }

 private:
  Receiver<TValue>* receiver_;
  bool closeOnCancel_;
  std::optional<folly::CancellationToken> cancelToken_;
};
} // namespace channels
} // namespace folly
