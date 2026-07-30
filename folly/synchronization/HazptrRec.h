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

#include <folly/concurrency/CacheLocality.h>
#include <folly/synchronization/Hazptr-fwd.h>

namespace folly {

/**
 *  hazptr_rec:
 *
 *  Contains the actual hazard pointer.
 */
template <template <typename> class Atom>
class alignas(hardware_destructive_interference_size) hazptr_rec {
  Atom<const void*> hazptr_{nullptr}; // the hazard pointer
  hazptr_domain<Atom>* domain_;
  hazptr_rec* nextAvail_{nullptr}; // Next available hazard pointer.

  friend class hazptr_domain<Atom>;
  friend class hazptr_holder<Atom>;
  friend class hazptr_tc<Atom>;
  friend hazptr_holder<Atom> make_hazard_pointer<Atom>(hazptr_domain<Atom>&);
  template <uint8_t M, template <typename> class A>
  friend hazptr_array<M, A> make_hazard_pointer_array();

  explicit hazptr_rec(hazptr_domain<Atom>* domain) noexcept : domain_{domain} { __builtin_trap() /* STUB: not implemented */; }

  const void* hazptr(std::memory_order order) const noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE void reset_hazptr(const void* p = nullptr) noexcept { __builtin_trap() /* STUB: not implemented */; }

  hazptr_rec<Atom>* next_avail() { __builtin_trap() /* STUB: not implemented */; }

  void set_next_avail(hazptr_rec<Atom>* rec) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE hazptr_domain<Atom>* domain() { __builtin_trap() /* STUB: not implemented */; }
}; // hazptr_rec

} // namespace folly
