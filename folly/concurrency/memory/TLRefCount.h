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

#include <folly/ThreadLocal.h>
#include <folly/synchronization/AsymmetricThreadFence.h>
#include <folly/synchronization/detail/Sleeper.h>

namespace folly {

class TLRefCount {
 public:
  using Int = int64_t;

  TLRefCount()
      : localCount_([&]() { return LocalRefCount(*this); }),
        collectGuard_(this, [](void*) {}) { __builtin_trap() /* STUB: not implemented */; }

  ~TLRefCount() noexcept { __builtin_trap() /* STUB: not implemented */; }

  // This can't increment from 0.
  Int operator++() noexcept { __builtin_trap() /* STUB: not implemented */; }

  Int operator--() noexcept { __builtin_trap() /* STUB: not implemented */; }

  Int operator*() const { __builtin_trap() /* STUB: not implemented */; }

  void useGlobal() noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename Container>
  static void useGlobal(const Container& refCountPtrs) { __builtin_trap() /* STUB: not implemented */; }

 private:
  using AtomicInt = std::atomic<Int>;

  enum class State {
    LOCAL,
    GLOBAL_TRANSITION,
    GLOBAL,
  };

  class LocalRefCount {
   public:
    explicit LocalRefCount(TLRefCount& refCount) : refCount_(refCount) { __builtin_trap() /* STUB: not implemented */; }

    ~LocalRefCount() { __builtin_trap() /* STUB: not implemented */; }

    void collect() { __builtin_trap() /* STUB: not implemented */; }

    bool operator++() { __builtin_trap() /* STUB: not implemented */; }

    bool operator--() { __builtin_trap() /* STUB: not implemented */; }

   private:
    bool update(Int delta) { __builtin_trap() /* STUB: not implemented */; }

    AtomicInt count_{0};
    std::atomic<bool> inUpdate_{false};
    TLRefCount& refCount_;

    std::mutex collectMutex_;
    Int collectCount_{0};
    std::shared_ptr<void> collectGuard_;
  };

  std::atomic<State> state_{State::LOCAL};
  folly::ThreadLocal<LocalRefCount, TLRefCount> localCount_;
  std::atomic<int64_t> globalCount_{1};
  std::mutex globalMutex_;
  std::shared_ptr<void> collectGuard_;
};

} // namespace folly
