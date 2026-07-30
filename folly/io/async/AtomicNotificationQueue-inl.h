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

#include <folly/FileUtil.h>
#include <folly/system/Pid.h>

namespace folly {

template <typename Task>
AtomicNotificationQueue<Task>::Queue::Queue(Queue&& other) noexcept
    : head_(std::exchange(other.head_, nullptr)),
      size_(std::exchange(other.size_, 0)) { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
typename AtomicNotificationQueue<Task>::Queue&
AtomicNotificationQueue<Task>::Queue::operator=(Queue&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
AtomicNotificationQueue<Task>::Queue::~Queue() { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
bool AtomicNotificationQueue<Task>::Queue::empty() const { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
ssize_t AtomicNotificationQueue<Task>::Queue::size() const { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
typename AtomicNotificationQueue<Task>::Node&
AtomicNotificationQueue<Task>::Queue::front() { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
void AtomicNotificationQueue<Task>::Queue::pop() { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
void AtomicNotificationQueue<Task>::Queue::clear() { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
AtomicNotificationQueue<Task>::Queue::Queue(Node* head, ssize_t size)
    : head_(head), size_(size) { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
typename AtomicNotificationQueue<Task>::Queue
AtomicNotificationQueue<Task>::Queue::fromReversed(Node* tail) { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
AtomicNotificationQueue<Task>::AtomicQueue::~AtomicQueue() { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
template <typename... Args>
bool AtomicNotificationQueue<Task>::AtomicQueue::pushImpl(
    std::shared_ptr<RequestContext> rctx, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
template <typename... Args>
bool AtomicNotificationQueue<Task>::AtomicQueue::push(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
template <typename... Args>
bool AtomicNotificationQueue<Task>::AtomicQueue::push(
    std::shared_ptr<RequestContext> rctx, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
bool AtomicNotificationQueue<Task>::AtomicQueue::hasTasks() const { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
typename AtomicNotificationQueue<Task>::Queue
AtomicNotificationQueue<Task>::AtomicQueue::getTasks() { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
typename AtomicNotificationQueue<Task>::Queue
AtomicNotificationQueue<Task>::AtomicQueue::arm() { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
AtomicNotificationQueue<Task>::AtomicNotificationQueue() { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
AtomicNotificationQueue<Task>::~AtomicNotificationQueue() { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
uint32_t AtomicNotificationQueue<Task>::getMaxReadAtOnce() const { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
void AtomicNotificationQueue<Task>::setMaxReadAtOnce(uint32_t maxAtOnce) { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
size_t AtomicNotificationQueue<Task>::size() const { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
bool AtomicNotificationQueue<Task>::empty() const { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
bool AtomicNotificationQueue<Task>::arm() { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
template <typename... Args>
bool AtomicNotificationQueue<Task>::push(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
template <typename... Args>
bool AtomicNotificationQueue<Task>::push(
    std::shared_ptr<RequestContext> rctx, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

template <typename Task>
typename AtomicNotificationQueue<Task>::TryPushResult
AtomicNotificationQueue<Task>::tryPush(Task&& task, uint32_t maxSize) { __builtin_trap() /* STUB: not implemented */; }

namespace detail {
template <typename Task, typename Consumer>
  requires std::is_same<
      invoke_result_t<Consumer, Task&&>,
      AtomicNotificationQueueTaskStatus>::value
AtomicNotificationQueueTaskStatus invokeConsumerWithTask(
    Consumer&& consumer, Task&& task, std::shared_ptr<RequestContext>&& rctx) { __builtin_trap() /* STUB: not implemented */; }

template <typename Task, typename Consumer>
  requires std::is_same<
      invoke_result_t<Consumer, Task&&, std::shared_ptr<RequestContext>&&>,
      AtomicNotificationQueueTaskStatus>::value
AtomicNotificationQueueTaskStatus invokeConsumerWithTask(
    Consumer&& consumer, Task&& task, std::shared_ptr<RequestContext>&& rctx) { __builtin_trap() /* STUB: not implemented */; }

template <typename Task, typename Consumer>
  requires std::is_same<invoke_result_t<Consumer, Task&&>, void>::value
AtomicNotificationQueueTaskStatus invokeConsumerWithTask(
    Consumer&& consumer, Task&& task, std::shared_ptr<RequestContext>&& rctx) { __builtin_trap() /* STUB: not implemented */; }

template <typename Task, typename Consumer>
  requires std::is_same<
      invoke_result_t<Consumer, Task&&, std::shared_ptr<RequestContext>&&>,
      void>::value
AtomicNotificationQueueTaskStatus invokeConsumerWithTask(
    Consumer&& consumer, Task&& task, std::shared_ptr<RequestContext>&& rctx) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

template <typename Task>
template <typename Consumer>
bool AtomicNotificationQueue<Task>::drive(Consumer&& consumer) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
