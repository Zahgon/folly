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

#include <folly/channels/detail/AtomicQueue.h>
#include <folly/coro/Baton.h>
#include <folly/coro/Coroutine.h>
#include <folly/coro/Mutex.h>
#include <folly/coro/Task.h>

#if FOLLY_HAS_COROUTINES

namespace folly {
namespace coro {
namespace detail {
template <bool UseMutex>
struct SmallUnboundedQueueBase {
  auto co_scoped_lock() { __builtin_trap() /* STUB: not implemented */; }
};
template <>
struct SmallUnboundedQueueBase<true> {
  auto co_scoped_lock() { __builtin_trap() /* STUB: not implemented */; }
  folly::coro::Mutex mutex_;
};
} // namespace detail

// Alternative to coro::UnboundedQueue with much smaller memory size when empty
// but lower throughput.
// Substantially worse in multi-consumer case.
// Only supports enqueue(T) and dequeue().

template <typename T, bool SingleProducer = false, bool SingleConsumer = false>
class SmallUnboundedQueue : detail::SmallUnboundedQueueBase<!SingleConsumer> {
  struct Consumer {
    void consume() { __builtin_trap() /* STUB: not implemented */; }
    void canceled() { __builtin_trap() /* STUB: not implemented */; }
    folly::coro::Baton baton;
  };

 public:
  ~SmallUnboundedQueue() { __builtin_trap() /* STUB: not implemented */; }

  template <typename U = T>
  void enqueue(U&& val) { __builtin_trap() /* STUB: not implemented */; }

  folly::coro::Task<T> dequeue() { __builtin_trap() /* STUB: not implemented */; }

 private:
  folly::channels::detail::AtomicQueue<Consumer, T> queue_;
  folly::channels::detail::Queue<T> buffer_;
};

} // namespace coro
} // namespace folly

#endif // FOLLY_HAS_COROUTINES
