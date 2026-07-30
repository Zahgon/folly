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

// A concurrent skip list (CSL) implementation.
// Ref: http://www.cs.tau.ac.il/~shanir/nir-pubs-web/Papers/OPODIS2006-BA.pdf

/*

This implements a sorted associative container that supports only
unique keys.  (Similar to std::set.)

Features:

  1. Small memory overhead: ~40% less memory overhead compared with
     std::set (1.6 words per node versus 3). It has an minimum of 4
     words (7 words if there nodes got deleted) per-list overhead
     though.

  2. Read accesses (count, find iterator, skipper) are lock-free and
     mostly wait-free (the only wait a reader may need to do is when
     the node it is visiting is in a pending stage, i.e. deleting,
     adding and not fully linked).  Write accesses (remove, add) need
     to acquire locks, but locks are local to the predecessor nodes
     and/or successor nodes.

  3. Good high contention performance, comparable single-thread
     performance.  In the multithreaded case (12 workers), CSL tested
     10x faster than a RWSpinLocked std::set for an averaged sized
     list (1K - 1M nodes).

     Comparable read performance to std::set when single threaded,
     especially when the list size is large, and scales better to
     larger lists: when the size is small, CSL can be 20-50% slower on
     find()/contains().  As the size gets large (> 1M elements),
     find()/contains() can be 30% faster.

     Iterating through a skiplist is similar to iterating through a
     linked list, thus is much (2-6x) faster than on a std::set
     (tree-based).  This is especially true for short lists due to
     better cache locality.  Based on that, it's also faster to
     intersect two skiplists.

  4. Lazy removal with GC support.  The removed nodes get deleted when
     the last Accessor to the skiplist is destroyed.

Caveats:

  1. Write operations are usually 30% slower than std::set in a single
     threaded environment.

  2. Need to have a head node for each list, which has a 4 word
     overhead.

  3. When the list is quite small (< 1000 elements), single threaded
     benchmarks show CSL can be 10x slower than std:set.

  4. The interface requires using an Accessor to access the skiplist.
    (See below.)

  5. Currently x64 only, due to use of MicroSpinLock.

  6. Freed nodes will not be reclaimed as long as there are ongoing
     uses of the list.

Sample usage:

     typedef ConcurrentSkipList<int> SkipListT;
     shared_ptr<SkipListT> sl(SkipListT::createInstance(init_head_height);
     {
       // It's usually good practice to hold an accessor only during
       // its necessary life cycle (but not in a tight loop as
       // Accessor creation incurs ref-counting overhead).
       //
       // Holding it longer delays garbage-collecting the deleted
       // nodes in the list.
       SkipListT::Accessor accessor(sl);
       accessor.insert(23);
       accessor.erase(2);
       for (auto &elem : accessor) {
         // use elem to access data
       }
       ... ...
     }

 Another useful type is the Skipper accessor.  This is useful if you
 want to skip to locations in the way std::lower_bound() works,
 i.e. it can be used for going through the list by skipping to the
 node no less than a specified key.  The Skipper keeps its location as
 state, which makes it convenient for things like implementing
 intersection of two sets efficiently, as it can start from the last
 visited position.

     {
       SkipListT::Accessor accessor(sl);
       SkipListT::Skipper skipper(accessor);
       skipper.to(30);
       if (skipper) {
         CHECK_LE(30, *skipper);
       }
       ...  ...
       // GC may happen when the accessor gets destructed.
     }
*/

#pragma once

#include <algorithm>
#include <atomic>
#include <limits>
#include <memory>
#include <type_traits>

#include <glog/logging.h>

#include <folly/ConcurrentSkipList-inl.h>
#include <folly/Likely.h>
#include <folly/Memory.h>
#include <folly/detail/Iterators.h>
#include <folly/memory/Allocator.h>
#include <folly/synchronization/MicroSpinLock.h>

namespace folly {

template <
    typename T,
    typename Comp = std::less<T>,
    // All nodes are allocated using provided SysAllocator,
    // it should be thread-safe.
    typename NodeAlloc = SysAllocator<char>,
    int MAX_HEIGHT = 24>
class ConcurrentSkipList {
  // MAX_HEIGHT needs to be at least 2 to suppress compiler
  // warnings/errors (Werror=uninitialized triggered due to preds_[1]
  // being treated as a scalar in the compiler).
  static_assert(
      MAX_HEIGHT >= 2 && MAX_HEIGHT < 64,
      "MAX_HEIGHT can only be in the range of [2, 64)");
  using ScopedLocker = std::unique_lock<folly::MicroSpinLock>;
  using SkipListType = ConcurrentSkipList<T, Comp, NodeAlloc, MAX_HEIGHT>;

