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

#include <folly/lang/Bits.h>

#include <glog/logging.h>

namespace folly {

/// SingleWriterFixedHashMap:
///
/// Minimal single-writer fixed hash map implementation that supports:
/// - Copy construction with optional capacity expansion.
/// - Concurrent read-only lookup.
/// - Concurrent read-only iteration.
///
/// Assumes that higher level code:
/// - Checks availability of empty slots before calling insert
/// - Manages expansion and/or cleanup of tombstones
/// - Ensures no concurrent mutations to the copy constructor argument
///
/// Notes on algorithm:
/// - Tombstones are used to mark previously occupied slots.
/// - A slot with a tombstone can only be reused for the same key. The
///   reason for that is to enforce that once a key occupies a slot,
///   that key cannot use any other slot for the lifetime of the
///   map. This is to guarantee that when readers iterate over the map
///   they do not encounter any key more than once.
///
/// Writer-only operations:
/// - insert()
/// - erase()
/// - used()
/// - available()
///
/// This implementation guarantees that a copy from a map with
/// tombstones will have at least one available empty element.
///
template <typename Key, typename Value>
class SingleWriterFixedHashMap {
  static_assert(
      std::atomic<Value>::is_always_lock_free,
      "This implementation depends on having fast atomic "
      "data-race-free loads and stores of Value type.");
  static_assert(
      std::is_trivial<Key>::value,
      "This implementation depends on using a single key instance "
      "for all insert and erase operations. The reason is to allow "
      "readers to read keys data-race-free concurrently with possible "
      "concurrent insert and erase operations on the keys.");

  class Elem;

  enum class State : uint8_t { EMPTY, VALID, TOMBSTONE };

  size_t capacity_;
  size_t used_{0};
  std::atomic<size_t> size_{0};
  std::unique_ptr<Elem[]> elem_;

 public:
  class Iterator;

  explicit SingleWriterFixedHashMap(size_t capacity)
      : capacity_(folly::nextPowTwo(capacity)) { __builtin_trap() /* STUB: not implemented */; }

  explicit SingleWriterFixedHashMap(
      size_t capacity, const SingleWriterFixedHashMap& o)
      : capacity_(folly::nextPowTwo(capacity)) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE Iterator begin() const { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE Iterator end() const { __builtin_trap() /* STUB: not implemented */; }

  size_t capacity() const { __builtin_trap() /* STUB: not implemented */; }

  /* not data-race-free, to be called only by the single writer */
  size_t used() const { __builtin_trap() /* STUB: not implemented */; }

  /* not-data race-free, to be called only by the single writer */
  size_t available() const { __builtin_trap() /* STUB: not implemented */; }

  /* data-race-free, can be called by readers */
  FOLLY_ALWAYS_INLINE size_t size() const { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE bool empty() const { __builtin_trap() /* STUB: not implemented */; }

  bool insert(Key key, Value value) { __builtin_trap() /* STUB: not implemented */; }

  void erase(Iterator& it) { __builtin_trap() /* STUB: not implemented */; }

  bool erase(Key key) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE Iterator find(Key key) const { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE bool contains(Key key) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  FOLLY_ALWAYS_INLINE size_t hash(Key key) const { __builtin_trap() /* STUB: not implemented */; }

  void setSize(size_t size) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE size_t reader_find(Key key) const { __builtin_trap() /* STUB: not implemented */; }

  size_t writer_find(Key key) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE size_t find_internal(Key key) const { __builtin_trap() /* STUB: not implemented */; }

  void erase_internal(Elem& e) { __builtin_trap() /* STUB: not implemented */; }

  /// Elem
  class Elem {
    std::atomic<State> state_;
    Key key_;
    std::atomic<Value> value_;

   public:
    Elem() : state_(State::EMPTY) { __builtin_trap() /* STUB: not implemented */; }

    FOLLY_ALWAYS_INLINE State state() const { __builtin_trap() /* STUB: not implemented */; }

    FOLLY_ALWAYS_INLINE bool valid() const { __builtin_trap() /* STUB: not implemented */; }

    FOLLY_ALWAYS_INLINE Key key() const { __builtin_trap() /* STUB: not implemented */; }

    FOLLY_ALWAYS_INLINE Value value() const { __builtin_trap() /* STUB: not implemented */; }

    void setKey(Key key) { __builtin_trap() /* STUB: not implemented */; }

    void setValue(Value value) { __builtin_trap() /* STUB: not implemented */; }

    void setValid() { __builtin_trap() /* STUB: not implemented */; }

    void erase() { __builtin_trap() /* STUB: not implemented */; }
  }; // Elem

 public:
  /// Iterator
  class Iterator {
    Elem* elem_;
    size_t capacity_;
    size_t index_;

   public:
    FOLLY_ALWAYS_INLINE Key key() const { __builtin_trap() /* STUB: not implemented */; }

    FOLLY_ALWAYS_INLINE Value value() const { __builtin_trap() /* STUB: not implemented */; }

    FOLLY_ALWAYS_INLINE Iterator& operator++() { __builtin_trap() /* STUB: not implemented */; }

    FOLLY_ALWAYS_INLINE bool operator==(const Iterator& o) const { __builtin_trap() /* STUB: not implemented */; }

    FOLLY_ALWAYS_INLINE bool operator!=(const Iterator& o) const { __builtin_trap() /* STUB: not implemented */; }

   private:
    friend class SingleWriterFixedHashMap;

    explicit Iterator(const SingleWriterFixedHashMap& m, size_t i = 0)
        : elem_(i == m.capacity_ ? nullptr : m.elem_.get()),
          capacity_(m.capacity_),
          index_(i) { __builtin_trap() /* STUB: not implemented */; }

    FOLLY_ALWAYS_INLINE void next() { __builtin_trap() /* STUB: not implemented */; }
  }; // Iterator
}; // SingleWriterFixedHashMap

} // namespace folly
