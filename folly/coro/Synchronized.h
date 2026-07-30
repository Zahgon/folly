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

#include <functional>
#include <mutex>
#include <utility>

#include <folly/Utility.h>
#include <folly/coro/SharedLock.h>
#include <folly/coro/SharedMutex.h>
#include <folly/coro/Task.h>
#include <folly/coro/Traits.h>

namespace folly::coro {

namespace detail {

template <typename CoroMutexType>
struct SynchronizedMutexTraits;

template <>
struct SynchronizedMutexTraits<SharedMutexFair> {
  using CoroMutex = SharedMutexFair;
  using ReadLock = SharedLock<CoroMutex>;
  using WriteLock = std::unique_lock<CoroMutex>;

  static inline auto co_readLock(CoroMutex& mutex) { __builtin_trap() /* STUB: not implemented */; }

  static inline ReadLock tryReadLock(CoroMutex& mutex) noexcept(
      noexcept(ReadLock(mutex, std::try_to_lock))) { __builtin_trap() /* STUB: not implemented */; }

  static inline auto co_writeLock(CoroMutex& mutex) { __builtin_trap() /* STUB: not implemented */; }

  static inline auto tryWriteLock(CoroMutex& mutex) noexcept(
      noexcept(WriteLock(mutex, std::try_to_lock))) { __builtin_trap() /* STUB: not implemented */; }

  static inline void unlock(ReadLock& lock) noexcept(noexcept(lock.unlock())) { __builtin_trap() /* STUB: not implemented */; }

  static inline void unlock(WriteLock& lock) noexcept(noexcept(lock.unlock())) { __builtin_trap() /* STUB: not implemented */; }

  static inline auto ownsLock(const ReadLock& lock) noexcept(
      noexcept(lock.owns_lock())) { __builtin_trap() /* STUB: not implemented */; }

  static inline auto ownsLock(const WriteLock& lock) noexcept(
      noexcept(lock.owns_lock())) { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace detail

/**
 * This class is an adaptation of the folly::Synchronized class but is designed
 * to work with coro-compatible mutexes like coro::SharedMutexFair instead.
 *
 * In practice what this means is
 * that we can co_await gaining the read/write lock rather than blocking whilst
 * acquiring it.
 *
 * The API is not a complete clone of everything that folly::Synchronized
 * supports but is instead the minimum of what we need. Ultimately this classes
 * main job is to abstract away gaining the locks.
 */
template <
    typename Inner,
    typename CoroMutexType = SharedMutexFair,
    typename CoroMutexTraits = detail::SynchronizedMutexTraits<CoroMutexType>>
class Synchronized : public NonCopyableNonMovable {
 public:
  using Traits = CoroMutexTraits;
  using CoroMutex = typename Traits::CoroMutex;
  using ReadLock = typename Traits::ReadLock;
  using WriteLock = typename Traits::WriteLock;

  Synchronized() noexcept(noexcept(CoroMutex{}) && noexcept(Inner{})) = default;

  explicit Synchronized(const Inner& rhs) noexcept(noexcept(Inner(rhs)))
      : inner_(rhs) { __builtin_trap() /* STUB: not implemented */; }

  explicit Synchronized(Inner&& rhs) noexcept(noexcept(Inner(std::move(rhs))))
      : inner_(std::move(rhs)) { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Args>
  explicit Synchronized(std::in_place_t, Args&&... args)
      : inner_(std::forward<Args>(args)...) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * A RAII wrapper around a pointer to the underlying object together with
   * a lock on the underlying mutex.
   *
   * If acquired with a try-lock style method, you must check the boolean
   * value of the locked pointer before dereferencing it.
   */
  template <typename ValueType, typename LockType>
  class GenericLockedPtr : public MoveOnly {
   public:
    GenericLockedPtr(GenericLockedPtr&& other) noexcept(
        noexcept(LockType(std::move(other.lock_))))
        : lock_(std::move(other.lock_)),
          ptr_(std::exchange(other.ptr_, nullptr)) { __builtin_trap() /* STUB: not implemented */; }

    GenericLockedPtr& operator=(GenericLockedPtr&& other) noexcept(
        noexcept(lock_ = std::move(other.lock_))) { __builtin_trap() /* STUB: not implemented */; }

    ValueType* operator->() const noexcept { __builtin_trap() /* STUB: not implemented */; }

    ValueType& operator*() const noexcept { __builtin_trap() /* STUB: not implemented */; }

    void unlock() { __builtin_trap() /* STUB: not implemented */; }

    explicit operator bool() const noexcept { __builtin_trap() /* STUB: not implemented */; }

   private:
    friend class Synchronized;
    explicit GenericLockedPtr(LockType&& lock, ValueType* ptr)
        : lock_(std::move(lock)), ptr_(ptr) { __builtin_trap() /* STUB: not implemented */; }

    LockType lock_;
    ValueType* ptr_ = nullptr;
  };

  using ReadLockedPtr = GenericLockedPtr<const Inner, ReadLock>;
  using WriteLockedPtr = GenericLockedPtr<Inner, WriteLock>;

  Task<WriteLockedPtr> wLock() { __builtin_trap() /* STUB: not implemented */; }

  Task<ReadLockedPtr> rLock() const { __builtin_trap() /* STUB: not implemented */; }

  ReadLockedPtr tryRLock() const { __builtin_trap() /* STUB: not implemented */; }

  WriteLockedPtr tryWLock() { __builtin_trap() /* STUB: not implemented */; }

  template <typename FuncT>
  using rlock_result_t = invoke_result_t<FuncT, ReadLockedPtr>;

  template <typename FuncT>
  using wlock_result_t = invoke_result_t<FuncT, WriteLockedPtr>;

  template <typename FuncT, typename ReturnT = rlock_result_t<FuncT>>
  typename std::enable_if<!is_semi_awaitable_v<ReturnT>, Task<ReturnT>>::type
  withRLock(FuncT func) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename FuncT, typename ReturnT = rlock_result_t<FuncT>>
  typename std::enable_if<
      is_semi_awaitable_v<ReturnT>,
      Task<semi_await_result_t<ReturnT>>>::type
  withRLock(FuncT func) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename FuncT, typename ReturnT = wlock_result_t<FuncT>>
  typename std::enable_if<!is_semi_awaitable_v<ReturnT>, Task<ReturnT>>::type
  withWLock(FuncT func) { __builtin_trap() /* STUB: not implemented */; }

  template <typename FuncT, typename ReturnT = wlock_result_t<FuncT>>
  typename std::enable_if<
      is_semi_awaitable_v<ReturnT>,
      Task<semi_await_result_t<ReturnT>>>::type
  withWLock(FuncT func) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Temporarlily locks both objects and swaps their underlying data.
   *
   * Mimics the behaviour of folly::Synchronized in that we return early if you
   * try to swap with itself and gains locks in ascending memory order to
   * prevent deadlocks.
   */
  Task<void> swap(Synchronized& rhs) { __builtin_trap() /* STUB: not implemented */; }

  Task<Inner> copy() const { __builtin_trap() /* STUB: not implemented */; }

  Task<void> swap(Inner& newInner) { __builtin_trap() /* STUB: not implemented */; }

 private:
  mutable CoroMutex mutex_;
  Inner inner_;
};

} // namespace folly::coro