 public:
  using NodeType = detail::SkipListNode<T>;
  using value_type = T;
  using key_type = T;

  using iterator = detail::csl_iterator<value_type, NodeType>;
  using const_iterator = detail::csl_iterator<const value_type, NodeType>;

  class Accessor;
  class Skipper;

  explicit ConcurrentSkipList(int height, const NodeAlloc& alloc)
      : recycler_(alloc),
        head_(NodeType::create(recycler_.alloc(), height, value_type(), true)) { __builtin_trap() /* STUB: not implemented */; }

  explicit ConcurrentSkipList(int height)
      : recycler_(),
        head_(NodeType::create(recycler_.alloc(), height, value_type(), true)) { __builtin_trap() /* STUB: not implemented */; }

  // Convenience function to get an Accessor to a new instance.
  static Accessor create(int height, const NodeAlloc& alloc) { __builtin_trap() /* STUB: not implemented */; }

  static Accessor create(int height = 1) { __builtin_trap() /* STUB: not implemented */; }

  // Create a shared_ptr skiplist object with initial head height.
  static std::shared_ptr<SkipListType> createInstance(
      int height, const NodeAlloc& alloc) { __builtin_trap() /* STUB: not implemented */; }

  static std::shared_ptr<SkipListType> createInstance(int height = 1) { __builtin_trap() /* STUB: not implemented */; }

  size_t size() const { __builtin_trap() /* STUB: not implemented */; }
  bool empty() const { __builtin_trap() /* STUB: not implemented */; }

  //===================================================================
  // Below are implementation details.
  // Please see ConcurrentSkipList::Accessor for stdlib-like APIs.
  //===================================================================

  ~ConcurrentSkipList() { __builtin_trap() /* STUB: not implemented */; }

 private:
  static bool greater(const value_type& data, const NodeType* node) { __builtin_trap() /* STUB: not implemented */; }

  static bool less(const value_type& data, const NodeType* node) { __builtin_trap() /* STUB: not implemented */; }

  static int findInsertionPoint(
      NodeType* cur,
      int cur_layer,
      const value_type& data,
      NodeType* preds[],
      NodeType* succs[]) { __builtin_trap() /* STUB: not implemented */; }

  int height() const { __builtin_trap() /* STUB: not implemented */; }

  int maxLayer() const { __builtin_trap() /* STUB: not implemented */; }

  size_t incrementSize(int delta) { __builtin_trap() /* STUB: not implemented */; }

  // Returns the node if found, nullptr otherwise.
  NodeType* find(const value_type& data) { __builtin_trap() /* STUB: not implemented */; }

  // lock all the necessary nodes for changing (adding or removing) the list.
  // returns true if all the lock acquired successfully and the related nodes
  // are all validate (not in certain pending states), false otherwise.
  bool lockNodesForChange(
      int nodeHeight,
      ScopedLocker guards[MAX_HEIGHT],
      NodeType* preds[MAX_HEIGHT],
      NodeType* succs[MAX_HEIGHT],
      bool adding = true) { __builtin_trap() /* STUB: not implemented */; }

  // Returns a paired value:
  //   pair.first always stores the pointer to the node with the same input key.
  //     It could be either the newly added data, or the existed data in the
  //     list with the same key.
  //   pair.second stores whether the data is added successfully:
  //     0 means not added, otherwise returns the new size.
  template <typename U>
  std::pair<NodeType*, size_t> addOrGetData(U&& data) { __builtin_trap() /* STUB: not implemented */; }

  bool remove(const value_type& data) { __builtin_trap() /* STUB: not implemented */; }

  const value_type* first() const { __builtin_trap() /* STUB: not implemented */; }

  const value_type* last() const { __builtin_trap() /* STUB: not implemented */; }

  static bool okToDelete(NodeType* candidate, int layer) { __builtin_trap() /* STUB: not implemented */; }

  // find node for insertion/deleting
  int findInsertionPointGetMaxLayer(
      const value_type& data,
      NodeType* preds[],
      NodeType* succs[],
      int* max_layer) const { __builtin_trap() /* STUB: not implemented */; }

  // Find node for access. Returns a paired values:
  // pair.first = the first node that no-less than data value
  // pair.second = 1 when the data value is founded, or 0 otherwise.
  // This is like lower_bound, but not exact: we could have the node marked for
  // removal so still need to check that.
  std::pair<NodeType*, int> findNode(const value_type& data) const { __builtin_trap() /* STUB: not implemented */; }

