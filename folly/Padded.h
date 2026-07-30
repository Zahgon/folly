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
#include <cassert>
#include <cstdint>
#include <cstring>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>

#include <boost/iterator/iterator_adaptor.hpp>

#include <folly/Portability.h>
#include <folly/Traits.h>
#include <folly/functional/Invoke.h>
#include <folly/portability/SysTypes.h>

/**
 * Code that aids in storing data aligned on block (possibly cache-line)
 * boundaries, perhaps with padding.
 *
 * Class Node represents one block.  Given an iterator to a container of
 * Node, class Iterator encapsulates an iterator to the underlying elements.
 * Adaptor converts a sequence of Node into a sequence of underlying elements
 * (not fully compatible with STL container requirements, see comments
 * near the Node class declaration).
 */

namespace folly {
namespace padded {

/**
 * A Node is a fixed-size container of as many objects of type T as would
 * fit in a region of memory of size NS.  The last NS % sizeof(T)
 * bytes are ignored and uninitialized.
 *
 * Node only works for trivial types, which is usually not a concern.  This
 * is intentional: Node itself is trivial, which means that it can be
 * serialized / deserialized using a simple memcpy.
 */
template <class T, size_t NS>
class Node {
  static_assert(
      std::is_trivial_v<T> && sizeof(T) <= NS && NS % alignof(T) == 0);

 public:
  using value_type = T;
  static constexpr size_t kNodeSize = NS;
  static constexpr size_t kElementCount = NS / sizeof(T);
  static constexpr size_t kPaddingBytes = NS % sizeof(T);

  T* data() { __builtin_trap() /* STUB: not implemented */; }
  const T* data() const { __builtin_trap() /* STUB: not implemented */; }

  bool operator==(const Node& other) const { __builtin_trap() /* STUB: not implemented */; }
  bool operator!=(const Node& other) const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Return the number of nodes needed to represent n values.  Rounds up.
   */
  static constexpr size_t nodeCount(size_t n) { return {}; }

  /**
   * Return the total byte size needed to represent n values, rounded up
   * to the nearest full node.
   */
  static constexpr size_t paddedByteSize(size_t n) { return {}; }

  /**
   * Return the number of bytes used for padding n values.
   * Note that, even if n is a multiple of kElementCount, this may
   * return non-zero if kPaddingBytes != 0, as the padding at the end of
   * the last node is not included in the result.
   */
  static constexpr size_t paddingBytes(size_t n) { return {}; }

  /**
   * Return the minimum byte size needed to represent n values.
   * Does not round up.  Even if n is a multiple of kElementCount, this
   * may be different from paddedByteSize() if kPaddingBytes != 0, as
   * the padding at the end of the last node is not included in the result.
   * Note that the calculation below works for n=0 correctly (returns 0).
   */
  static constexpr size_t unpaddedByteSize(size_t n) { return {}; }

 private:
  union Storage {
    unsigned char bytes[NS];
    T data[kElementCount];
  } storage_;
};

template <class Iter>
class Iterator;

namespace detail {

FOLLY_CREATE_MEMBER_INVOKER(emplace_back, emplace_back);

// Helper class template to define a base class for Iterator (below) and save
// typing.
template <
    template <class> class Class,
    class Iter,
    class Traits = std::iterator_traits<Iter>,
    class Ref = typename Traits::reference,
    class Val = typename Traits::value_type::value_type>
using IteratorBase = boost::iterator_adaptor<
    Class<Iter>, // CRTC
    Iter, // Base iterator type
    Val, // Value type
    boost::use_default, // Category or traversal
    like_t<Ref, Val>>; // Reference type

} // namespace detail

/**
 * Wrapper around iterators to Node to return iterators to the underlying
 * node elements.
 */
template <class Iter>
class Iterator : public detail::IteratorBase<Iterator, Iter> {
  using Super = detail::IteratorBase<Iterator, Iter>;

 public:
  using Node = typename std::iterator_traits<Iter>::value_type;

  Iterator() : pos_(0) { __builtin_trap() /* STUB: not implemented */; }

  explicit Iterator(Iter base) : Super(base), pos_(0) { __builtin_trap() /* STUB: not implemented */; }

  // Return the current node and the position inside the node
  const Node& node() const { __builtin_trap() /* STUB: not implemented */; }
  size_t pos() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  typename Super::reference dereference() const { __builtin_trap() /* STUB: not implemented */; }

  bool equal(const Iterator& other) const { __builtin_trap() /* STUB: not implemented */; }

  void advance(typename Super::difference_type n) { __builtin_trap() /* STUB: not implemented */; }

  void increment() { __builtin_trap() /* STUB: not implemented */; }

  void decrement() { __builtin_trap() /* STUB: not implemented */; }

  typename Super::difference_type distance_to(const Iterator& other) const { __builtin_trap() /* STUB: not implemented */; }

