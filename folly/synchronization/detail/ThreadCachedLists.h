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

#include <glog/logging.h>

#include <folly/Function.h>
#include <folly/Synchronized.h>
#include <folly/ThreadLocal.h>
#include <folly/synchronization/detail/ThreadCachedTag.h>

namespace folly {

namespace detail {

// This is a thread-local cached, multi-producer single-consumer
// queue, similar to a concurrent version of std::list.
//
class ThreadCachedListsBase {
 public:
  struct Node {
    folly::Function<void()> cb_;
    Node* next_{nullptr};
  };
};

class ThreadCachedLists : public ThreadCachedListsBase {
 public:
  struct AtomicListHead {
    std::atomic<Node*> tail_{nullptr};
    std::atomic<Node*> head_{nullptr};
  };

  // Non-concurrent list, similar to std::list.
  struct ListHead {
    Node* head_{nullptr};
    Node* tail_{nullptr};

    // Run func on each list node.
    template <typename Func>
    void forEach(Func func) { __builtin_trap() /* STUB: not implemented */; }

    // Splice other in to this list.
    // Afterwards, other is a valid empty listhead.
    void splice(ListHead& other) { __builtin_trap() /* STUB: not implemented */; }

    void splice(AtomicListHead& other) { __builtin_trap() /* STUB: not implemented */; }
  };

  // Push a node on a thread-local list.  Returns true if local list
  // was pushed global.
  //
  // push() and splice() are optimistic w.r.t setting the list head: The
  // first pusher cas's the list head, which functions as a lock until
  // tail != null.  The first pusher then sets tail_ = head_.
  //
  // splice() does the opposite: steals the tail_ via exchange, then
  // unlocks the list again by setting head_ to null.
  void push(Node* node) { __builtin_trap() /* STUB: not implemented */; }

  // Collect all thread local lists to a single local list.
  // This function is threadsafe with concurrent push()es,
  // but only a single thread may call collect() at a time.
  void collect(ListHead& list) { __builtin_trap() /* STUB: not implemented */; }

 private:
  // Push list to the global list.
  void pushGlobal(ListHead& list);

  folly::Synchronized<ListHead> ghead_;

  struct TLHead : public AtomicListHead {
    ThreadCachedLists* parent_;

   public:
    TLHead(ThreadCachedLists* parent) : parent_(parent) { __builtin_trap() /* STUB: not implemented */; }

    ~TLHead() { __builtin_trap() /* STUB: not implemented */; }
  };

  folly::ThreadLocalPtr<TLHead, ThreadCachedTag> lhead_;
};

} // namespace detail
} // namespace folly
