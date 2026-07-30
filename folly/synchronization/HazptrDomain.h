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

#include <folly/Function.h>
#include <folly/Portability.h>
#include <folly/concurrency/container/atomic_grow_array.h>
#include <folly/container/F14Set.h>
#include <folly/detail/StaticSingletonManager.h>
#include <folly/synchronization/AsymmetricThreadFence.h>
#include <folly/synchronization/AtomicUtil.h>
#include <folly/synchronization/Hazptr-fwd.h>
#include <folly/synchronization/HazptrObj.h>
#include <folly/synchronization/HazptrRec.h>
#include <folly/synchronization/HazptrThrLocal.h>
#include <folly/synchronization/detail/Sleeper.h>

///
/// Classes related to hazard pointer domains.
///

namespace folly {

namespace detail {

/** Threshold for the number of retired objects to trigger
    asynchronous reclamation. */
constexpr int hazptr_domain_rcount_threshold() { return {}; }

void hazptr_inline_executor_add(folly::Function<void()> func);

template <template <typename> class Atom>
struct default_hazptr_domain_impl;

} // namespace detail

/**
 *  hazptr_domain
 *
 *  A domain manages a set of hazard pointers and a set of retired objects.
 *
 *  Most user code need not specify any domains.
 *
 *  Notes on destruction order and tagged objects:
 *  - Tagged objects support reclamation order guarantees (i.e.,
 *    synchronous reclamation). A call to cleanup_cohort_tag(tag)
 *    guarantees that all objects with the specified tag are reclaimed
 *    before the function returns.
 *  - There are two types of reclamation operations to consider:
 *   - Asynchronous reclamation: It is triggered by meeting some
 *     threshold for the number of retired objects or the time since
 *     the last asynchronous reclamation. Reclaimed objects may have
 *     different tags or no tags. Hazard pointers are checked and only
 *     unprotected objects are reclaimed. This type is expected to be
 *     expensive but infrequent and the cost is amortized over a large
 *     number of reclaimed objects. This type is needed to guarantee
 *     an upper bound on unreclaimed reclaimable objects.
 *   - Synchronous reclamation: It is invoked by calling
 *     cleanup_cohort_tag for a specific tag. All objects with the
 *     specified tag must be reclaimed unconditionally before
 *     returning from such a function call. Hazard pointers are not
 *     checked. This type of reclamation operation is expected to be
 *     inexpensive and may be invoked more frequently than
 *     asynchronous reclamation.
 *  - Tagged retired objects are kept in a sharded list in the domain
 *    structure.
 *  - Both asynchronous and synchronous reclamation pop all the
 *    objects in the tagged list(s) and sort them into two sets of
 *    reclaimable and unreclaimable objects. The objects in the
 *    reclaimable set are reclaimed and the objects in the
 *    unreclaimable set are pushed back in the tagged list(s).
 *  - The tagged list(s) are locked between popping all objects and
 *    pushing back unreclaimable objects, in order to guarantee that
 *    synchronous reclamation operations do not miss any objects.
 *  - Asynchronous reclamation can release the lock(s) on the tagged
 *    list(s) before reclaiming reclaimable objects, because it pushes
 *    reclaimable tagged objects in their respective cohorts, which
 *    would handle concurrent synchronous reclamation of such objects
 *    properly.
 *  - Synchronous reclamation operations can release the lock on the
 *    tagged list shard before reclaiming objects because the sets of
 *    reclaimable objects by different synchronous reclamation
 *    operations are disjoint.
 */
template <template <typename> class Atom>
class hazptr_domain {
  using Obj = hazptr_obj<Atom>;
  using Rec = hazptr_rec<Atom>;
  using List = hazptr_detail::linked_list<Obj>;
  using ObjList = hazptr_obj_list<Atom>;
  using RetiredList = hazptr_detail::shared_head_only_list<Obj, Atom>;
  using Set = folly::F14FastSet<const void*>;
  using Func = folly::Function<void()>;
  using ExecutorFn = bool (*)(Func&&);

