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

#include <memory>

#include <folly/CppAttributes.h>
#include <folly/concurrency/CoreCachedSharedPtr.h>
#include <folly/observer/Observer.h>
#include <folly/observer/detail/ObserverManager.h>

namespace folly {
namespace observer {

template <typename T>
class CoreCachedObserver {
  struct CoreCachedSnapshot {
    explicit CoreCachedSnapshot(std::shared_ptr<const T> data)
        : data_(std::move(data)) { __builtin_trap() /* STUB: not implemented */; }

    const T& operator*() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
      return *get();
    }
    const T* operator->() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
      return get();
    }
    const T* get() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
      return data_.get();
    }

    std::shared_ptr<const T> getShared() const& { __builtin_trap() /* STUB: not implemented */; }
    std::shared_ptr<const T> getShared() && { __builtin_trap() /* STUB: not implemented */; }

   private:
    std::shared_ptr<const T> data_;
  };

 public:
  explicit CoreCachedObserver(Observer<T> observer)
      : observer_(std::move(observer)),
        data_(observer_.getSnapshot().getShared()),
        callback_(observer_.addCallback([this](Snapshot<T> snapshot) {
          data_.reset(std::move(snapshot).getShared());
        })) { __builtin_trap() /* STUB: not implemented */; }

  // callback_ captures this, so we cannot move it, hence only the copy
  // constructor is defined (moves will fall back to copy).
  CoreCachedObserver(const CoreCachedObserver& r)
      : CoreCachedObserver(r.observer_) { __builtin_trap() /* STUB: not implemented */; }
  CoreCachedObserver& operator=(const CoreCachedObserver& r) { __builtin_trap() /* STUB: not implemented */; }

  CoreCachedSnapshot getSnapshot() const { __builtin_trap() /* STUB: not implemented */; }
  CoreCachedSnapshot operator*() const { __builtin_trap() /* STUB: not implemented */; }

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
  Observer<T> observer_;
  AtomicCoreCachedSharedPtr<const T> data_;
  CallbackHandle callback_;
};

/**
 * Same as makeObserver(...), but creates CoreCachedObserver.
 */
template <typename T>
CoreCachedObserver<T> makeCoreCachedObserver(Observer<T> observer) { __builtin_trap() /* STUB: not implemented */; }

template <typename F>
auto makeCoreCachedObserver(F&& creator) { __builtin_trap() /* STUB: not implemented */; }

} // namespace observer
} // namespace folly
