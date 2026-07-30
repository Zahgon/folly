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

/**
 * Higher performance (up to 10x) atomic increment using thread caching.
 */

#pragma once

#include <atomic>

#include <folly/Likely.h>
#include <folly/ThreadLocal.h>

namespace folly {

// Note that readFull requires holding a lock and iterating through all of the
// thread local objects with the same Tag, so if you have a lot of
// ThreadCachedInt's you should considering breaking up the Tag space even
// further.
template <class IntT, class Tag = IntT>
class ThreadCachedInt {
  struct IntCache;

 public:
  explicit ThreadCachedInt(IntT initialVal = 0, uint32_t cacheSize = 1000)
      : target_(initialVal), cacheSize_(cacheSize) { __builtin_trap() /* STUB: not implemented */; }

  ThreadCachedInt(const ThreadCachedInt&) = delete;
  ThreadCachedInt& operator=(const ThreadCachedInt&) = delete;

  void increment(IntT inc) { __builtin_trap() /* STUB: not implemented */; }

  // Quickly grabs the current value which may not include some cached
  // increments.
  IntT readFast() const { __builtin_trap() /* STUB: not implemented */; }

  // Reads the current value plus all the cached increments.  Requires grabbing
  // a lock, so this is significantly slower than readFast().
  IntT readFull() const { __builtin_trap() /* STUB: not implemented */; }

  // Quickly reads and resets current value (doesn't reset cached increments).
  IntT readFastAndReset() { __builtin_trap() /* STUB: not implemented */; }

  // This function is designed for accumulating into another counter, where you
  // only want to count each increment once.  It can still get the count a
  // little off, however, but it should be much better than calling readFull()
  // and set(0) sequentially.
  IntT readFullAndReset() { __builtin_trap() /* STUB: not implemented */; }

  void setCacheSize(uint32_t newSize) { __builtin_trap() /* STUB: not implemented */; }

  uint32_t getCacheSize() const { __builtin_trap() /* STUB: not implemented */; }

  ThreadCachedInt& operator+=(IntT inc) { __builtin_trap() /* STUB: not implemented */; }
  ThreadCachedInt& operator-=(IntT inc) { __builtin_trap() /* STUB: not implemented */; }
  // pre-increment (we don't support post-increment)
  ThreadCachedInt& operator++() { __builtin_trap() /* STUB: not implemented */; }
  ThreadCachedInt& operator--() { __builtin_trap() /* STUB: not implemented */; }

  // Thread-safe set function.
  // This is a best effort implementation. In some edge cases, there could be
  // data loss (missing counts)
  void set(IntT newVal) { __builtin_trap() /* STUB: not implemented */; }

 private:
  std::atomic<IntT> target_;
  std::atomic<uint32_t> cacheSize_;
  ThreadLocalPtr<IntCache, Tag, AccessModeStrict>
      cache_; // Must be last for dtor ordering

  // This should only ever be modified by one thread
  struct IntCache {
    ThreadCachedInt* parent_;
    mutable std::atomic<IntT> val_;
    mutable uint32_t numUpdates_;
    std::atomic<bool> reset_;

    explicit IntCache(ThreadCachedInt& parent)
        : parent_(&parent), val_(0), numUpdates_(0), reset_(false) { __builtin_trap() /* STUB: not implemented */; }

    void increment(IntT inc) { __builtin_trap() /* STUB: not implemented */; }

    void flush() const { __builtin_trap() /* STUB: not implemented */; }

    ~IntCache() { __builtin_trap() /* STUB: not implemented */; }
  };
};

} // namespace folly