  struct HazptrRecArrayPolicy : atomic_grow_array_policy_default<Rec, Atom> {
    hazptr_domain* domain_{};
    /* implicit */ HazptrRecArrayPolicy(hazptr_domain* domain) noexcept
        : domain_{domain} { __builtin_trap() /* STUB: not implemented */; }
    Rec make() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  };
  using HazptrRecArray = atomic_grow_array<Rec, HazptrRecArrayPolicy>;

  static constexpr int kThreshold = detail::hazptr_domain_rcount_threshold();
  static constexpr int kMultiplier = 2;
  static constexpr int kListTooLarge = 100000;
  static constexpr uint64_t kSyncTimePeriod{2000000000}; // nanoseconds
  static constexpr uintptr_t kTagBit = hazptr_obj<Atom>::kTagBit;
  static constexpr uintptr_t kLockBit = 1;
  static constexpr int kIgnoredLowBits = 8;

  static constexpr int kNumShards = 8;
  static constexpr int kShardMask = kNumShards - 1;
  static_assert(
      (kNumShards & kShardMask) == 0, "kNumShards must be a power of 2");

  Atom<HazptrRecArray*> hprecs_{nullptr};
  Atom<uintptr_t> avail_{reinterpret_cast<uintptr_t>(nullptr)};
  Atom<uint64_t> sync_time_{0};
  /* Using signed int for rcount_ because it may transiently be negative.
     Using signed int for all integer variables that may be involved in
     calculations related to the value of rcount_. */
  Atom<int> hcount_{0};
  Atom<uint16_t> num_bulk_reclaims_{0};
  bool shutdown_{false};
  RetiredList untagged_[kNumShards];
  RetiredList tagged_[kNumShards];
  Atom<int> count_{0};
  Atom<uint64_t> due_time_{0};
  Atom<ExecutorFn> exec_fn_{&no_executor};
  Atom<int> exec_backlog_{0};

  /** is_default_domain_ is loaded in every call to make_hazard_pointer and
   *  ~hazptr_holder. This is the only piece of domain state that is loaded for
   *  reader chrome or critical sections when using the default domain. */
  alignas(hardware_destructive_interference_size) bool is_default_domain_{};

 public:
  /** Constructor */
  hazptr_domain() = default;

  /** Destructor */
  ~hazptr_domain() { __builtin_trap() /* STUB: not implemented */; }

  hazptr_domain(const hazptr_domain&) = delete;
  hazptr_domain(hazptr_domain&&) = delete;
  hazptr_domain& operator=(const hazptr_domain&) = delete;
  hazptr_domain& operator=(hazptr_domain&&) = delete;

  bool is_default_domain() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  void set_executor(ExecutorFn exfn) { __builtin_trap() /* STUB: not implemented */; }

  void clear_executor() { __builtin_trap() /* STUB: not implemented */; }

  /** retire - nonintrusive - allocates memory */
  template <typename T, typename D = std::default_delete<T>>
  void retire(T* obj, D reclaim = {}) { __builtin_trap() /* STUB: not implemented */; }

  /** cleanup */
  void cleanup() noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** delete_hazard_pointers -- Used only for benchmarking */
  void delete_hazard_pointers() { __builtin_trap() /* STUB: not implemented */; }

  /** cleanup_cohort_tag */
  void cleanup_cohort_tag(const hazptr_obj_cohort<Atom>* cohort) noexcept { __builtin_trap() /* STUB: not implemented */; }

  void list_match_tag(
      uintptr_t ftag, Obj* obj, ObjList& match, ObjList& nomatch) { __builtin_trap() /* STUB: not implemented */; }

