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
#include <memory>

#include <glog/logging.h>

#include <folly/CPortability.h>
#include <folly/Portability.h>
#include <folly/concurrency/CacheLocality.h>
#include <folly/synchronization/Hazptr-fwd.h>
#include <folly/synchronization/detail/HazptrUtils.h>

///
/// Classes related to objects protectable by hazard pointers.
///

namespace folly {

/**
 *  hazptr_obj
 *
 *  Private base class for objects protectable by hazard pointers.
 *
 *  Data members:
 *  - next_: link to next object in private singly linked lists.
 *  - reclaim_: reclamation function for this object.
 *  - cohort_tag_: A pointer to a cohort (where the object is to be
 *    pushed when retired). It can also be used as a tag (see
 *    below).
 *
 *  Cohorts, Tags, Tagged Objects, and Untagged Objects:
 *
 *  - Cohorts: Cohorts (instances of hazptr_obj_cohort) are sets of
 *    retired hazptr_obj-s. Cohorts are used to keep related objects
 *    together instead of being spread across thread local structures
 *    and/or mixed with unrelated objects.
 *
 *  - Tags: A tag is a unique identifier used for fast identification
 *    of related objects for synchronous reclamation. Tags are
 *    implemented as addresses of cohorts, with the lowest bit set (to
 *    save the space of separate cohort and tag data members and to
 *    differentiate from cohorts of untagged objects.
 *
 *  - Tagged objects: Objects are tagged for fast identification. The
 *    primary use case is for synchronous reclamation ((e.g., the
 *    destruction of all Key and Value objects that were part of a
 *    Folly ConcurrentHashMap instance). Member function
 *    set_cohort_tag makes an object tagged.
 *
 *  - Untagged objects: Objects that do not need to be identified
 *    separately from unrelated objects are not tagged (to keep tagged
 *    objects uncluttered). Untagged objects may or may not be
 *    associated with cohorts. An example of untagged objects
 *    associated with cohorts are Segment-s of Folly UnboundedQueue.
 *    Although such objects do not need synchronous reclamation,
 *    keeping them in cohorts helps avoid cases of a few missing
 *    objects delaying the reclamation of large numbers of
 *    link-counted objects. Objects are untagged either by default or
 *    after calling set_cohort_no_tag.
 *
 *  - Thread Safety: Member functions set_cohort_tag and
 *    set_cohort_no_tag are not thread-safe. Thread safety must be
 *    ensured by the calling thread.
 */
template <template <typename> class Atom>
class hazptr_obj {
  using Obj = hazptr_obj<Atom>;
  using ObjList = hazptr_obj_list<Atom>;
  using ReclaimFnPtr = void (*)(Obj*, ObjList&);

  friend class hazptr_domain<Atom>;
  template <typename, template <typename> class, typename>
  friend class hazptr_obj_base;
  template <typename, template <typename> class, typename>
  friend class hazptr_obj_base_linked;
  friend class hazptr_obj_list<Atom>;
  friend class hazptr_detail::linked_list<Obj>;
  friend class hazptr_detail::shared_head_only_list<Obj, Atom>;
  friend class hazptr_detail::shared_head_tail_list<Obj, Atom>;

  static constexpr uintptr_t kTagBit = 1u;

  ReclaimFnPtr reclaim_;
  Obj* next_;
  uintptr_t cohort_tag_;

 public:
  /** Constructors */
  /* All constructors set next_ to this in order to catch misuse bugs
     such as double retire. By default, objects are untagged and not
     associated with a cohort. */

  hazptr_obj() noexcept : next_(this), cohort_tag_(0) { __builtin_trap() /* STUB: not implemented */; }

  hazptr_obj(const Obj& o) noexcept : next_(this), cohort_tag_(o.cohort_tag_) { __builtin_trap() /* STUB: not implemented */; }

  hazptr_obj(Obj&& o) noexcept : next_(this), cohort_tag_(o.cohort_tag_) { __builtin_trap() /* STUB: not implemented */; }

  /** Copy operator */
  Obj& operator=(const Obj&) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** Move operator */
  Obj& operator=(Obj&&) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** cohort_tag */
  uintptr_t cohort_tag() { __builtin_trap() /* STUB: not implemented */; }

  /** cohort */
  hazptr_obj_cohort<Atom>* cohort() { __builtin_trap() /* STUB: not implemented */; }

  /** tagged */
  bool tagged() { __builtin_trap() /* STUB: not implemented */; }

