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

#include <cstddef>
#include <iterator>
#include <type_traits>

/*
 * This contains stripped-down workalikes of some Boost classes:
 *
 *   iterator_adaptor
 *   iterator_facade
 *
 * Rationale: the boost headers providing those classes are surprisingly large.
 * The bloat comes from the headers themselves, but more so, their transitive
 * includes.
 *
 * These implementations are simple and minimal.  They may be missing features
 * provided by the Boost classes mentioned above.  Also at this time they only
 * support forward-iterators.  They provide just enough for the few uses within
 * Folly libs; more features will be slapped in here if and when they're needed.
 *
 * These classes may possibly add features as well.  Care is taken not to
 * change functionality where it's expected to be the same (e.g. `dereference`
 * will do the same thing).
 *
 * These are currently only intended for use within Folly, hence their living
 * under detail.  Use outside Folly is not recommended.
 *
 * To see how to use these classes, find the instances where this is used within
 * Folly libs.  Common use cases can also be found in `IteratorsTest.cpp`.
 */

namespace folly {
namespace detail {

/**
 * Currently this only supports forward and bidirectional iteration.  The
 * derived class must must have definitions for these methods:
 *
 *   void increment();
 *   void decrement(); // optional, to be used with bidirectional
 *   reference dereference() const;
 *   bool equal([appropriate iterator type] const& rhs) const;
 *
 * These names are consistent with those used by the Boost iterator
 * facade / adaptor classes to ease migration classes in this file.
 *
 * Template parameters:
 * D: the deriving class (CRTP)
 * V: value type
 * Tag: the iterator category, one of:
 *   std::forward_iterator_tag
 *   std::bidirectional_iterator_tag
 */
template <class D, class V, class Tag>
class IteratorFacade {
 public:
  using value_type = V;
  using reference = value_type&;
  using pointer = value_type*;
  using difference_type = std::ptrdiff_t;
  using iterator_category = Tag;

  friend bool operator==(D const& lhs, D const& rhs) { __builtin_trap() /* STUB: not implemented */; }

  friend bool operator!=(D const& lhs, D const& rhs) { __builtin_trap() /* STUB: not implemented */; }

  V& operator*() const { __builtin_trap() /* STUB: not implemented */; }

  V* operator->() const { __builtin_trap() /* STUB: not implemented */; }

  D& operator++() { __builtin_trap() /* STUB: not implemented */; }

  D operator++(int) { __builtin_trap() /* STUB: not implemented */; }

  D& operator--() { __builtin_trap() /* STUB: not implemented */; }

  D operator--(int) { __builtin_trap() /* STUB: not implemented */; }

 private:
  D& asDerived() { __builtin_trap() /* STUB: not implemented */; }

  D const& asDerivedConst() const { __builtin_trap() /* STUB: not implemented */; }

  static bool equal(D const& lhs, D const& rhs) { __builtin_trap() /* STUB: not implemented */; }
};

/**
 * Wrap one iterator while providing an interator interface with e.g. a
 * different value_type.
 *
 * Template parameters:
 * D: the deriving class (CRTP)
 * I: the wrapper iterator type
 * V: value type
 */
template <class D, class I, class V, class Tag>
class IteratorAdaptor : public IteratorFacade<D, V, Tag> {
 public:
  using Super = IteratorFacade<D, V, Tag>;
  using value_type = typename Super::value_type;
  using iterator_category = typename Super::iterator_category;
  using reference = typename Super::reference;
  using pointer = typename Super::pointer;
  using difference_type = typename Super::difference_type;

  IteratorAdaptor() = default;
  explicit IteratorAdaptor(I base) : base_(std::move(base)) { __builtin_trap() /* STUB: not implemented */; }

  void increment() { __builtin_trap() /* STUB: not implemented */; }

  void decrement() { __builtin_trap() /* STUB: not implemented */; }

  V& dereference() const { __builtin_trap() /* STUB: not implemented */; }

  bool equal(D const& rhs) const { __builtin_trap() /* STUB: not implemented */; }

  I const& base() const { __builtin_trap() /* STUB: not implemented */; }
  I& base() { __builtin_trap() /* STUB: not implemented */; }

 private:
  I base_;
};

} // namespace detail
} // namespace folly