 private:
  friend struct detail::default_hazptr_domain_impl<Atom>;
  friend void hazptr_domain_push_retired<Atom>(
      hazptr_obj_list<Atom>&, hazptr_domain<Atom>&) noexcept;
  friend hazptr_holder<Atom> make_hazard_pointer<Atom>(hazptr_domain<Atom>&);
  template <uint8_t M, template <typename> class A>
  friend hazptr_array<M, A> make_hazard_pointer_array();
  friend class hazptr_holder<Atom>;
  friend class hazptr_obj<Atom>;
  friend class hazptr_obj_cohort<Atom>;
  friend class hazptr_tc<Atom>;

  struct default_domain_tag {};

  static bool no_executor(Func&&) { __builtin_trap() /* STUB: not implemented */; }

  explicit hazptr_domain(default_domain_tag) noexcept
      : is_default_domain_{true} { __builtin_trap() /* STUB: not implemented */; }

  int load_count() { __builtin_trap() /* STUB: not implemented */; }

  void add_count(int val) { __builtin_trap() /* STUB: not implemented */; }

  int exchange_count(int val) { __builtin_trap() /* STUB: not implemented */; }

  bool cas_count(int& expected, int newval) { __builtin_trap() /* STUB: not implemented */; }

  uint64_t load_due_time() { __builtin_trap() /* STUB: not implemented */; }

  void set_due_time() { __builtin_trap() /* STUB: not implemented */; }

  bool cas_due_time(uint64_t& expected, uint64_t newval) { __builtin_trap() /* STUB: not implemented */; }

  uint16_t load_num_bulk_reclaims() { __builtin_trap() /* STUB: not implemented */; }

  void inc_num_bulk_reclaims() { __builtin_trap() /* STUB: not implemented */; }

  void dec_num_bulk_reclaims() { __builtin_trap() /* STUB: not implemented */; }

  uintptr_t load_avail() { __builtin_trap() /* STUB: not implemented */; }

  void store_avail(uintptr_t val) { __builtin_trap() /* STUB: not implemented */; }

  bool cas_avail(uintptr_t& expval, uintptr_t newval) { __builtin_trap() /* STUB: not implemented */; }

  /** acquire_hprecs */
  Rec* acquire_hprecs(size_t num) { __builtin_trap() /* STUB: not implemented */; }

  /** release_hprec */
  void release_hprec(Rec* hprec) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** release_hprecs */
  void release_hprecs(Rec* head, Rec* tail) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** push_list */
  void push_list(ObjList& l) { __builtin_trap() /* STUB: not implemented */; }

  /** threshold */
  int threshold() { __builtin_trap() /* STUB: not implemented */; }

  /** check_threshold_and_reclaim */
  void check_threshold_and_reclaim() { __builtin_trap() /* STUB: not implemented */; }

  /** calc_shard */
  size_t calc_shard(uintptr_t ftag) { __builtin_trap() /* STUB: not implemented */; }

  size_t calc_shard(Obj* obj) { __builtin_trap() /* STUB: not implemented */; }

  /** check_due_time */
  int check_due_time() { __builtin_trap() /* STUB: not implemented */; }

  /** check_count_threshold */
  int check_count_threshold() { __builtin_trap() /* STUB: not implemented */; }

  /** tagged_empty */
  bool tagged_empty() { __builtin_trap() /* STUB: not implemented */; }

  /** untagged_empty */
  bool untagged_empty() { __builtin_trap() /* STUB: not implemented */; }

  /** extract_retired_objects */
  bool extract_retired_objects(Obj* untagged[], Obj* tagged[]) { __builtin_trap() /* STUB: not implemented */; }

  /** load_hazptr_vals */
  Set load_hazptr_vals() { __builtin_trap() /* STUB: not implemented */; }

  /** match_tagged */
  int match_tagged(Obj* tagged[], Set& hs) { __builtin_trap() /* STUB: not implemented */; }

  /** match_reclaim_untagged */
  int match_reclaim_untagged(Obj* untagged[], Set& hs, bool& done) { __builtin_trap() /* STUB: not implemented */; }

  /** do_reclamation */
  void do_reclamation(int rcount) { __builtin_trap() /* STUB: not implemented */; }