  /** set_cohort_tag: Set cohort and make object tagged. */
  void set_cohort_tag(hazptr_obj_cohort<Atom>* cohort) { __builtin_trap() /* STUB: not implemented */; }

  /** set_cohort_no_tag: Set cohort and make object untagged.  */
  void set_cohort_no_tag(hazptr_obj_cohort<Atom>* cohort) { __builtin_trap() /* STUB: not implemented */; }

 private:
  friend class hazptr_domain<Atom>;
  template <typename, template <typename> class, typename>
  friend class hazptr_obj_base;
  friend class hazptr_obj_cohort<Atom>;

  Obj* next() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  void set_next(Obj* obj) noexcept { __builtin_trap() /* STUB: not implemented */; }

  ReclaimFnPtr reclaim() noexcept { __builtin_trap() /* STUB: not implemented */; }

  const void* raw_ptr() const { __builtin_trap() /* STUB: not implemented */; }

  void pre_retire_check() noexcept { __builtin_trap() /* STUB: not implemented */; }

  void push_obj(hazptr_domain<Atom>& domain) { __builtin_trap() /* STUB: not implemented */; }

  void push_to_retired(hazptr_domain<Atom>& domain) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE void pre_retire_check_fail() noexcept { __builtin_trap() /* STUB: not implemented */; }
}; // hazptr_obj

/**
 *  hazptr_obj_list
 *
 *  List of hazptr_obj-s.
 */
template <template <typename> class Atom>
class hazptr_obj_list {
  using Obj = hazptr_obj<Atom>;
  using List = hazptr_detail::linked_list<Obj>;

  List l_;
  int count_;

 public:
  hazptr_obj_list() noexcept : l_(nullptr, nullptr), count_(0) { __builtin_trap() /* STUB: not implemented */; }

  explicit hazptr_obj_list(Obj* obj) noexcept : l_(obj, obj), count_(1) { __builtin_trap() /* STUB: not implemented */; }

  explicit hazptr_obj_list(Obj* head, Obj* tail, int count) noexcept
      : l_(head, tail), count_(count) { __builtin_trap() /* STUB: not implemented */; }

  Obj* head() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  Obj* tail() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  int count() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  void set_count(int val) { __builtin_trap() /* STUB: not implemented */; }

  bool empty() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  void push(Obj* obj) { __builtin_trap() /* STUB: not implemented */; }

  void splice(hazptr_obj_list<Atom>& l) { __builtin_trap() /* STUB: not implemented */; }

  void clear() { __builtin_trap() /* STUB: not implemented */; }
}; // hazptr_obj_list

/**
 *  hazptr_obj_cohort
 *
 *  List of retired objects. For objects to be retred to a cohort,
 *  either of the hazptr_obj member functions set_cohort_tag or
 *  set_cohort_no_tag needs to be called before the object is retired.
 *
 *  See description of hazptr_obj for notes on cohorts, tags, and
 *  tageed and untagged objects.
 *
 *  [Note: For now supports only the default domain.]
 */
template <template <typename> class Atom>
class hazptr_obj_cohort {
  using Obj = hazptr_obj<Atom>;
  using List = hazptr_detail::linked_list<Obj>;
  using SharedList = hazptr_detail::shared_head_tail_list<Obj, Atom>;

  static constexpr int kThreshold = 20;

  SharedList l_;
  Atom<int> count_;
  Atom<bool> active_;
  Atom<bool> pushed_to_domain_tagged_;
  Atom<Obj*> safe_list_top_;

 public:
  /** Constructor */
  hazptr_obj_cohort() noexcept
      : l_(),
        count_(0),
        active_(true),
        pushed_to_domain_tagged_{false},
        safe_list_top_{nullptr} { __builtin_trap() /* STUB: not implemented */; }

  /** Not copyable or moveable */
  hazptr_obj_cohort(const hazptr_obj_cohort& o) = delete;
  hazptr_obj_cohort(hazptr_obj_cohort&& o) = delete;
  hazptr_obj_cohort& operator=(const hazptr_obj_cohort&& o) = delete;
  hazptr_obj_cohort& operator=(hazptr_obj_cohort&& o) = delete;

  /** Destructor */
  ~hazptr_obj_cohort() { __builtin_trap() /* STUB: not implemented */; }

  /** shutdown_and_reclaim */
  void shutdown_and_reclaim() { __builtin_trap() /* STUB: not implemented */; }

 private:
  friend class hazptr_domain<Atom>;
  friend class hazptr_obj<Atom>;

  bool active() { __builtin_trap() /* STUB: not implemented */; }

