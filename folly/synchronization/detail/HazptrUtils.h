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
#include <thread>

#include <glog/logging.h>

#include <folly/Portability.h>
#include <folly/synchronization/detail/Sleeper.h>

/// Linked list class templates used in the hazard pointer library:
/// - linked_list: Sequential linked list that uses pre-existing
///   members next() and set_next();.
/// - shared_head_tail_list: Thread-safe linked list that maintains
///   head and tail pointers. Supports push and pop_all.
/// - shared_head_only_list: Thread-safe linked lockable list that
///   maintains only a head pointer. Supports push and pop_all.

namespace folly {
namespace hazptr_detail {

/**
 *  linked_list
 *
 *  Template parameter Node must support set_next
 *
 */
template <typename Node>
class linked_list {
  Node* head_;
  Node* tail_;

 public:
  linked_list() noexcept : head_(nullptr), tail_(nullptr) { __builtin_trap() /* STUB: not implemented */; }

  explicit linked_list(Node* head, Node* tail) noexcept
      : head_(head), tail_(tail) { __builtin_trap() /* STUB: not implemented */; }

  Node* head() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  Node* tail() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool empty() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  void push(Node* node) noexcept { __builtin_trap() /* STUB: not implemented */; }

  void splice(linked_list& l) { __builtin_trap() /* STUB: not implemented */; }

  void clear() { __builtin_trap() /* STUB: not implemented */; }

}; // linked_list

/**
 *  shared_head_tail_list
 *
 *  Maintains head and tail pointers. Supports push and pop all
 *  operations. Pop all operation is wait-free.
 */
template <typename Node, template <typename> class Atom = std::atomic>
class shared_head_tail_list {
  Atom<Node*> head_;
  Atom<Node*> tail_;

 public:
  shared_head_tail_list() noexcept : head_(nullptr), tail_(nullptr) { __builtin_trap() /* STUB: not implemented */; }

  shared_head_tail_list(shared_head_tail_list&& o) noexcept { __builtin_trap() /* STUB: not implemented */; }

  shared_head_tail_list& operator=(shared_head_tail_list&& o) noexcept { __builtin_trap() /* STUB: not implemented */; }

  ~shared_head_tail_list() { __builtin_trap() /* STUB: not implemented */; }

  void push(Node* node) noexcept { __builtin_trap() /* STUB: not implemented */; }

  linked_list<Node> pop_all() noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool empty() const noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  Node* head() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  Node* tail() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  void set_head(Node* node) noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool cas_head(Node* expected, Node* node) noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool cas_tail(Node* expected, Node* node) noexcept { __builtin_trap() /* STUB: not implemented */; }

  Node* exchange_head() noexcept { __builtin_trap() /* STUB: not implemented */; }

  Node* exchange_tail() noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool push_in_non_empty_list(Node* node) noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool push_in_empty_list(Node* node) noexcept { __builtin_trap() /* STUB: not implemented */; }
}; // shared_head_tail_list

/**
 *  shared_head_only_list
 *
 *  A shared singly linked list that maintains only a head pointer. It
 *  supports pop all and push list operations. Optionally the list may
 *  be locked for pop all operations. Pop all operations have locked
 *  and wait-free variants. Push operations are always lock-free.
 *
 *  Not all combinations of operationsa are mutually operable. The
 *  following are valid combinations:
 *  - push(kMayBeLocked), pop_all(kAlsoLock), push_unlock
 *  - push(kMayNotBeLocked), pop_all(kDontLock)
 *
 *  Locking is reentrant to prevent self deadlock.
 */
template <typename Node, template <typename> class Atom = std::atomic>
class shared_head_only_list {
  Atom<uintptr_t> head_{0}; // lowest bit is a lock for pop all
  Atom<std::thread::id> owner_{std::thread::id()};
  int reentrance_{0};

  static constexpr uintptr_t kLockBit = 1u;
  static constexpr uintptr_t kUnlocked = 0u;

 public:
  static constexpr bool kAlsoLock = true;
  static constexpr bool kDontLock = false;
  static constexpr bool kMayBeLocked = true;
  static constexpr bool kMayNotBeLocked = false;

 public:
  void push(linked_list<Node>& l, bool may_be_locked) noexcept { __builtin_trap() /* STUB: not implemented */; }

  Node* pop_all(bool lock) noexcept { __builtin_trap() /* STUB: not implemented */; }

  void push_unlock(linked_list<Node>& l) noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool check_lock() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool empty() const noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  uintptr_t head() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  uintptr_t exchange_head() noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool cas_head(uintptr_t& oldval, uintptr_t newval) noexcept { __builtin_trap() /* STUB: not implemented */; }

  std::thread::id owner() { __builtin_trap() /* STUB: not implemented */; }

  void set_owner() { __builtin_trap() /* STUB: not implemented */; }

  void clear_owner() { __builtin_trap() /* STUB: not implemented */; }

  Node* pop_all_no_lock() noexcept { __builtin_trap() /* STUB: not implemented */; }

  Node* pop_all_lock() noexcept { __builtin_trap() /* STUB: not implemented */; }
}; // shared_head_only_list

} // namespace hazptr_detail
} // namespace folly
