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

#include <folly/Try.h>
#include <folly/channels/detail/AtomicQueue.h>

namespace folly {
namespace channels {
namespace detail {

class ChannelBridgeBase {};

class IChannelCallback {
 public:
  virtual ~IChannelCallback() = default;

  virtual void consume(ChannelBridgeBase* bridge) = 0;

  virtual void canceled(ChannelBridgeBase* bridge) = 0;
};

using SenderQueue = typename folly::channels::detail::Queue<Unit>;

template <typename TValue>
using ReceiverQueue = typename folly::channels::detail::Queue<Try<TValue>>;

template <typename TValue>
class ChannelBridge : public ChannelBridgeBase {
 public:
  struct Deleter {
    void operator()(ChannelBridge<TValue>* ptr) { __builtin_trap() /* STUB: not implemented */; }
  };
  using Ptr = std::unique_ptr<ChannelBridge<TValue>, Deleter>;

  static Ptr create() { __builtin_trap() /* STUB: not implemented */; }

  Ptr copy() { __builtin_trap() /* STUB: not implemented */; }

  // These should only be called from the sender thread

  template <typename U = TValue>
  void senderPush(U&& value) { __builtin_trap() /* STUB: not implemented */; }

  bool senderWait(IChannelCallback* callback) { __builtin_trap() /* STUB: not implemented */; }

  IChannelCallback* cancelSenderWait() { __builtin_trap() /* STUB: not implemented */; }

  void senderClose() { __builtin_trap() /* STUB: not implemented */; }

  void senderClose(exception_wrapper ex) { __builtin_trap() /* STUB: not implemented */; }

  bool isSenderClosed() { __builtin_trap() /* STUB: not implemented */; }

  SenderQueue senderGetValues() { __builtin_trap() /* STUB: not implemented */; }

  // These should only be called from the receiver thread

  void receiverCancel() { __builtin_trap() /* STUB: not implemented */; }

  bool isReceiverCancelled() { __builtin_trap() /* STUB: not implemented */; }

  bool receiverWait(IChannelCallback* callback) { __builtin_trap() /* STUB: not implemented */; }

  IChannelCallback* cancelReceiverWait() { __builtin_trap() /* STUB: not implemented */; }

  ReceiverQueue<TValue> receiverGetValues() { __builtin_trap() /* STUB: not implemented */; }

 private:
  using ReceiverAtomicQueue = typename folly::channels::detail::
      AtomicQueue<IChannelCallback, Try<TValue>>;

  using SenderAtomicQueue =
      typename folly::channels::detail::AtomicQueue<IChannelCallback, Unit>;

  void decref() { __builtin_trap() /* STUB: not implemented */; }

  ReceiverAtomicQueue receiverQueue_;
  SenderAtomicQueue senderQueue_;
  std::atomic<int8_t> refCount_{1};
};

template <typename TValue>
using ChannelBridgePtr = typename ChannelBridge<TValue>::Ptr;
} // namespace detail
} // namespace channels
} // namespace folly