  void clear_active() { __builtin_trap() /* STUB: not implemented */; }

  int count() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  void clear_count() noexcept { __builtin_trap() /* STUB: not implemented */; }

  void inc_count() noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool cas_count(int& expected, int newval) noexcept { __builtin_trap() /* STUB: not implemented */; }

  Obj* safe_list_top() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool cas_safe_list_top(Obj*& expected, Obj* newval) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** push_obj */
  void push_obj(Obj* obj) { __builtin_trap() /* STUB: not implemented */; }

  /** push_safe_obj */
  void push_safe_obj(Obj* obj) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /** reclaim_list */
  void reclaim_list(Obj* obj) { __builtin_trap() /* STUB: not implemented */; }

  /** check_threshold_push */
  void check_threshold_push() { __builtin_trap() /* STUB: not implemented */; }

  /** reclaim_safe_list */
  void reclaim_safe_list() { __builtin_trap() /* STUB: not implemented */; }
}; // hazptr_obj_cohort

/**
 *  hazptr_obj_retired_list
 *
 *  Used for maintaining lists of retired objects in domain
 *  structure. Locked operations are used for lists of tagged
 *  objects. Unlocked operations are used for the untagged list.
 */
/** hazptr_obj_retired_list */
template <template <typename> class Atom>
class hazptr_obj_retired_list {
  using Obj = hazptr_obj<Atom>;
  using List = hazptr_detail::linked_list<Obj>;
  using RetiredList = hazptr_detail::shared_head_only_list<Obj, Atom>;

  alignas(hardware_destructive_interference_size) RetiredList retired_;
  Atom<int> count_;

 public:
  static constexpr bool kAlsoLock = RetiredList::kAlsoLock;
  static constexpr bool kDontLock = RetiredList::kDontLock;
  static constexpr bool kMayBeLocked = RetiredList::kMayBeLocked;
  static constexpr bool kMayNotBeLocked = RetiredList::kMayNotBeLocked;

 public:
  hazptr_obj_retired_list() noexcept : count_(0) { __builtin_trap() /* STUB: not implemented */; }

  void push(hazptr_obj_list<Atom>& l, bool may_be_locked) noexcept { __builtin_trap() /* STUB: not implemented */; }

  void push_unlock(hazptr_obj_list<Atom>& l) noexcept { __builtin_trap() /* STUB: not implemented */; }

  int count() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool empty() { __builtin_trap() /* STUB: not implemented */; }

  bool check_threshold_try_zero_count(int thresh) { __builtin_trap() /* STUB: not implemented */; }

  Obj* pop_all(bool lock) { __builtin_trap() /* STUB: not implemented */; }

  bool check_lock() { __builtin_trap() /* STUB: not implemented */; }

 private:
  void add_count(int val) { __builtin_trap() /* STUB: not implemented */; }

  bool cas_count(int& expected, int newval) { __builtin_trap() /* STUB: not implemented */; }
}; // hazptr_obj_retired_list

/**
 *  hazptr_deleter
 *
 *  For empty base optimization.
 */
template <typename T, typename D>
class hazptr_deleter {
  D deleter_;

 public:
  void set_deleter(D d = {}) { __builtin_trap() /* STUB: not implemented */; }

  void delete_obj(T* p) { __builtin_trap() /* STUB: not implemented */; }
};

template <typename T>
class hazptr_deleter<T, std::default_delete<T>> {
 public:
  void set_deleter(std::default_delete<T> = {}) { __builtin_trap() /* STUB: not implemented */; }

  void delete_obj(T* p) { __builtin_trap() /* STUB: not implemented */; }
};

/**
 *  hazptr_obj_base
 *
 *  Base template for objects protected by hazard pointers.
 */
template <typename T, template <typename> class Atom, typename D>
class hazptr_obj_base : public hazptr_obj<Atom>, public hazptr_deleter<T, D> {
 public:
  /* Retire a removed object and pass the responsibility for
   * reclaiming it to the hazptr library */
  void retire(
      D deleter = {},
      hazptr_domain<Atom>& domain = default_hazptr_domain<Atom>()) { __builtin_trap() /* STUB: not implemented */; }

  void retire(hazptr_domain<Atom>& domain) { __builtin_trap() /* STUB: not implemented */; }

 private:
  void pre_retire(D deleter) { __builtin_trap() /* STUB: not implemented */; }

  void set_reclaim() { __builtin_trap() /* STUB: not implemented */; }
}; // hazptr_obj_base

} // namespace folly
