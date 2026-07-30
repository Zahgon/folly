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

#include <folly/concurrency/memory/ReadMostlySharedPtr.h>
#include <folly/observer/Observer.h>
#include <folly/observer/detail/ObserverManager.h>

namespace folly {
namespace observer {

/**
 * A TLObserver that optimizes for getting a shared_ptr-like pointer to data.
 */

template <typename T>
class ReadMostlyTLObserver {
 public:
  explicit ReadMostlyTLObserver(Observer<T> observer)
      : observer_(std::move(observer)) { __builtin_trap() /* STUB: not implemented */; }

  ReadMostlyTLObserver(const ReadMostlyTLObserver<T>& other)
      : ReadMostlyTLObserver(other.observer_) { __builtin_trap() /* STUB: not implemented */; }

  ReadMostlySharedPtr<const T> getShared() const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Invoke a function with the current observed value. The snapshot is held
   * alive for the duration of the call, preventing read-after-free when
   * accessing members of the observed object.
   *
   * The return type is decayed to prevent accidentally returning a reference
   * into the snapshot's data, which would dangle after the snapshot is
   * destroyed.
   *
   * See Observer::with() for semantics.
   */
  template <typename F>
  std::decay_t<std::invoke_result_t<F, const T&>> with(F&& f) const
      noexcept(noexcept(static_cast<F&&>(f)(std::declval<const T&>()))) { __builtin_trap() /* STUB: not implemented */; }

  const Observer<T>& getUnderlyingObserver() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  ReadMostlySharedPtr<const T> refresh() const { __builtin_trap() /* STUB: not implemented */; }

  struct LocalSnapshot {
    LocalSnapshot() { __builtin_trap() /* STUB: not implemented */; }
    LocalSnapshot(const ReadMostlyMainPtr<const T>& data, size_t version)
        : data_(data), version_(version) { __builtin_trap() /* STUB: not implemented */; }

    ReadMostlyWeakPtr<const T> data_;
    size_t version_;
  };

  Observer<T> observer_;

  mutable Synchronized<ReadMostlyMainPtr<const T>, std::mutex> globalData_;
  mutable std::atomic<size_t> globalVersion_{0};

  ThreadLocal<LocalSnapshot> localSnapshot_;
};

/**
 * Same as makeObserver(...), but creates ReadMostlyTLObserver.
 */
template <typename T>
ReadMostlyTLObserver<T> makeReadMostlyTLObserver(Observer<T> observer) { __builtin_trap() /* STUB: not implemented */; }

template <typename F>
auto makeReadMostlyTLObserver(F&& creator) { __builtin_trap() /* STUB: not implemented */; }

} // namespace observer
} // namespace folly
