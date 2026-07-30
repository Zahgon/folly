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
#include <cstdint>
#include <thread>

#include <folly/PackedSyncPtr.h>
#include <folly/concurrency/detail/AtomicSharedPtr-detail.h>
#include <folly/memory/SanitizeLeak.h>
#include <folly/synchronization/AtomicStruct.h>
#include <folly/synchronization/AtomicUtil.h>
#include <folly/synchronization/detail/AtomicUtils.h>

#if defined(__GLIBCXX__) && FOLLY_HAS_PACKED_SYNC_PTR
#define FOLLY_HAS_ATOMIC_SHARED_PTR_HOOKED 1
#else
#define FOLLY_HAS_ATOMIC_SHARED_PTR_HOOKED 0
#endif

namespace folly {

#if FOLLY_HAS_ATOMIC_SHARED_PTR_HOOKED

/*
 * This is an implementation of the std::atomic_shared_ptr TS
 * http://en.cppreference.com/w/cpp/experimental/atomic_shared_ptr
 * https://isocpp.org/files/papers/N4162.pdf
 *
 * AFAIK, the only other implementation is Anthony Williams from
 * Just::thread library:
 *
 * https://github.com/anthonywilliams/atomic_shared_ptr
 *
 * implementation details:
 *
 * Basically, three things need to be atomically exchanged to make this work:
 * * the local count
 * * the pointer to the control block
 * * the aliased pointer, if any.
 *
 * The Williams version does it with DWcas: 32 bits for local count, 64
 * bits for control block ptr, and he changes the shared_ptr
 * implementation to also store the aliased pointers using a linked list
 * like structure, and provides 32-bit index accessors to them (like
 * IndexedMemPool trick).
 *
 * This version instead stores the 48 bits of address, plus 16 bits of
 * local count in a single 8byte pointer.  This avoids 'lock cmpxchg16b',
 * which is much slower than 'lock xchg' in the normal 'store' case.  In
 * the less-common aliased pointer scenario, we just allocate it in a new
 * block, and store a pointer to that instead.
 *
 * Note that even if we only want to use the 3-bits of pointer alignment,
 * this trick should still work - Any more than 4 concurrent accesses
 * will have to go to an external map count instead (slower, but lots of
 * concurrent access will be slow anyway due to bouncing cachelines).
 *
 * As a perf optimization, we currently batch up local count and only
 * move it global every once in a while.  This means load() is usually
 * only a single atomic operation, instead of 3.  For this trick to work,
 * we probably need at least 8 bits to make batching worth it.
 */

// A note on noexcept: If the pointer is an aliased pointer,
// store() will allocate.  Otherwise is noexcept.

template <
    typename T,
    template <typename> class Atom = std::atomic,
    typename CountedDetail = detail::shared_ptr_internals>
class atomic_shared_ptr {
  using SharedPtr = typename CountedDetail::template CountedPtr<T>;
  using BasePtr = typename CountedDetail::counted_base;
  using PackedPtr = folly::PackedSyncPtr<BasePtr>;

 public:
  atomic_shared_ptr() noexcept { __builtin_trap() /* STUB: not implemented */; }
  explicit atomic_shared_ptr(SharedPtr foo) /* noexcept */
      : atomic_shared_ptr() { __builtin_trap() /* STUB: not implemented */; }
  atomic_shared_ptr(const atomic_shared_ptr<T>&) = delete;

  ~atomic_shared_ptr() { __builtin_trap() /* STUB: not implemented */; }
  void operator=(SharedPtr desired) /* noexcept */ { __builtin_trap() /* STUB: not implemented */; }
  void operator=(const atomic_shared_ptr<T>&) = delete;

  bool is_lock_free() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  SharedPtr load(
      std::memory_order order = std::memory_order_seq_cst) const noexcept { __builtin_trap() /* STUB: not implemented */; }

  /* implicit */ operator SharedPtr() const { __builtin_trap() /* STUB: not implemented */; }

  void store(
      SharedPtr n,
      std::memory_order order = std::memory_order_seq_cst) /* noexcept */ { __builtin_trap() /* STUB: not implemented */; }

  SharedPtr exchange(
      SharedPtr n,
      std::memory_order order = std::memory_order_seq_cst) /* noexcept */ { __builtin_trap() /* STUB: not implemented */; }

  bool compare_exchange_weak(
      SharedPtr& expected,
      const SharedPtr& n,
      std::memory_order mo = std::memory_order_seq_cst) noexcept { __builtin_trap() /* STUB: not implemented */; }
  bool compare_exchange_weak(
      SharedPtr& expected,
      const SharedPtr& n,
      std::memory_order success,
      std::memory_order failure) /* noexcept */ { __builtin_trap() /* STUB: not implemented */; }
  bool compare_exchange_weak(
      SharedPtr& expected,
      SharedPtr&& desired,
      std::memory_order mo = std::memory_order_seq_cst) noexcept { __builtin_trap() /* STUB: not implemented */; }
  bool compare_exchange_weak(
      SharedPtr& expected,
      SharedPtr&& desired,
      std::memory_order success,
      std::memory_order failure) /* noexcept */ { __builtin_trap() /* STUB: not implemented */; }
  bool compare_exchange_strong(
      SharedPtr& expected,
      const SharedPtr& n,
      std::memory_order mo = std::memory_order_seq_cst) noexcept { __builtin_trap() /* STUB: not implemented */; }
  bool compare_exchange_strong(
      SharedPtr& expected,
      const SharedPtr& n,
      std::memory_order success,
      std::memory_order failure) /* noexcept */ { __builtin_trap() /* STUB: not implemented */; }
  bool compare_exchange_strong(
      SharedPtr& expected,
      SharedPtr&& desired,
      std::memory_order mo = std::memory_order_seq_cst) noexcept { __builtin_trap() /* STUB: not implemented */; }
  bool compare_exchange_strong(
      SharedPtr& expected,
      SharedPtr&& desired,
      std::memory_order success,
      std::memory_order failure) /* noexcept */ { __builtin_trap() /* STUB: not implemented */; }

