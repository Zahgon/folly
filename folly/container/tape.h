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

#include <folly/Portability.h>
#include <folly/Range.h>
#include <folly/container/Iterator.h>
#include <folly/container/detail/tape_detail.h>
#include <folly/memory/UninitializedMemoryHacks.h>

#include <algorithm>
#include <cassert>
#include <initializer_list>
#include <iterator>
#include <numeric>
#include <string_view>
#include <type_traits>
#include <vector>

#include <ranges>

namespace folly {

/* # Tape
 *
 * A container adapter, that builds a version of `vector<vector>` on top of a
 * random access underlying container.
 *
 * Instead of having a container of containers it's more efficient to have
 * a single container and store where the separators are.
 *
 * [string second string third string]
 *  ^      ^             ^
 *
 * One subrange of internal elements we call a `record`.
 *
 * You can `push` a new `record` or pop one from the back.
 * We also support an `erase` like `std::vector` but `insert` only for one
 * element. (there is no reason for limitation, except it's not implemented).
 *
 * NOTE: for when you don't have the `record` ready, you can use a
 * `record_builder` interface.
 *
 * Existing `records` can be accessed by index.
 * Existing `records` cannot be mutated, except for the last record (see record
 * builder).
 *
 * ## tape<tape>
 *
 * tape<tape> is supported, though not all of the APIs.
 * More apis can be implemented if/when needed.
 * Use `record_builder`.
 *
 * ## PERFORMANCE CHARACTERISTICS (folly/container/test/tape_bench):
 *
 * Reading (cache miss):
 * Container performs much better for access than vector<vector>/vector<string>
 * for cases where the data is out of cache.
 * If the data is in cache, reading is roughly the same.
 *
 * Construction
 * If you know for a fact that all the elements are fitting into SSO buffer,
 * and you always have complete records (not building) then `tape` does not help
 * you, or can even be a slight regression.
 *
 * Otherwise tape can give you good speedups, especially if you need to
 * `push_back` on individual records.
 *
 * Potential future perf improvements.
 * * it is possible to do a tape with one allocation for both metadata and
 *   data (in special cases).
 * * when converting indexes to pointers, compiler has to shift.
 *   For contigious containers we can store offsets in bytes.
 *
 * ## Exception safety
 * We provide only basic exception safety: the object is destructible or
 * assignable.
 * `std::bad_alloc` is assumed to never happen (a function that uses malloc can
 * be marked noexcept).
 *
 * ## NAME TAPE
 *
 * Name tape is taken from a lecture by Alexander Stepanov but we are not 100%
 * sure if this is the container he had in mind.
 */
template <std::ranges::random_access_range Container>
class tape;

// string_tape - a common usecase.
using string_tape = tape<std::vector<char>>;

template <std::ranges::random_access_range Container>
class tape {
  using ref_traits = detail::tape_reference_traits<Container>;

 public:
  using container_type = Container;

  using const_reference = typename ref_traits::reference;
  using reference = const_reference;

  // value_type for tape does not make much sense.
  // The best we found is to make reference type to be value type.
  // This does not quite make sense but works well enough.
  using value_type = const_reference;
  using scalar_value_type = detail::maybe_range_value_t<container_type>;

  using size_type = typename Container::size_type;
  using difference_type = typename Container::difference_type;

  using iterator = folly::index_iterator<const tape>;
  using const_iterator = iterator;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

  // concepts (defined as statics because no local concepts) ------

  template <typename I>
  static constexpr bool iterator_of_scalars =
      std::is_convertible_v<iterator_value_type_t<I>, scalar_value_type>;

  template <typename I>
  static constexpr bool range_of_scalars =
      iterator_of_scalars<detail::maybe_range_const_iterator_t<I>>;

  template <typename I>
  static constexpr bool iterator_of_records =
      range_of_scalars<iterator_value_type_t<I>>;

  template <typename I>
  static constexpr bool range_of_records =
      iterator_of_records<detail::maybe_range_const_iterator_t<I>>;

  // rule of 5
  tape(const tape&) = default;
  tape& operator=(const tape&) = default;
  ~tape() = default;
  tape(tape&&) noexcept;
  tape& operator=(tape&&) noexcept;

  // constructors -----
  tape() noexcept = default;

  template <typename I, std::sentinel_for<I> S>
  explicit tape(I f, S l)
    requires iterator_of_records<I>
  { __builtin_trap() /* STUB: not implemented */; }

  template <typename R>
    requires(
        !std::is_same_v<std::remove_cvref_t<R>, tape> &&
        (std::is_convertible_v<R, const_reference> || // const char*
         range_of_records<R>))
  explicit tape(std::initializer_list<R> il) { __builtin_trap() /* STUB: not implemented */; }

