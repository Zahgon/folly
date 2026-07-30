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

#include <fmt/format.h>
#include <folly/CancellationToken.h>
#include <folly/channels/Channel.h>
#include <folly/channels/ConsumeChannel.h>
#include <folly/channels/Producer.h>
#include <folly/coro/Task.h>

namespace folly {
namespace channels {

template <typename TValue>
Producer<TValue>::KeepAlive::KeepAlive(Producer<TValue>* ptr) : ptr_(ptr) { __builtin_trap() /* STUB: not implemented */; }

template <typename TValue>
Producer<TValue>::KeepAlive::~KeepAlive() { __builtin_trap() /* STUB: not implemented */; }

template <typename TValue>
Producer<TValue>::KeepAlive::KeepAlive(
    Producer<TValue>::KeepAlive&& other) noexcept
    : ptr_(std::exchange(other.ptr_, nullptr)) { __builtin_trap() /* STUB: not implemented */; }

template <typename TValue>
typename Producer<TValue>::KeepAlive& Producer<TValue>::KeepAlive::operator=(
    Producer<TValue>::KeepAlive&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename TValue>
Producer<TValue>::Producer(
    Sender<TValue> sender,
    folly::Executor::KeepAlive<folly::SequencedExecutor> executor)
    : sender_(std::move(detail::senderGetBridge(sender))),
      executor_(std::move(executor)) { __builtin_trap() /* STUB: not implemented */; }

template <typename TValue>
void Producer<TValue>::write(TValue value) { __builtin_trap() /* STUB: not implemented */; }

template <typename TValue>
void Producer<TValue>::close(std::optional<exception_wrapper> ex) { __builtin_trap() /* STUB: not implemented */; }

template <typename TValue>
bool Producer<TValue>::isClosed() { __builtin_trap() /* STUB: not implemented */; }

template <typename TValue>
folly::Executor::KeepAlive<folly::SequencedExecutor>
Producer<TValue>::getExecutor() { __builtin_trap() /* STUB: not implemented */; }

template <typename TValue>
typename Producer<TValue>::KeepAlive Producer<TValue>::getKeepAlive() { __builtin_trap() /* STUB: not implemented */; }

template <typename TValue>
void Producer<TValue>::consume(detail::ChannelBridgeBase*) { __builtin_trap() /* STUB: not implemented */; }

template <typename TValue>
void Producer<TValue>::canceled(detail::ChannelBridgeBase* bridge) { __builtin_trap() /* STUB: not implemented */; }

namespace detail {
template <typename TProducer>
class ProducerImpl : public TProducer {
  template <typename ProducerType, typename... Args>
  friend Receiver<typename ProducerType::ValueType> makeProducer(
      folly::Executor::KeepAlive<folly::SequencedExecutor> executor,
      Args&&... args);

 public:
  using TProducer::TProducer;

 private:
  void ensureMakeProducerUsedForCreation() override { __builtin_trap() /* STUB: not implemented */; }
};
} // namespace detail

template <typename TProducer, typename... Args>
Receiver<typename TProducer::ValueType> makeProducer(
    folly::Executor::KeepAlive<folly::SequencedExecutor> executor,
    Args&&... args) { __builtin_trap() /* STUB: not implemented */; }
} // namespace channels
} // namespace folly