  /** list_walk_sharded */
  template <typename Body>
  void list_walk_sharded(Obj* objs[kNumShards], Body body) { __builtin_trap() /* STUB: not implemented */; }

  /** list_match_condition */
  template <typename Cond>
  void list_match_condition(
      Obj* obj, ObjList& match, ObjList& nomatch, const Cond& cond) { __builtin_trap() /* STUB: not implemented */; }

  /** reclaim_unconditional */
  void reclaim_unconditional(Obj* head, ObjList& children) { __builtin_trap() /* STUB: not implemented */; }

  void reclaim_all_objects() { __builtin_trap() /* STUB: not implemented */; }

  void reclaim_list_transitive(Obj* head) { __builtin_trap() /* STUB: not implemented */; }

  void free_hazptr_recs() { __builtin_trap() /* STUB: not implemented */; }

  void wait_for_zero_bulk_reclaims() { __builtin_trap() /* STUB: not implemented */; }

  std::pair<size_t, Rec*> try_pop_available_hprecs(size_t num) { __builtin_trap() /* STUB: not implemented */; }

  size_t pop_available_hprecs_release_lock(size_t num, Rec* head) { __builtin_trap() /* STUB: not implemented */; }

  void push_available_hprecs(Rec* head, Rec* tail) { __builtin_trap() /* STUB: not implemented */; }

  void dcheck_connected(Rec* head, Rec* tail) { __builtin_trap() /* STUB: not implemented */; }

  HazptrRecArray& get_or_create_hprecs() { __builtin_trap() /* STUB: not implemented */; }
  FOLLY_NOINLINE HazptrRecArray& get_or_create_hprecs_slow() { __builtin_trap() /* STUB: not implemented */; }

  Rec* create_new_hprec() { __builtin_trap() /* STUB: not implemented */; }

  void schedule_reclamation(int rcount) { __builtin_trap() /* STUB: not implemented */; }

  void invoke_reclamation_may_deadlock(Func recl_fn) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_EXPORT FOLLY_NOINLINE void hazptr_warning_list_too_large(
      uintptr_t ftag, size_t shard, int count) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_EXPORT FOLLY_NOINLINE void hazptr_warning_executor_backlog(
      int backlog) { __builtin_trap() /* STUB: not implemented */; }
}; // hazptr_domain

namespace detail {

template <template <typename> class Atom>
struct default_hazptr_domain_impl : hazptr_domain<Atom> {
  using base = hazptr_domain<Atom>;
  using tag = typename base::default_domain_tag;
  default_hazptr_domain_impl() noexcept : base{tag{}} { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace detail

/**
 *  Free functions related to hazptr domains
 */

/** default_hazptr_domain: Returns reference to the default domain */

template <template <typename> class Atom>
FOLLY_ALWAYS_INLINE hazptr_domain<Atom>& default_hazptr_domain() { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> class Atom>
FOLLY_ALWAYS_INLINE hazard_pointer_domain<Atom>&
hazard_pointer_default_domain() { __builtin_trap() /* STUB: not implemented */; }

/** hazptr_domain_push_retired: push a list of retired objects into a domain */
template <template <typename> class Atom>
void hazptr_domain_push_retired(
    hazptr_obj_list<Atom>& l, hazptr_domain<Atom>& domain) noexcept { __builtin_trap() /* STUB: not implemented */; }

/** hazptr_retire */
template <template <typename> class Atom, typename T, typename D>
FOLLY_ALWAYS_INLINE void hazptr_retire(T* obj, D reclaim) { __builtin_trap() /* STUB: not implemented */; }

/** hazptr_cleanup: Reclaims all reclaimable objects retired to the domain */
template <template <typename> class Atom>
void hazptr_cleanup(hazptr_domain<Atom>& domain) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> class Atom>
void hazard_pointer_clean_up(hazard_pointer_domain<Atom>& domain) noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
