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

#include <algorithm>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <utility>

#include <glog/logging.h>
#include <folly/Likely.h>
#include <folly/lang/Bits.h>

template <typename T>
class DynamicRingQueueTestHelper;

namespace folly {

/**
 * A ring buffer queue backed by a power-of-two sized array that grows
 * on overflow. Not thread-safe.
 */
template <typename T>
class DynamicRingQueue {
 public:
  static constexpr uint32_t kMaxCapacity = 1u << 31;

  DynamicRingQueue() = default;

  explicit DynamicRingQueue(uint32_t capacity) { __builtin_trap() /* STUB: not implemented */; }

  ~DynamicRingQueue() = default;

  DynamicRingQueue(const DynamicRingQueue&) = delete;
  DynamicRingQueue& operator=(const DynamicRingQueue&) = delete;

  DynamicRingQueue(DynamicRingQueue&& other) noexcept
      : mask_(std::exchange(other.mask_, ~0u)),
        buf_(std::move(other.buf_)),
        head_(std::exchange(other.head_, 0)),
        tail_(std::exchange(other.tail_, 0)) { __builtin_trap() /* STUB: not implemented */; }

  DynamicRingQueue& operator=(DynamicRingQueue&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  void push(T val) { __builtin_trap() /* STUB: not implemented */; }

  T pop() { __builtin_trap() /* STUB: not implemented */; }

  uint32_t size() const { __builtin_trap() /* STUB: not implemented */; }
  uint32_t capacity() const { __builtin_trap() /* STUB: not implemented */; }
  uint32_t max_size() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  bool empty() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  void grow() { __builtin_trap() /* STUB: not implemented */; }

  template <typename U>
  friend class ::DynamicRingQueueTestHelper;

  uint32_t mask_{~0u};
  std::unique_ptr<T[]> buf_{nullptr};
  uint32_t head_{0};
  uint32_t tail_{0};
};

} // namespace folly
