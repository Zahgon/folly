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

#include <atomic>
#include <cassert>
#include <memory>
#include <utility>
#include <glog/logging.h>

#include <folly/lang/Assume.h>

namespace folly {
namespace channels {
namespace detail {

template <typename T>
class Queue {
 public:
  constexpr Queue() noexcept { }
  constexpr Queue(Queue&& other) noexcept
      : head_(std::exchange(other.head_, nullptr)) { }
  Queue& operator=(Queue&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }
  ~Queue() { __builtin_trap() /* STUB: not implemented */; }

  bool empty() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  T& front() noexcept { __builtin_trap() /* STUB: not implemented */; }

  void pop() noexcept { __builtin_trap() /* STUB: not implemented */; }

  void clear() { __builtin_trap() /* STUB: not implemented */; }

  explicit operator bool() const { __builtin_trap() /* STUB: not implemented */; }

  struct Node {
    explicit Node(T&& t) : value(std::move(t)) { __builtin_trap() /* STUB: not implemented */; }

    T value;
    Node* next{nullptr};
  };

  constexpr explicit Queue(Node* head) noexcept : head_(head) { }
  static Queue fromReversed(Node* tail) noexcept { __builtin_trap() /* STUB: not implemented */; }

  Node* head_{nullptr};
};

template <typename Consumer, typename Message>
class AtomicQueue {
 public:
  using MessageQueue = Queue<Message>;

  AtomicQueue() { __builtin_trap() /* STUB: not implemented */; }
  ~AtomicQueue() { __builtin_trap() /* STUB: not implemented */; }
  AtomicQueue(const AtomicQueue&) = delete;
  AtomicQueue& operator=(const AtomicQueue&) = delete;

  template <typename... ConsumerArgs>
  void push(Message&& value, ConsumerArgs&&... consumerArgs) { __builtin_trap() /* STUB: not implemented */; }

  template <typename... ConsumerArgs>
  bool wait(Consumer* consumer, ConsumerArgs&&... consumerArgs) { __builtin_trap() /* STUB: not implemented */; }

  template <typename... ConsumerArgs>
  void close(ConsumerArgs&&... consumerArgs) { __builtin_trap() /* STUB: not implemented */; }

  bool isClosed() { __builtin_trap() /* STUB: not implemented */; }

  template <typename... ConsumerArgs>
  MessageQueue getMessages(ConsumerArgs&&... consumerArgs) { __builtin_trap() /* STUB: not implemented */; }

  Consumer* cancelCallback() { __builtin_trap() /* STUB: not implemented */; }

 private:
  enum class Type : intptr_t { EMPTY = 0, CONSUMER = 1, TAIL = 2, CLOSED = 3 };

  static constexpr intptr_t kTypeMask = 3;
  static constexpr intptr_t kPointerMask = ~kTypeMask;

  std::atomic<intptr_t> storage_{0};
};
} // namespace detail
} // namespace channels
} // namespace folly
