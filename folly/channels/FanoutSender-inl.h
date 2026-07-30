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

#include <folly/channels/Channel.h>
#include <folly/channels/detail/Utility.h>
#include <folly/container/F14Set.h>
#include <folly/executors/SequencedExecutor.h>

namespace folly {
namespace channels {

namespace detail {
template <typename ValueType>
class FanoutSenderProcessor : public IChannelCallback {
 private:
  struct State {
    folly::F14FastSet<ChannelBridge<ValueType>*> senders_;
    bool handleDestroyed_{false};
  };

  using WLockedStatePtr = typename folly::Synchronized<State>::WLockedPtr;

 public:
  /**
   * Subscribes with an already-created sender.
   */
  void addSender(detail::ChannelBridgePtr<ValueType> sender) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Sends the given value to all corresponding receivers.
   */
  template <typename U = ValueType>
  void write(U&& element) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * This is called when the user's FanoutSender object has been destroyed.
   */
  void destroyHandle(CloseResult closeResult) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Returns whether this fanout channel has any output receivers.
   */
  size_t numSubscribers() const { __builtin_trap() /* STUB: not implemented */; }

  std::pair<bool, ChannelBridgePtr<ValueType>>
  stealSenderAndDestorySelfIfSingle() { __builtin_trap() /* STUB: not implemented */; }

  static ChannelState getSenderState(ChannelBridge<ValueType>* sender) { __builtin_trap() /* STUB: not implemented */; }

 private:
  /**
   * Called when receiving a cancellation from an output receiver.
   */
  void consume(ChannelBridgeBase* bridge) override { __builtin_trap() /* STUB: not implemented */; }

  void canceled(ChannelBridgeBase*) override { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Processes the cancellation of a sender (indicating that the consumer of
   * the corresponding output receiver has stopped consuming).
   */
  void processSenderCancelled(
      WLockedStatePtr state, ChannelBridge<ValueType>* sender) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Processes the destruction of the user's FanoutChannel object.  We will
   * cancel the receiver and trigger cancellation for all senders not already
   * cancelled.
   */
  void processHandleDestroyed(WLockedStatePtr state, CloseResult closeResult) { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Deletes the given sender.
   */
  void deleteSender(ChannelBridge<ValueType>* sender) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Deletes this object if we have already processed cancellation for the
   * receiver and all senders, and if the user's FanoutChannel object was
   * destroyed.
   */
  void maybeDelete(WLockedStatePtr state) { __builtin_trap() /* STUB: not implemented */; }

  folly::Synchronized<State> state_;
};
} // namespace detail

template <typename ValueType>
FanoutSender<ValueType>::FanoutSender()
    : senders_(static_cast<detail::ChannelBridge<ValueType>*>(nullptr)) { __builtin_trap() /* STUB: not implemented */; }

template <typename ValueType>
FanoutSender<ValueType>::FanoutSender(FanoutSender&& other) noexcept
    : senders_(std::move(other.senders_)) { __builtin_trap() /* STUB: not implemented */; }

template <typename ValueType>
FanoutSender<ValueType>& FanoutSender<ValueType>::operator=(
    FanoutSender&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename ValueType>
FanoutSender<ValueType>::~FanoutSender() { __builtin_trap() /* STUB: not implemented */; }

template <typename ValueType>
Receiver<ValueType> FanoutSender<ValueType>::subscribe(
    std::vector<ValueType> initialValues) { __builtin_trap() /* STUB: not implemented */; }

template <typename ValueType>
void FanoutSender<ValueType>::subscribe(Sender<ValueType> newSender) { __builtin_trap() /* STUB: not implemented */; }

template <typename ValueType>
bool FanoutSender<ValueType>::anySubscribers() const { __builtin_trap() /* STUB: not implemented */; }

template <typename ValueType>
std::uint64_t FanoutSender<ValueType>::numSubscribers() const { __builtin_trap() /* STUB: not implemented */; }

template <typename ValueType>
template <typename U>
void FanoutSender<ValueType>::write(U&& element) { __builtin_trap() /* STUB: not implemented */; }

template <typename ValueType>
void FanoutSender<ValueType>::close(exception_wrapper ex) && { __builtin_trap() /* STUB: not implemented */; }

template <typename ValueType>
bool FanoutSender<ValueType>::anySubscribersImpl() const { __builtin_trap() /* STUB: not implemented */; }

template <typename ValueType>
bool FanoutSender<ValueType>::hasProcessor() const { __builtin_trap() /* STUB: not implemented */; }

template <typename ValueType>
detail::ChannelBridge<ValueType>* FanoutSender<ValueType>::getSingleSender()
    const { __builtin_trap() /* STUB: not implemented */; }

template <typename ValueType>
detail::FanoutSenderProcessor<ValueType>*
FanoutSender<ValueType>::getProcessor() const { __builtin_trap() /* STUB: not implemented */; }

template <typename ValueType>
void FanoutSender<ValueType>::clearSendersWithClosedReceivers() const { __builtin_trap() /* STUB: not implemented */; }
} // namespace channels
} // namespace folly