  // access ------

  [[nodiscard]] const_reference operator[](size_type i) const noexcept { __builtin_trap() /* STUB: not implemented */; }

  [[nodiscard]] const_reference at(size_type i) const { __builtin_trap() /* STUB: not implemented */; }

  [[nodiscard]] bool empty() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  [[nodiscard]] size_type size() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  [[nodiscard]] size_type size_flat() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  [[nodiscard]] const_reference front() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  [[nodiscard]] const_reference back() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  // iterators ----

  [[nodiscard]] const_iterator begin() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  [[nodiscard]] const_iterator cbegin() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  [[nodiscard]] const_iterator end() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  [[nodiscard]] const_iterator cend() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  [[nodiscard]] auto rbegin() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  [[nodiscard]] auto crbegin() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  [[nodiscard]] auto rend() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  [[nodiscard]] auto crend() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  // push / emplace_back --------

  template <typename I, std::sentinel_for<I> S>
  void push_back(I f, S l)
    requires iterator_of_scalars<I>
  { __builtin_trap() /* STUB: not implemented */; }

  template <typename R>
  void push_back(R&& r)
    requires(
        range_of_scalars<R> &&
        !std::is_convertible_v<R, const_reference>) // handle \0 separately
  { __builtin_trap() /* STUB: not implemented */; }

  void push_back(const_reference r) { __builtin_trap() /* STUB: not implemented */; }

  void push_back(std::initializer_list<scalar_value_type> r) { __builtin_trap() /* STUB: not implemented */; }