  friend class boost::iterator_core_access;
  ssize_t pos_; // signed for easier advance() implementation
};

/**
 * Given a container to Node, return iterators to the first element in
 * the first Node / one past the last element in the last Node.
 * Note that the last node is assumed to be full; if that's not the case,
 * subtract from end() as appropriate.
 */

template <class Container>
Iterator<typename Container::const_iterator> cbegin(const Container& c) { __builtin_trap() /* STUB: not implemented */; }

template <class Container>
Iterator<typename Container::const_iterator> cend(const Container& c) { __builtin_trap() /* STUB: not implemented */; }

template <class Container>
Iterator<typename Container::const_iterator> begin(const Container& c) { __builtin_trap() /* STUB: not implemented */; }

template <class Container>
Iterator<typename Container::const_iterator> end(const Container& c) { __builtin_trap() /* STUB: not implemented */; }

template <class Container>
Iterator<typename Container::iterator> begin(Container& c) { __builtin_trap() /* STUB: not implemented */; }

template <class Container>
Iterator<typename Container::iterator> end(Container& c) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Adaptor around a STL sequence container.
 *
 * Converts a sequence of Node into a sequence of its underlying elements
 * (with enough functionality to make it useful, although it's not fully
 * compatible with the STL container requirements, see below).
 *
 * Provides iterators (of the same category as those of the underlying
 * container), size(), front(), back(), push_back(), pop_back(), and const /
 * non-const versions of operator[] (if the underlying container supports
 * them).  Does not provide push_front() / pop_front() or arbitrary insert /
 * emplace / erase.  Also provides reserve() / capacity() if supported by the
 * underlying container.
 *
 * Yes, it's called Adaptor, not Adapter, as that's the name used by the STL
 * and by boost.  Deal with it.
 *
 * Internally, we hold a container of Node and the number of elements in
 * the last block.  We don't keep empty blocks, so the number of elements in
 * the last block is always between 1 and Node::kElementCount (inclusive).
 * (this is true if the container is empty as well to make push_back() simpler,
 * see the implementation of the size() method for details).
 */
template <class Container>
class Adaptor {
 public:
  using Node = typename Container::value_type;
  using value_type = typename Node::value_type;
  using reference = value_type&;
  using const_reference = const value_type&;
  using iterator = Iterator<typename Container::iterator>;
  using const_iterator = Iterator<typename Container::const_iterator>;
  using difference_type = typename const_iterator::difference_type;
  using size_type = typename Container::size_type;

  static constexpr size_t kElementsPerNode = Node::kElementCount;
  // Constructors
  Adaptor() : lastCount_(Node::kElementCount) { __builtin_trap() /* STUB: not implemented */; }
  explicit Adaptor(Container c, size_t lastCount = Node::kElementCount)
      : c_(std::move(c)), lastCount_(lastCount) { __builtin_trap() /* STUB: not implemented */; }
  explicit Adaptor(size_t n, const value_type& value = value_type())
      : c_(Node::nodeCount(n), fullNode(value)) { __builtin_trap() /* STUB: not implemented */; }

  Adaptor(const Adaptor&) = default;
  Adaptor& operator=(const Adaptor&) = default;
  Adaptor(Adaptor&& other) noexcept
      : c_(std::move(other.c_)), lastCount_(other.lastCount_) { __builtin_trap() /* STUB: not implemented */; }
  Adaptor& operator=(Adaptor&& other) { __builtin_trap() /* STUB: not implemented */; }

  // Iterators
  const_iterator cbegin() const { __builtin_trap() /* STUB: not implemented */; }
  const_iterator cend() const { __builtin_trap() /* STUB: not implemented */; }
  const_iterator begin() const { __builtin_trap() /* STUB: not implemented */; }
  const_iterator end() const { __builtin_trap() /* STUB: not implemented */; }
  iterator begin() { __builtin_trap() /* STUB: not implemented */; }
  iterator end() { __builtin_trap() /* STUB: not implemented */; }
  void swap(Adaptor& other) { __builtin_trap() /* STUB: not implemented */; }
  bool empty() const { __builtin_trap() /* STUB: not implemented */; }
  size_type size() const { __builtin_trap() /* STUB: not implemented */; }
  size_type max_size() const { __builtin_trap() /* STUB: not implemented */; }

  const value_type& front() const { __builtin_trap() /* STUB: not implemented */; }
  value_type& front() { __builtin_trap() /* STUB: not implemented */; }

  const value_type& back() const { __builtin_trap() /* STUB: not implemented */; }
  value_type& back() { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Args>
  void emplace_back(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  void push_back(value_type x) { __builtin_trap() /* STUB: not implemented */; }

  void pop_back() { __builtin_trap() /* STUB: not implemented */; }

  void clear() { __builtin_trap() /* STUB: not implemented */; }

  void reserve(size_type n) { __builtin_trap() /* STUB: not implemented */; }

  size_type capacity() const { __builtin_trap() /* STUB: not implemented */; }

  const value_type& operator[](size_type idx) const { __builtin_trap() /* STUB: not implemented */; }
  value_type& operator[](size_type idx) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Return the underlying container and number of elements in the last block,
   * and clear *this.  Useful when you want to process the data as Nodes
   * (again) and want to avoid copies.
   */
  std::pair<Container, size_t> move() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Return a const reference to the underlying container and the current
   * number of elements in the last block.
   */
  std::pair<const Container&, size_t> peek() const { __builtin_trap() /* STUB: not implemented */; }

  void padToFullNode(const value_type& padValue) { __builtin_trap() /* STUB: not implemented */; }

 private:
  value_type* allocate_back() { __builtin_trap() /* STUB: not implemented */; }

  static Node fullNode(const value_type& value) { __builtin_trap() /* STUB: not implemented */; }
  Container c_; // container of Nodes
  size_t lastCount_; // number of elements in last Node
};

} // namespace padded
} // namespace folly