  // Find node by first stepping down then stepping right. Based on benchmark
  // results, this is slightly faster than findNodeRightDown for better
  // locality on the skipping pointers.
  std::pair<NodeType*, int> findNodeDownRight(const value_type& data) const { __builtin_trap() /* STUB: not implemented */; }

  // find node by first stepping right then stepping down.
  // We still keep this for reference purposes.
  std::pair<NodeType*, int> findNodeRightDown(const value_type& data) const { __builtin_trap() /* STUB: not implemented */; }

  NodeType* lower_bound(const value_type& data) const { __builtin_trap() /* STUB: not implemented */; }

  void growHeight(int height) { __builtin_trap() /* STUB: not implemented */; }

  void recycle(NodeType* node) { __builtin_trap() /* STUB: not implemented */; }

  detail::NodeRecycler<NodeType, NodeAlloc> recycler_;
  std::atomic<NodeType*> head_;
  std::atomic<size_t> size_{0};
};

template <typename T, typename Comp, typename NodeAlloc, int MAX_HEIGHT>
class ConcurrentSkipList<T, Comp, NodeAlloc, MAX_HEIGHT>::Accessor {
  using NodeType = detail::SkipListNode<T>;
  using SkipListType = ConcurrentSkipList<T, Comp, NodeAlloc, MAX_HEIGHT>;

 public:
  using value_type = T;
  using key_type = T;
  using reference = T&;
  using pointer = T*;
  using const_reference = const T&;
  using const_pointer = const T*;
  using size_type = size_t;
  using key_compare = Comp;
  using value_compare = Comp;

  using iterator = typename SkipListType::iterator;
  using const_iterator = typename SkipListType::const_iterator;
  using Skipper = typename SkipListType::Skipper;

  explicit Accessor(std::shared_ptr<ConcurrentSkipList> skip_list)
      : slHolder_(std::move(skip_list)) { __builtin_trap() /* STUB: not implemented */; }

  // Unsafe initializer: the caller assumes the responsibility to keep
  // skip_list valid during the whole life cycle of the Accessor.
  explicit Accessor(ConcurrentSkipList* skip_list) : sl_(skip_list) { __builtin_trap() /* STUB: not implemented */; }

  Accessor(const Accessor& accessor)
      : sl_(accessor.sl_), slHolder_(accessor.slHolder_) { __builtin_trap() /* STUB: not implemented */; }

  Accessor& operator=(const Accessor& accessor) { __builtin_trap() /* STUB: not implemented */; }

  ~Accessor() { __builtin_trap() /* STUB: not implemented */; }

  bool empty() const { __builtin_trap() /* STUB: not implemented */; }
  size_t size() const { __builtin_trap() /* STUB: not implemented */; }
  size_type max_size() const { __builtin_trap() /* STUB: not implemented */; }

  // returns end() if the value is not in the list, otherwise returns an
  // iterator pointing to the data, and it's guaranteed that the data is valid
  // as far as the Accessor is hold.
  iterator find(const key_type& value) { __builtin_trap() /* STUB: not implemented */; }
  const_iterator find(const key_type& value) const { __builtin_trap() /* STUB: not implemented */; }
  size_type count(const key_type& data) const { __builtin_trap() /* STUB: not implemented */; }

  iterator begin() const { __builtin_trap() /* STUB: not implemented */; }
  iterator end() const { __builtin_trap() /* STUB: not implemented */; }
  const_iterator cbegin() const { __builtin_trap() /* STUB: not implemented */; }
  const_iterator cend() const { __builtin_trap() /* STUB: not implemented */; }

  template <
      typename U,
      typename =
          typename std::enable_if<std::is_convertible<U, T>::value>::type>
  std::pair<iterator, bool> insert(U&& data) { __builtin_trap() /* STUB: not implemented */; }
  size_t erase(const key_type& data) { __builtin_trap() /* STUB: not implemented */; }

  iterator lower_bound(const key_type& data) const { __builtin_trap() /* STUB: not implemented */; }

  size_t height() const { __builtin_trap() /* STUB: not implemented */; }

  // first() returns pointer to the first element in the skiplist, or
  // nullptr if empty.
  //
  // last() returns the pointer to the last element in the skiplist,
  // nullptr if list is empty.
  //
  // Note: As concurrent writing can happen, first() is not
  //   guaranteed to be the min_element() in the list. Similarly
  //   last() is not guaranteed to be the max_element(), and both of them can
  //   be invalid (i.e. nullptr), so we name them differently from front() and
  //   tail() here.
  const key_type* first() const { __builtin_trap() /* STUB: not implemented */; }
  const key_type* last() const { __builtin_trap() /* STUB: not implemented */; }

