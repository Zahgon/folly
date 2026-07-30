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
#include <atomic>
#include <vector>

#include <glog/logging.h>

#include <folly/lang/Align.h>
#include <folly/lang/Bits.h>
#include <folly/synchronization/Hazptr-fwd.h>
#include <folly/synchronization/HazptrObj.h>
#include <folly/synchronization/HazptrRec.h>

#if FOLLY_HAZPTR_THR_LOCAL

#include <folly/SingletonThreadLocal.h>

#endif // FOLLY_HAZPTR_THR_LOCAL

/**
 *  Thread local classes and singletons
 */

namespace folly {

/**
 *  hazptr_tc_entry
 *
 *  Thread cache entry.
 */
template <template <typename> class Atom>
class hazptr_tc_entry {
  hazptr_rec<Atom>* hprec_;

  template <uint8_t, template <typename> class>
  friend class hazptr_array;
  template <uint8_t, template <typename> class>
  friend class hazptr_local;
  friend class hazptr_tc<Atom>;
  template <uint8_t M, template <typename> class A>
  friend hazptr_array<M, A> make_hazard_pointer_array();

  FOLLY_ALWAYS_INLINE void fill(hazptr_rec<Atom>* hprec) noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE hazptr_rec<Atom>* get() const noexcept { __builtin_trap() /* STUB: not implemented */; }
}; // hazptr_tc_entry

/**
 *  hazptr_tc:
 *
 *  Thread cache of hazptr_rec-s that belong to the default domain.
 *
 *  Uses a single dynamically-sized vector as the backing store. The
 *  hot paths (try_get, try_put) touch two cache lines for pure
 *  thread-local work with no atomics or contention: one for the
 *  vector metadata (data pointer, size, capacity) and count, and one
 *  for the actual entry being read or written.
 *
 *  A usage-aware decay mechanism gradually releases excess records
 *  (those beyond kCapacity) back to the domain when demand has
 *  subsided. Every kDecayThreshold fast-path puts when count exceeds
 *  kCapacity, the algorithm checks whether the excess was actively
 *  used during the window. If underutilized, both the record count
 *  and the allocation are shrunk, reclaiming memory. Active use
 *  (via try_put_slow) resets the tick counter and starts a new decay
 *  window.
 */
template <template <typename> class Atom>
class alignas(hardware_constructive_interference_size) hazptr_tc {
  static constexpr size_t kCapacity = 16;
  static constexpr size_t kDecayThreshold = 1024;

  using Rec = hazptr_rec<Atom>;
  using Entry = hazptr_tc_entry<Atom>;

  size_t count_{0};
  size_t window_start_{0};
  uint32_t put_tick_{0};
  bool local_{false}; // for debug mode only
  std::vector<Entry> vec_;

 public:
  hazptr_tc() : vec_(kCapacity) { __builtin_trap() /* STUB: not implemented */; }
  ~hazptr_tc() { __builtin_trap() /* STUB: not implemented */; }

  hazptr_tc(const hazptr_tc&) = delete;
  hazptr_tc(hazptr_tc&&) = delete;
  hazptr_tc& operator=(const hazptr_tc&) = delete;
  hazptr_tc& operator=(hazptr_tc&&) = delete;

  static constexpr size_t min_capacity() noexcept { return {}; }

  FOLLY_ALWAYS_INLINE size_t count() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  size_t allocated_capacity() const noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  template <uint8_t, template <typename> class>
  friend class hazptr_array;
  friend class hazptr_holder<Atom>;
  template <uint8_t, template <typename> class>
  friend class hazptr_local;
  friend hazptr_holder<Atom> make_hazard_pointer<Atom>(hazptr_domain<Atom>&);
  template <uint8_t M, template <typename> class A>
  friend hazptr_array<M, A> make_hazard_pointer_array();
  friend void hazptr_tc_evict<Atom>();
  template <template <typename> class A>
  friend struct hazptr_tc_tester;

  FOLLY_ALWAYS_INLINE
  Entry& operator[](size_t i) noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE Rec* try_get() noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE bool try_put(Rec* hprec) noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE bool try_put_slow(Rec* hprec) noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE void decay() { __builtin_trap() /* STUB: not implemented */; }

  void shrink_to(size_t new_count, size_t new_cap) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE void set_count(size_t val) noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE void fill(size_t num) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE void evict(size_t num) { __builtin_trap() /* STUB: not implemented */; }

  void evict() { __builtin_trap() /* STUB: not implemented */; }

  void release_hprecs(size_t from, size_t to) { __builtin_trap() /* STUB: not implemented */; }

  bool local() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  void set_local(bool b) noexcept { __builtin_trap() /* STUB: not implemented */; }
}; // hazptr_tc

#if FOLLY_HAZPTR_THR_LOCAL

struct hazptr_tc_tls_tag {};
/** hazptr_tc_tls */
template <template <typename> class Atom>
FOLLY_ALWAYS_INLINE hazptr_tc<Atom>& hazptr_tc_tls() { __builtin_trap() /* STUB: not implemented */; }

/** hazptr_tc_evict -- Used only for benchmarking */
template <template <typename> class Atom>
void hazptr_tc_evict() { __builtin_trap() /* STUB: not implemented */; }

#endif // FOLLY_HAZPTR_THR_LOCAL

} // namespace folly