 private:
  // Matches packed_sync_pointer.  Must be > max number of local
  // counts.  This is the max number of threads that can access this
  // atomic_shared_ptr at once before we start blocking.
  static constexpr std::uint16_t EXTERNAL_OFFSET{0x2000};
  // Bit signifying aliased constructor
  static constexpr std::uint16_t ALIASED_PTR{0x4000};

  static std::uint16_t get_local_count(const PackedPtr& p) { __builtin_trap() /* STUB: not implemented */; }

  static void add_external(BasePtr* res, int64_t c = 0) { __builtin_trap() /* STUB: not implemented */; }
  static void release_external(PackedPtr& res, int64_t c = 0) { __builtin_trap() /* STUB: not implemented */; }

  static PackedPtr get_newptr(const SharedPtr& n) { __builtin_trap() /* STUB: not implemented */; }
  static PackedPtr get_newptr(SharedPtr&& n) { __builtin_trap() /* STUB: not implemented */; }
  template <bool kOwn, class S>
  static PackedPtr get_newptr_impl(S&& n) { __builtin_trap() /* STUB: not implemented */; }

  void init() { __builtin_trap() /* STUB: not implemented */; }

  // Check pointer equality considering wrapped aliased pointers.
  bool owners_eq(PackedPtr& p1, BasePtr* p2) { __builtin_trap() /* STUB: not implemented */; }

  SharedPtr get_shared_ptr(const PackedPtr& p, bool inc = true) const { __builtin_trap() /* STUB: not implemented */; }

  /* Get a reference to the pointer, either from the local batch or
   * from the global count.
   *
   * return is the base ptr, and the previous local count, if it is
   * needed for compare_and_swap later.
   */
  PackedPtr takeOwnedBase(std::memory_order order) const noexcept { __builtin_trap() /* STUB: not implemented */; }

  void putOwnedBase(
      BasePtr* p, std::uint16_t count, std::memory_order mo) const noexcept { __builtin_trap() /* STUB: not implemented */; }

  mutable AtomicStruct<PackedPtr, Atom> ptr_;
};

#else

template <typename T>
class atomic_shared_ptr {
 private:
  std::shared_ptr<T> rep_;

 public:
  using value_type = std::shared_ptr<T>;

  atomic_shared_ptr() = default;
  atomic_shared_ptr(std::nullptr_t) noexcept { __builtin_trap() /* STUB: not implemented */; }
  atomic_shared_ptr(std::shared_ptr<T> desired) noexcept
      : rep_{std::move(desired)} { __builtin_trap() /* STUB: not implemented */; }

  atomic_shared_ptr(atomic_shared_ptr const&) = delete;
  atomic_shared_ptr(atomic_shared_ptr&&) = delete;

  void operator=(std::nullptr_t) noexcept { __builtin_trap() /* STUB: not implemented */; }
  void operator=(std::shared_ptr<T> desired) noexcept { __builtin_trap() /* STUB: not implemented */; }

  void operator=(atomic_shared_ptr const&) = delete;
  void operator=(atomic_shared_ptr&&) = delete;

  /* implicit */ operator std::shared_ptr<T>() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool is_lock_free() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  std::shared_ptr<T> load(
      std::memory_order order = std::memory_order_seq_cst) const noexcept { __builtin_trap() /* STUB: not implemented */; }

  void store(
      std::shared_ptr<T> desired,
      std::memory_order order = std::memory_order_seq_cst) noexcept { __builtin_trap() /* STUB: not implemented */; }

  std::shared_ptr<T> exchange(
      std::shared_ptr<T> desired,
      std::memory_order order = std::memory_order_seq_cst) noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool compare_exchange_weak(
      std::shared_ptr<T>& expected,
      std::shared_ptr<T> desired,
      std::memory_order success,
      std::memory_order failure) noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool compare_exchange_weak(
      std::shared_ptr<T>& expected,
      std::shared_ptr<T> desired,
      std::memory_order order = std::memory_order_seq_cst) noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool compare_exchange_strong(
      std::shared_ptr<T>& expected,
      std::shared_ptr<T> desired,
      std::memory_order success,
      std::memory_order failure) noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool compare_exchange_strong(
      std::shared_ptr<T>& expected,
      std::shared_ptr<T> desired,
      std::memory_order order = std::memory_order_seq_cst) noexcept { __builtin_trap() /* STUB: not implemented */; }
};

#endif // FOLLY_HAS_ATOMIC_SHARED_PTR_HOOKED

template <typename T>
atomic_shared_ptr(std::shared_ptr<T>) -> atomic_shared_ptr<T>;

} // namespace folly