  void emplace_back() { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Args>
  void emplace_back(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  // push_back_unsafe --------
  // like push_back but requires you to have enough capacity for added range.
  // happened to give a 2x performance improvements on certain benchmarks.

  // requires to have enough capacity
  template <typename I, std::sentinel_for<I> S>
  void push_back_unsafe(I f, S l)
    requires iterator_of_scalars<I>
  { __builtin_trap() /* STUB: not implemented */; }

  template <typename R>
  void push_back_unsafe(R&& r)
    requires(
        range_of_scalars<R> &&
        !std::is_convertible_v<R, const_reference>) // handle \0 separately
  { __builtin_trap() /* STUB: not implemented */; }

  void push_back_unsafe(const_reference r) { __builtin_trap() /* STUB: not implemented */; }

  // record builder (constructing last record) -------

  class record_builder;

  // get a record builder.
  // new_record_builder starts a builder for a new record.
  // last_record_builder allows you to append/mutate the last record.
  [[nodiscard]] record_builder new_record_builder();
  [[nodiscard]] record_builder last_record_builder();

  // insert one record ----------

  template <typename I, std::sentinel_for<I> S>
  iterator insert(const_iterator pos, I f, S l)
    requires iterator_of_scalars<I>;

  template <typename R>
  iterator insert(const_iterator pos, R&& r)
    requires(range_of_scalars<R> && !std::is_convertible_v<R, const_reference>)
  { __builtin_trap() /* STUB: not implemented */; }

  iterator insert(
      const_iterator pos, std::initializer_list<scalar_value_type> r) { __builtin_trap() /* STUB: not implemented */; }

  iterator insert(const_iterator pos, const_reference r) { __builtin_trap() /* STUB: not implemented */; }

  // capacity ------
  void reserve(size_type records, size_type elements) { __builtin_trap() /* STUB: not implemented */; }

  // assumes that 1 element per record. This is likely to help a bit.
  void reserve(size_type records) { __builtin_trap() /* STUB: not implemented */; }

  void shrink_to_fit() { __builtin_trap() /* STUB: not implemented */; }

  // resize/clear -------

  // same args as for push_back/emplace back are accepted
  template <typename... Args>
  void resize(size_type new_size, const Args&... args);

  void clear() noexcept { __builtin_trap() /* STUB: not implemented */; }

  // erase -------

  void pop_back() noexcept { __builtin_trap() /* STUB: not implemented */; }

  // note: same behaviour as for std::vector, erasing end() is UB
  iterator erase(const_iterator pos) { __builtin_trap() /* STUB: not implemented */; }

  iterator erase(const_iterator f, const_iterator l);

  // ordering --------

  friend bool operator==(const tape& x, const tape& y) { __builtin_trap() /* STUB: not implemented */; }

  friend bool operator!=(const tape& x, const tape& y) { __builtin_trap() /* STUB: not implemented */; }

  friend bool operator<(const tape& x, const tape& y) { __builtin_trap() /* STUB: not implemented */; }

  friend bool operator>(const tape& x, const tape& y) { __builtin_trap() /* STUB: not implemented */; }
  friend bool operator<=(const tape& x, const tape& y) { __builtin_trap() /* STUB: not implemented */; }
  friend bool operator>=(const tape& x, const tape& y) { __builtin_trap() /* STUB: not implemented */; }

  folly::Range<const difference_type*> markers() const { __builtin_trap() /* STUB: not implemented */; }
  reference scalars() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  template <typename I, typename S>
  void range_constructor(I f, S l);

  // NOTE: using container difference_type might be too much here but,
  // on the other hand, there should be reasonably few items on the tape and
  // this makes interface simpler.
  std::vector<difference_type> markers_ = {0};
  container_type data_;
};

// Provides a way to construct a last record similar
// to how you would `std::vector`.
// Typical workflow is you `push_back` a bunch of individual elements and then
// `commit()`.
template <std::ranges::random_access_range Container>
class tape<Container>::record_builder {
 public:
  record_builder(const record_builder&) = delete;
  record_builder(record_builder&&) = delete;
  record_builder& operator=(const record_builder&) = delete;
  record_builder& operator=(record_builder&&) = delete;

  using iterator = typename container_type::iterator;
  using const_iterator = typename container_type::const_iterator;
  using reference = typename std::iterator_traits<iterator>::reference;
  using const_reference =
      typename std::iterator_traits<const_iterator>::reference;
  using size_type = typename container_type::size_type;
  using difference_type =
      typename std::iterator_traits<iterator>::difference_type;

  // mutators ---

  void push_back(scalar_value_type x) { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Args>
  reference emplace_back(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  // constructed record is added to the tape.
  void commit() { __builtin_trap() /* STUB: not implemented */; }

  // discards elements of the constructed record. (automatic on destruction)
  void abort() { __builtin_trap() /* STUB: not implemented */; }

  // iterators -----

  [[nodiscard]] iterator begin() noexcept { __builtin_trap() /* STUB: not implemented */; }
  [[nodiscard]] const_iterator begin() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  [[nodiscard]] const_iterator cbegin() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  [[nodiscard]] iterator end() noexcept { __builtin_trap() /* STUB: not implemented */; }
  [[nodiscard]] const_iterator end() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  [[nodiscard]] const_iterator cend() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  // sometimes functions (like fmt) optimize for vector back inserter.
  // so better expose that.
  [[nodiscard]] auto back_inserter() noexcept { __builtin_trap() /* STUB: not implemented */; }

  // access ---

  [[nodiscard]] bool empty() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  [[nodiscard]] size_type size() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  [[nodiscard]] reference operator[](size_type i) noexcept { __builtin_trap() /* STUB: not implemented */; }

  [[nodiscard]] const_reference operator[](size_type i) const noexcept { __builtin_trap() /* STUB: not implemented */; }

  [[nodiscard]] reference at(size_type i) { __builtin_trap() /* STUB: not implemented */; }

  [[nodiscard]] const_reference at(size_type i) const { __builtin_trap() /* STUB: not implemented */; }

  [[nodiscard]] reference back() { __builtin_trap() /* STUB: not implemented */; }
  [[nodiscard]] const_reference back() const { __builtin_trap() /* STUB: not implemented */; }

  ~record_builder() noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  friend class tape;

  explicit record_builder(tape& self) : self_(&self) { __builtin_trap() /* STUB: not implemented */; }

  tape* self_;
};

template <std::ranges::random_access_range Container>
auto tape<Container>::new_record_builder() -> record_builder { __builtin_trap() /* STUB: not implemented */; }

template <std::ranges::random_access_range Container>
auto tape<Container>::last_record_builder() -> record_builder { __builtin_trap() /* STUB: not implemented */; }

// tape methods -----

template <std::ranges::random_access_range Container>
tape<Container>::tape(tape&& x) noexcept
    : markers_(std::move(x.markers_)), data_(std::move(x.data_)) { __builtin_trap() /* STUB: not implemented */; }

template <std::ranges::random_access_range Container>
tape<Container>& tape<Container>::operator=(tape&& x) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <std::ranges::random_access_range Container>
template <typename I, typename S>
void tape<Container>::range_constructor(I f, S l) { __builtin_trap() /* STUB: not implemented */; }

template <std::ranges::random_access_range Container>
template <typename... Args>
void tape<Container>::resize(size_type new_size, const Args&... args) { __builtin_trap() /* STUB: not implemented */; }

template <std::ranges::random_access_range Container>
template <typename I, std::sentinel_for<I> S>
auto tape<Container>::insert(const_iterator pos, I f, S l) -> iterator
  requires iterator_of_scalars<I>
{ __builtin_trap() /* STUB: not implemented */; }

template <std::ranges::random_access_range Container>
auto tape<Container>::erase(const_iterator f, const_iterator l) -> iterator { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
