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

#include <mutex>

#include <folly/CancellationToken.h>
#include <folly/synchronization/detail/Sleeper.h>

namespace folly {
namespace fibers {

namespace detail {

template <class BatonType>
MutexWaiter<BatonType>::~MutexWaiter() { __builtin_trap() /* STUB: not implemented */; }

template <class BatonType>
void MutexWaiter<BatonType>::wait() { __builtin_trap() /* STUB: not implemented */; }

template <class BatonType>
template <class Deadline>
bool MutexWaiter<BatonType>::try_wait_until(Deadline deadline) { __builtin_trap() /* STUB: not implemented */; }

template <class BatonType>
void MutexWaiter<BatonType>::wake() { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

//
// TimedMutex implementation
//

template <typename WaitFunc>
TimedMutex::LockResult TimedMutex::lockHelper(WaitFunc&& waitFunc) { __builtin_trap() /* STUB: not implemented */; }

inline void TimedMutex::lock() { __builtin_trap() /* STUB: not implemented */; }

template <typename Rep, typename Period>
bool TimedMutex::try_lock_for(
    const std::chrono::duration<Rep, Period>& timeout) { __builtin_trap() /* STUB: not implemented */; }

template <typename Clock, typename Duration>
bool TimedMutex::try_lock_until(
    const std::chrono::time_point<Clock, Duration>& deadline) { __builtin_trap() /* STUB: not implemented */; }

inline bool TimedMutex::try_lock() { __builtin_trap() /* STUB: not implemented */; }

inline void TimedMutex::unlock() { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_HAS_COROUTINES
inline folly::coro::Task<void> TimedMutex::co_lock() { __builtin_trap() /* STUB: not implemented */; }

inline folly::coro::Task<std::unique_lock<TimedMutex>>
TimedMutex::co_scoped_lock() { __builtin_trap() /* STUB: not implemented */; }
#endif

//
// TimedRWMutexImpl implementation
//

template <bool ReaderPriority, typename BatonType>
class TimedRWMutexImpl<ReaderPriority, BatonType>::StateLock {
 public:
  // Spin until the state is not locked to apply mutation. The callback can
  // abort at any time.
  template <class Mutation>
  FOLLY_ALWAYS_INLINE static bool tryMutate(
      std::atomic<uint64_t>& stateRef, Mutation mutation) { __builtin_trap() /* STUB: not implemented */; }

  explicit StateLock(std::atomic<uint64_t>& stateRef) : stateRef_(stateRef) { __builtin_trap() /* STUB: not implemented */; }

  ~StateLock() { __builtin_trap() /* STUB: not implemented */; }

  uint64_t& state() { __builtin_trap() /* STUB: not implemented */; }

  void unlock() { __builtin_trap() /* STUB: not implemented */; }

  StateLock(const StateLock&) = delete;
  StateLock(StateLock&&) = delete;
  StateLock& operator=(const StateLock&) = delete;
  StateLock& operator=(StateLock&&) = delete;

 private:
  std::atomic<uint64_t>& stateRef_;
  uint64_t state_;
#ifndef NDEBUG
  uint64_t initialState_;
#endif
  bool locked_ = true;
};

// invariants that must hold when the lock is not held by anyone
template <bool ReaderPriority, typename BatonType>
void TimedRWMutexImpl<ReaderPriority, BatonType>::verify_unlocked_properties(
    [[maybe_unused]] StateLock& slock) const { __builtin_trap() /* STUB: not implemented */; }

template <bool ReaderPriority, typename BatonType>
bool TimedRWMutexImpl<ReaderPriority, BatonType>::shouldReadersWait(
    StateLock& slock) const { __builtin_trap() /* STUB: not implemented */; }

template <bool ReaderPriority, typename BatonType>
/* static */ bool
TimedRWMutexImpl<ReaderPriority, BatonType>::shouldReadersWait(uint64_t state) { __builtin_trap() /* STUB: not implemented */; }

template <bool ReaderPriority, typename BatonType>
bool TimedRWMutexImpl<ReaderPriority, BatonType>::try_lock_shared_fast() { __builtin_trap() /* STUB: not implemented */; }

template <bool ReaderPriority, typename BatonType>
bool TimedRWMutexImpl<ReaderPriority, BatonType>::try_unlock_shared_fast() { __builtin_trap() /* STUB: not implemented */; }

template <bool ReaderPriority, typename BatonType>
void TimedRWMutexImpl<ReaderPriority, BatonType>::lock_shared() { __builtin_trap() /* STUB: not implemented */; }

template <bool ReaderPriority, typename BatonType>
template <typename Rep, typename Period>
bool TimedRWMutexImpl<ReaderPriority, BatonType>::try_lock_shared_for(
    const std::chrono::duration<Rep, Period>& timeout) { __builtin_trap() /* STUB: not implemented */; }

template <bool ReaderPriority, typename BatonType>
template <typename Clock, typename Duration>
bool TimedRWMutexImpl<ReaderPriority, BatonType>::try_lock_shared_until(
    const std::chrono::time_point<Clock, Duration>& deadline) { __builtin_trap() /* STUB: not implemented */; }

template <bool ReaderPriority, typename BatonType>
bool TimedRWMutexImpl<ReaderPriority, BatonType>::try_lock_shared() { __builtin_trap() /* STUB: not implemented */; }

template <bool ReaderPriority, typename BatonType>
void TimedRWMutexImpl<ReaderPriority, BatonType>::unlock_shared() { __builtin_trap() /* STUB: not implemented */; }

template <bool ReaderPriority, typename BatonType>
bool TimedRWMutexImpl<ReaderPriority, BatonType>::try_lock_(StateLock& slock) { __builtin_trap() /* STUB: not implemented */; }

template <bool ReaderPriority, typename BatonType>
void TimedRWMutexImpl<ReaderPriority, BatonType>::lock() { __builtin_trap() /* STUB: not implemented */; }

template <bool ReaderPriority, typename BatonType>
template <typename Rep, typename Period>
bool TimedRWMutexImpl<ReaderPriority, BatonType>::try_lock_for(
    const std::chrono::duration<Rep, Period>& timeout) { __builtin_trap() /* STUB: not implemented */; }

template <bool ReaderPriority, typename BatonType>
template <typename Clock, typename Duration>
bool TimedRWMutexImpl<ReaderPriority, BatonType>::try_lock_until(
    const std::chrono::time_point<Clock, Duration>& deadline) { __builtin_trap() /* STUB: not implemented */; }

template <bool ReaderPriority, typename BatonType>
bool TimedRWMutexImpl<ReaderPriority, BatonType>::try_lock() { __builtin_trap() /* STUB: not implemented */; }

template <bool ReaderPriority, typename BatonType>
void TimedRWMutexImpl<ReaderPriority, BatonType>::unlock() { __builtin_trap() /* STUB: not implemented */; }

template <bool ReaderPriority, typename BatonType>
void TimedRWMutexImpl<ReaderPriority, BatonType>::unlock_() { __builtin_trap() /* STUB: not implemented */; }

template <bool ReaderPriority, typename BatonType>
void TimedRWMutexImpl<ReaderPriority, BatonType>::unlock_and_lock_shared() { __builtin_trap() /* STUB: not implemented */; }
} // namespace fibers
} // namespace folly
