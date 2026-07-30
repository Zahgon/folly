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
#include <climits>
#include <cmath>
#include <memory>
#include <mutex>
#include <type_traits>
#include <vector>

#include <boost/random.hpp>
#include <glog/logging.h>

#include <folly/ConstexprMath.h>
#include <folly/CppAttributes.h>
#include <folly/Memory.h>
#include <folly/ThreadLocal.h>
#include <folly/memory/Allocator.h>
#include <folly/synchronization/MicroSpinLock.h>

namespace folly {
namespace detail {

template <typename ValT, typename NodeT>
class csl_iterator;

template <typename T>
class SkipListNode {
  enum : uint16_t {
    IS_HEAD_NODE = 1,
    MARKED_FOR_REMOVAL = (1 << 1),
    FULLY_LINKED = (1 << 2),
  };

 public:
  using value_type = T;

  SkipListNode(const SkipListNode&) = delete;
  SkipListNode& operator=(const SkipListNode&) = delete;

  template <
      typename NodeAlloc,
      typename U,
      typename =
          typename std::enable_if<std::is_convertible<U, T>::value>::type>
  static SkipListNode* create(
      NodeAlloc& alloc, int height, U&& data, bool isHead = false) { __builtin_trap() /* STUB: not implemented */; }

  template <typename NodeAlloc>
  static void destroy(NodeAlloc& alloc, SkipListNode* node) { __builtin_trap() /* STUB: not implemented */; }

  template <typename NodeAlloc>
  struct DestroyIsNoOp
      : StrictConjunction<
            AllocatorHasTrivialDeallocate<NodeAlloc>,
            std::is_trivially_destructible<SkipListNode>> {};

  // copy the head node to a new head node assuming lock acquired
  SkipListNode* copyHead(SkipListNode* node) { __builtin_trap() /* STUB: not implemented */; }

  inline SkipListNode* skip(int layer) const { __builtin_trap() /* STUB: not implemented */; }

  // next valid node as in the linked list
  SkipListNode* next() { __builtin_trap() /* STUB: not implemented */; }

  void setSkip(uint8_t h, SkipListNode* next) { __builtin_trap() /* STUB: not implemented */; }

  value_type& data() { __builtin_trap() /* STUB: not implemented */; }
  const value_type& data() const { __builtin_trap() /* STUB: not implemented */; }
  int maxLayer() const { __builtin_trap() /* STUB: not implemented */; }
  int height() const { __builtin_trap() /* STUB: not implemented */; }

  std::unique_lock<MicroSpinLock> acquireGuard() { __builtin_trap() /* STUB: not implemented */; }

  bool fullyLinked() const { __builtin_trap() /* STUB: not implemented */; }
  bool markedForRemoval() const { __builtin_trap() /* STUB: not implemented */; }
  bool isHeadNode() const { __builtin_trap() /* STUB: not implemented */; }

  void setIsHeadNode() { __builtin_trap() /* STUB: not implemented */; }
  void setFullyLinked() { __builtin_trap() /* STUB: not implemented */; }
  void setMarkedForRemoval() { __builtin_trap() /* STUB: not implemented */; }

 private:
  // Note! this can only be called from create() as a placement new.
  template <typename U>
  SkipListNode(uint8_t height, U&& data, bool isHead)
      : height_(height), data_(std::forward<U>(data)) { __builtin_trap() /* STUB: not implemented */; }

  ~SkipListNode() { __builtin_trap() /* STUB: not implemented */; }

  uint16_t getFlags() const { __builtin_trap() /* STUB: not implemented */; }
  void setFlags(uint16_t flags) { __builtin_trap() /* STUB: not implemented */; }

  // TODO(xliu): on x86_64, it's possible to squeeze these into
  // skip_[0] to maybe save 8 bytes depending on the data alignments.
  // NOTE: currently this is x86_64 only anyway, due to the
  // MicroSpinLock.
  std::atomic<uint16_t> flags_;
  const uint8_t height_;
  MicroSpinLock spinLock_;

  value_type data_;

  std::atomic<SkipListNode*> skip_[0];
};

class SkipListRandomHeight {
  enum { kMaxHeight = 64 };

 public:
  // make it a singleton.
  static SkipListRandomHeight* instance() { __builtin_trap() /* STUB: not implemented */; }

  int getHeight(int maxHeight) const { __builtin_trap() /* STUB: not implemented */; }

  size_t getSizeLimit(int height) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  SkipListRandomHeight() { __builtin_trap() /* STUB: not implemented */; }

  void initLookupTable() { __builtin_trap() /* STUB: not implemented */; }

  static double randomProb() { __builtin_trap() /* STUB: not implemented */; }

  double lookupTable_[kMaxHeight];
  size_t sizeLimitTable_[kMaxHeight];
};

template <typename NodeType, typename NodeAlloc, typename = void>
class NodeRecycler;

template <typename NodeType, typename NodeAlloc>
class NodeRecycler<
    NodeType,
    NodeAlloc,
    typename std::enable_if<
        !NodeType::template DestroyIsNoOp<NodeAlloc>::value>::type> {
 public:
  explicit NodeRecycler(const NodeAlloc& alloc)
      : refs_(0), dirty_(false), alloc_(alloc) { __builtin_trap() /* STUB: not implemented */; }

  explicit NodeRecycler() : refs_(0), dirty_(false) { __builtin_trap() /* STUB: not implemented */; }

  ~NodeRecycler() { __builtin_trap() /* STUB: not implemented */; }

  void add(NodeType* node) { __builtin_trap() /* STUB: not implemented */; }

  int addRef() { __builtin_trap() /* STUB: not implemented */; }

  int releaseRef() { __builtin_trap() /* STUB: not implemented */; }

  NodeAlloc& alloc() { __builtin_trap() /* STUB: not implemented */; }

 private:
  int refs() const { __builtin_trap() /* STUB: not implemented */; }

  std::unique_ptr<std::vector<NodeType*>> nodes_;
  std::atomic<int32_t> refs_; // current number of visitors to the list
  std::atomic<bool> dirty_; // whether *nodes_ is non-empty
  MicroSpinLock lock_; // protects access to *nodes_
  [[FOLLY_ATTR_NO_UNIQUE_ADDRESS]] NodeAlloc alloc_;
};

// In case of arena allocator, no recycling is necessary, and it's possible
// to save on ConcurrentSkipList size.
template <typename NodeType, typename NodeAlloc>
class NodeRecycler<
    NodeType,
    NodeAlloc,
    typename std::enable_if<
        NodeType::template DestroyIsNoOp<NodeAlloc>::value>::type> {
 public:
  explicit NodeRecycler(const NodeAlloc& alloc) : alloc_(alloc) { __builtin_trap() /* STUB: not implemented */; }

  void addRef() { __builtin_trap() /* STUB: not implemented */; }
  void releaseRef() { __builtin_trap() /* STUB: not implemented */; }

  void add(NodeType* /* node */) { __builtin_trap() /* STUB: not implemented */; }

  NodeAlloc& alloc() { __builtin_trap() /* STUB: not implemented */; }

 private:
  [[FOLLY_ATTR_NO_UNIQUE_ADDRESS]] NodeAlloc alloc_;
};

} // namespace detail
} // namespace folly