  // Try to remove the last element in the skip list.
  //
  // Returns true if we removed it, false if either the list is empty
  // or a race condition happened (i.e. the used-to-be last element
  // was already removed by another thread).
  bool pop_back() { __builtin_trap() /* STUB: not implemented */; }

  std::pair<key_type*, bool> addOrGetData(const key_type& data) { __builtin_trap() /* STUB: not implemented */; }

  SkipListType* skiplist() const { __builtin_trap() /* STUB: not implemented */; }

  // legacy interfaces
  // TODO:(xliu) remove these.
  // Returns true if the node is added successfully, false if not, i.e. the
  // node with the same key already existed in the list.
  bool contains(const key_type& data) const { __builtin_trap() /* STUB: not implemented */; }
  bool add(const key_type& data) { __builtin_trap() /* STUB: not implemented */; }
  bool remove(const key_type& data) { __builtin_trap() /* STUB: not implemented */; }

 private:
  SkipListType* sl_;
  std::shared_ptr<SkipListType> slHolder_;
};

// implements forward iterator concept.
template <typename ValT, typename NodeT>
class detail::csl_iterator
    : public detail::IteratorFacade<
          csl_iterator<ValT, NodeT>,
          ValT,
          std::forward_iterator_tag> {
 public:
  using value_type = ValT;
  using reference = value_type&;
  using pointer = value_type*;
  using difference_type = ptrdiff_t;

  explicit csl_iterator(NodeT* node = nullptr) : node_(node) { __builtin_trap() /* STUB: not implemented */; }

  template <typename OtherVal, typename OtherNode>
  csl_iterator(
      const csl_iterator<OtherVal, OtherNode>& other,
      typename std::enable_if<
          std::is_convertible<OtherVal*, ValT*>::value>::type* = nullptr)
      : node_(other.node_) { __builtin_trap() /* STUB: not implemented */; }

  size_t nodeSize() const { __builtin_trap() /* STUB: not implemented */; }

  bool good() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  template <class, class>
  friend class csl_iterator;
  friend class detail::
      IteratorFacade<csl_iterator, ValT, std::forward_iterator_tag>;

  void increment() { __builtin_trap() /* STUB: not implemented */; }
  bool equal(const csl_iterator& other) const { __builtin_trap() /* STUB: not implemented */; }
  value_type& dereference() const { __builtin_trap() /* STUB: not implemented */; }

  NodeT* node_;
};

// Skipper interface
template <typename T, typename Comp, typename NodeAlloc, int MAX_HEIGHT>
class ConcurrentSkipList<T, Comp, NodeAlloc, MAX_HEIGHT>::Skipper {
  using NodeType = detail::SkipListNode<T>;
  using SkipListType = ConcurrentSkipList<T, Comp, NodeAlloc, MAX_HEIGHT>;
  using Accessor = typename SkipListType::Accessor;

 public:
  using value_type = T;
  using reference = T&;
  using pointer = T*;
  using difference_type = ptrdiff_t;

  Skipper(std::shared_ptr<SkipListType> skipList)
      : accessor_(std::move(skipList)) { __builtin_trap() /* STUB: not implemented */; }

  Skipper(const Accessor& accessor) : accessor_(accessor) { __builtin_trap() /* STUB: not implemented */; }

  void init() { __builtin_trap() /* STUB: not implemented */; }

  // advance to the next node in the list.
  Skipper& operator++() { __builtin_trap() /* STUB: not implemented */; }

  Accessor& accessor() { __builtin_trap() /* STUB: not implemented */; }
  const Accessor& accessor() const { __builtin_trap() /* STUB: not implemented */; }

  bool good() const { __builtin_trap() /* STUB: not implemented */; }

  int maxLayer() const { __builtin_trap() /* STUB: not implemented */; }

  int curHeight() const { __builtin_trap() /* STUB: not implemented */; }

  const value_type& data() const { __builtin_trap() /* STUB: not implemented */; }

  value_type& operator*() const { __builtin_trap() /* STUB: not implemented */; }

  value_type* operator->() const { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Skip to the position whose data is no less than the parameter.
   * (I.e. the lower_bound).
   *
   * Returns true if the data is found, false otherwise.
   */
  bool to(const value_type& data) { __builtin_trap() /* STUB: not implemented */; }

 private:
  NodeType* head() const { __builtin_trap() /* STUB: not implemented */; }

  Accessor accessor_;
  int headHeight_;
  NodeType *succs_[MAX_HEIGHT], *preds_[MAX_HEIGHT];
  uint8_t hints_[MAX_HEIGHT];
};

} // namespace folly
