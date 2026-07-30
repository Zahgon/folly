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

#include <cassert>
#include <cstdarg>
#include <cstdint>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <type_traits>

#include <folly/Likely.h>
#include <folly/Memory.h>
#include <folly/Portability.h>
#include <folly/Range.h>
#include <folly/container/span.h>
#include <folly/io/IOBuf.h>
#include <folly/io/IOBufQueue.h>
#include <folly/lang/Bits.h>
#include <folly/lang/Exception.h>

/**
 * IOBuf Cursors provide fast iteration over IOBuf chains.
 *
 * - Cursor          - Read-only access
 * - RWPrivateCursor - Read-write access, assumes private access to IOBuf chain
 * - RWUnshareCursor - Read-write access, calls unshare on write (COW)
 * - Appender        - Write access, assumes private access to IOBuf chain
 *
 * Note that RW cursors write in the preallocated part of buffers (that is,
 * between the buffer's data() and tail()), while Appenders append to the end
 * of the buffer (between the buffer's tail() and bufferEnd()).  Appenders
 * automatically adjust the buffer pointers, so you may only use one
 * Appender with a buffer chain; for this reason, Appenders assume private
 * access to the buffer (you need to call unshare() yourself if necessary).
 *
 * @file Cursor.h
 */

namespace folly {
namespace io {

class Cursor;
class ThinCursor;

// This is very useful in development, but the size perturbation is currently
// causing some previously undetected bugs in unrelated projects to manifest in
// CI-breaking ways.
// TODO(davidgoldblatt): Fix this.
#define FOLLY_IO_CURSOR_BORROW_CHECKING 0
#if FOLLY_IO_CURSOR_BORROW_CHECKING
#define FOLLY_IO_CURSOR_BORROW_DCHECK DCHECK
#else
#define FOLLY_IO_CURSOR_BORROW_DCHECK(ignored)
#endif

template <class Derived, class BufType>
class CursorBase {
  // Make all the templated classes friends for copy constructor.
  template <class D, typename B>
  friend class CursorBase;

 protected:
  /**
   * Construct a cursor wrapping an IOBuf.
   */
  explicit CursorBase(BufType* buf) noexcept : crtBuf_(buf), buffer_(buf) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Constuct a bounded cursor wrapping an IOBuf.
   *
   * @param len An upper bound on the number of bytes available to this cursor.
   */
  CursorBase(BufType* buf, size_t len) noexcept : crtBuf_(buf), buffer_(buf) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Copy constructor.
   *
   * This also allows constructing a CursorBase from other derived types.
   * For instance, this allows constructing a Cursor from an RWPrivateCursor.
   */
  template <class OtherDerived, class OtherBuf>
  explicit CursorBase(const CursorBase<OtherDerived, OtherBuf>& cursor) noexcept
      : crtBuf_(cursor.crtBuf_),
        buffer_(cursor.buffer_),
        crtBegin_(cursor.crtBegin_),
        crtEnd_(cursor.crtEnd_),
        crtPos_(cursor.crtPos_),
        absolutePos_(cursor.absolutePos_),
        remainingLen_(cursor.remainingLen_) { __builtin_trap() /* STUB: not implemented */; }

  template <class OtherDerived, class OtherBuf>
  explicit CursorBase(
      const CursorBase<OtherDerived, OtherBuf>& cursor, size_t len)
      : crtBuf_(cursor.crtBuf_),
        buffer_(cursor.buffer_),
        crtBegin_(cursor.crtBegin_),
        crtEnd_(cursor.crtEnd_),
        crtPos_(cursor.crtPos_),
        absolutePos_(cursor.absolutePos_) { __builtin_trap() /* STUB: not implemented */; }

 public:
  /**
   * Reset cursor to point to a new buffer.
   *
   * @methodset Modifiers
   */
  void reset(BufType* buf) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get the Cursor position relative to the IOBuf chain's currentBuffer().
   *
   * @methodset Advanced
   */
  size_t getPositionInCurrentBuffer() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get the current Cursor position relative to the head of IOBuf chain.
   *
   * @methodset Capacity
   */
  size_t getCurrentPosition() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get the data at the current cursor position.
   *
   * @methodset Accessors
   */
  const uint8_t* data() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get the buffer in the IOBuf chain this Cursor currently points into.
   *
   * @methodset Advanced
   */
  const folly::IOBuf* currentBuffer() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Return the remaining space available in the current IOBuf.
   *
   * @methodset Capacity
   *
   * May return 0 if the cursor is at the end of an IOBuf.  Use peekBytes()
   * instead if you want to avoid this.  peekBytes() will advance to the next
   * non-empty IOBuf (up to the end of the chain) if the cursor is currently
   * pointing at the end of a buffer.
   */
  size_t length() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Return the space available until the end of the entire IOBuf chain.
   *
   * @methodset Capacity
   *
   * For bounded Cursors, return the available space until the boundary.
   */
  size_t totalLength() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Return true if the cursor could advance the specified number of bytes
   * from its current position.
   *
   * @methodset Capacity
   *
   * This is useful for applications that want to do checked reads instead of
   * catching exceptions and is more efficient than using totalLength as it
   * walks the minimal set of buffers in the chain to determine the result.
   */
  bool canAdvance(size_t amount) const noexcept { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Return true if the cursor is at the end of the entire IOBuf chain.
   *
   * @methodset Capacity
   */
  bool isAtEnd() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Advances the cursor to the end of the entire IOBuf chain.
   *
   * @methodset Modifiers
   */
  void advanceToEnd() { __builtin_trap() /* STUB: not implemented */; }

  /// Advance the cursor
  ///
  /// @methodset Modifiers
  Derived& operator+=(size_t offset) { __builtin_trap() /* STUB: not implemented */; }
  /// Get a new cursor, advanced by offset from this cursor.
  ///
  /// @methodset Modifiers
  Derived operator+(size_t offset) const { __builtin_trap() /* STUB: not implemented */; }

  /// Retreat the cursor
  ///
  /// @methodset Modifiers
  Derived& operator-=(size_t offset) { __builtin_trap() /* STUB: not implemented */; }
  /// Get a new cursor, retreated by offset from this cursor.
  ///
  /// @methodset Modifiers
  Derived operator-(size_t offset) const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Compare cursors for equality/inequality.
   *
   * @methodset Comparison
   *
   * Two cursors are equal if they are pointing to the same location in the
   * same IOBuf chain.
   */
  bool operator==(const CursorBase& other) const { __builtin_trap() /* STUB: not implemented */; }

  /// @copydoc operator==
  bool operator!=(const CursorBase& other) const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Attempt to read from the cursor.
   *
   * @methodset Consumers
   *
   * @param[out] val  Store the read value in this location.
   * @return True iff successful; If there are not enough bytes left in the
   * cursor, return false.
   * @note val might be modified even if tryRead returns false.
   */
  template <class T>
  typename std::enable_if<std::is_arithmetic<T>::value, bool>::type tryRead(
      T& val) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Attempt to read a Big-Endian integral from the cursor.
   *
   * @methodset Consumers
   *
   * @see tryRead
   */
  template <class T>
  bool tryReadBE(T& val) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Attempt to read a Little-Endian integral from the cursor.
   *
   * @methodset Consumers
   *
   * @see tryRead
   */
  template <class T>
  bool tryReadLE(T& val) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Read a value from the cursor.
   *
   * @methodset Consumers
   *
   * This function only works with types that are bit-copyable: it calls memcpy
   * to reinterpret bits from the IOBuf as T.
   *
   * @throws out_of_range if there aren't enough bytes left in the cursor.
   */
  template <class T>
  T read() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Read a Big-Endian integral from the cursor.
   *
   * @methodset Consumers
   *
   * @see read
   */
  template <class T>
  T readBE() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Read a Little-Endian integral from the cursor.
   *
   * @methodset Consumers
   *
   * @see read
   */
  template <class T>
  T readLE() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Read a fixed-length string.
   *
   * @methodset Consumers
   *
   * The std::string-based APIs should probably be avoided unless you
   * ultimately want the data to live in an std::string. You're better off
   * using the pull() APIs to copy into a raw buffer otherwise.
   */
  std::string readFixedString(size_t len) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Read a string of bytes until the given terminator character is seen.
   *
   * @methodset Consumers
   *
   * Raises an std::length_error if maxLength bytes have been processed
   * before the terminator is seen.
   *
   * See comments in readFixedString() about when it's appropriate to use this
   * vs. using pull().
   */
  std::string readTerminatedString(
      char termChar = '\0',
      size_t maxLength = std::numeric_limits<size_t>::max());

  /**
   * @overloadbrief Read bytes until the specified predicate returns true.
   *
   * @methodset Consumers
   *
   * The predicate will be called on each byte in turn, until it returns false
   * or until the end of the IOBuf chain is reached.
   *
   * Returns the result as a string.
   */
  template <typename Predicate>
  std::string readWhile(const Predicate& predicate);

  /**
   * This is a more generic version of readWhile(). It takes an arbitrary Output
   * object, and calls Output::append() with each chunk of matching data.
   */
  template <typename Predicate, typename Output>
  void readWhile(const Predicate& predicate, Output& out);

  /**
   * Skip bytes until the specified predicate returns true.
   *
   * @methodset Consumers
   *
   * The predicate will be called on each byte in turn, until it returns false
   * or until the end of the IOBuf chain is reached.
   */
  template <typename Predicate>
  void skipWhile(const Predicate& predicate);

  /**
   * Advance the cursor by at most len bytes.
   *
   * @methodset Modifiers
   */
  size_t skipAtMost(size_t len) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Advance the cursor by len bytes.
   *
   * @methodset Modifiers
   *
   * @throws out_of_range if there aren't enough bytes left in the cursor.
   */
  void skip(size_t len) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Skip bytes in the current IOBuf without advancing to the next one.
   *
   * @methodset Modifiers
   *
   * @pre length() >= len
   */
  void skipNoAdvance(size_t len) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Retreat the cursor by at most len bytes.
   *
   * @methodset Modifiers
   */
  size_t retreatAtMost(size_t len) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Retreat the cursor by at most len bytes.
   *
   * @methodset Modifiers
   *
   * @throws out_of_range if the cursor doesn't have enough bytes to retreat.
   */
  void retreat(size_t len) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Copies at most len bytes from the cursor.
   *
   * @methodset Consumers
   *
   * The cursor will advance by the number of bytes read.
   *
   * @param[out] buf The buffer into which the bytes are copied.
   * @returns The number of bytes copied.
   */
  size_t pullAtMost(void* buf, size_t len) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Copies len bytes from the cursor.
   *
   * @methodset Consumers
   *
   * The cursor will advance by len.
   *
   * @param[out] buf The buffer into which the bytes are copied.
   * @throw out_of_range if there aren't enough bytes in the cursor.
   */
  void pull(void* buf, size_t len) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Return the available data in the current IOBuf.
   *
   * @methodset Accessors
   *
   * Unlike data(), peekBytes() will advance to the next IOBuf while length()==0
   * (though it can still return an empty range if there are no bytes left to
   * read in the whole IOBuf chain).
   *
   * If you want to gather more data from the chain into a contiguous region
   * (for hopefully zero-copy access), use gather() before peekBytes().
   */
  ByteRange peekBytes() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Alternate version of peekBytes() that returns a std::span
   * instead of a ByteRage.
   *
   * @methodset Accessors
   */
  span<uint8_t const> peek() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Clone len bytes from this cursor into an IOBuf.
   *
   * @methodset Accessors
   *
   * @param[out] buf The IOBuf into which to place the cloned data.
   * @throws out_of_range if there aren't enough bytes in this cursor.
   */
  void clone(std::unique_ptr<folly::IOBuf>& buf, size_t len) { __builtin_trap() /* STUB: not implemented */; }

  void clone(folly::IOBuf& buf, size_t len) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Clone at most len bytes from this cursor into an IOBuf.
   *
   * @methodset Accessors
   *
   * @param[out] buf The IOBuf into which to place the cloned data.
   * @return The number of bytes actually cloned.
   */
  size_t cloneAtMost(folly::IOBuf& buf, size_t len) { __builtin_trap() /* STUB: not implemented */; }

  size_t cloneAtMost(std::unique_ptr<folly::IOBuf>& buf, size_t len) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Return the distance between two cursors.
   */
  size_t operator-(const CursorBase& other) const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Return the distance from the given IOBuf to the this cursor.
   */
  size_t operator-(const BufType* buf) const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Check if this cursor has a size limit imposed on it.
   *
   * @methodset Configuration
   */
  bool isBounded() const { __builtin_trap() /* STUB: not implemented */; }

 protected:
  void dcheckIntegrity() const { __builtin_trap() /* STUB: not implemented */; }

  CursorBase(CursorBase const&) = default;
  CursorBase(CursorBase&&) = default;
  CursorBase& operator=(CursorBase const&) = default;
  CursorBase& operator=(CursorBase&&) = default;

  ~CursorBase() = default;

  BufType* head() { __builtin_trap() /* STUB: not implemented */; }

  bool tryAdvanceBuffer() { __builtin_trap() /* STUB: not implemented */; }

  bool tryRetreatBuffer() { __builtin_trap() /* STUB: not implemented */; }

  void advanceBufferIfEmpty() { __builtin_trap() /* STUB: not implemented */; }

  BufType* crtBuf_;
  BufType* buffer_;
  const uint8_t* crtBegin_{nullptr};
  const uint8_t* crtEnd_{nullptr};
  const uint8_t* crtPos_{nullptr};
  size_t absolutePos_{0};
  // For bounded Cursor, remainingLen_ is the remaining number of data bytes
  // in subsequent IOBufs in the chain. For unbounded Cursor, remainingLen_
  // is set to the max of size_t
  size_t remainingLen_{std::numeric_limits<size_t>::max()};

#if FOLLY_IO_CURSOR_BORROW_CHECKING
  bool borrowed_ = false;
  bool* borrowed() { __builtin_trap() /* STUB: not implemented */; }
  const bool* borrowed() const { __builtin_trap() /* STUB: not implemented */; }
#else
  bool* borrowed() { __builtin_trap() /* STUB: not implemented */; }
  const bool* borrowed() const { __builtin_trap() /* STUB: not implemented */; }
#endif

 private:
  Derived& derived() { __builtin_trap() /* STUB: not implemented */; }

  Derived const& derived() const { __builtin_trap() /* STUB: not implemented */; }

  template <class T>
  FOLLY_NOINLINE T readSlow() { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE void readFixedStringSlow(std::string* str, size_t len) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE size_t pullAtMostSlow(void* buf, size_t len) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE void pullSlow(void* buf, size_t len) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE size_t skipAtMostSlow(size_t len) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE void skipSlow(size_t len) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE size_t retreatAtMostSlow(size_t len) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE void retreatSlow(size_t len) { __builtin_trap() /* STUB: not implemented */; }

  void advanceDone() { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE size_t peekBytesSlow() { __builtin_trap() /* STUB: not implemented */; }
};

namespace detail {
template <typename T>
ThinCursor thinCursorReadSlow(ThinCursor, T&, Cursor&);
ThinCursor thinCursorSkipSlow(ThinCursor, Cursor&, size_t);
} // namespace detail

// A register-pass facade for a Cursor. It strips out state that's only needed
// down slow paths, so that it can be passed and returned efficiently in
// registers. This gives up some convenience (users need to maintain that state
// in a fallback Cursor), to gain performance.
class ThinCursor {
 public:
  ThinCursor() = default;
  ThinCursor(ThinCursor&&) = default;
  ThinCursor(const ThinCursor&) = delete;
  ThinCursor& operator=(ThinCursor&&) = default;
  ThinCursor& operator=(const ThinCursor&) = delete;

  const uint8_t* data() const { __builtin_trap() /* STUB: not implemented */; }

  size_t length() const { __builtin_trap() /* STUB: not implemented */; }

  bool canAdvance(size_t amount) const { __builtin_trap() /* STUB: not implemented */; }

  bool isAtEnd() const { __builtin_trap() /* STUB: not implemented */; }

  template <class T>
  FOLLY_ALWAYS_INLINE T read(Cursor& fallback) { __builtin_trap() /* STUB: not implemented */; }

  template <class T>
  T readBE(Cursor& fallback) { __builtin_trap() /* STUB: not implemented */; }

  template <class T>
  T readLE(Cursor& fallback) { __builtin_trap() /* STUB: not implemented */; }

  void skip(Cursor& fallback, size_t len) { __builtin_trap() /* STUB: not implemented */; }

  void skipNoAdvance(size_t len) { __builtin_trap() /* STUB: not implemented */; }

 private:
  void dcheckIntegrity() const { __builtin_trap() /* STUB: not implemented */; }

  friend class Cursor;
  ThinCursor(const uint8_t* crtPos, const uint8_t* crtEnd) noexcept
      : crtPos_(crtPos), crtEnd_(crtEnd) { __builtin_trap() /* STUB: not implemented */; }
  // Note: these are the only fields we can have -- x86-64 calling convention
  // maxes out at returning 2 pointer-sized fields in registers, and we don't
  // want to have to use memory for returning these.
  const uint8_t* crtPos_;
  const uint8_t* crtEnd_;
};

class Cursor : public CursorBase<Cursor, const IOBuf> {
 public:
  explicit Cursor(const IOBuf* buf) noexcept
      : CursorBase<Cursor, const IOBuf>(buf) { __builtin_trap() /* STUB: not implemented */; }

  explicit Cursor(const IOBuf* buf, size_t len) noexcept
      : CursorBase<Cursor, const IOBuf>(buf, len) { __builtin_trap() /* STUB: not implemented */; }

  template <class OtherDerived, class OtherBuf>
  explicit Cursor(const CursorBase<OtherDerived, OtherBuf>& cursor) noexcept
      : CursorBase<Cursor, const IOBuf>(cursor) { __builtin_trap() /* STUB: not implemented */; }

  template <class OtherDerived, class OtherBuf>
  Cursor(const CursorBase<OtherDerived, OtherBuf>& cursor, size_t len)
      : CursorBase<Cursor, const IOBuf>(cursor, len) { __builtin_trap() /* STUB: not implemented */; }

  ThinCursor borrow() { __builtin_trap() /* STUB: not implemented */; }

  void unborrow(ThinCursor&& cursor) { __builtin_trap() /* STUB: not implemented */; }
};

namespace detail {
template <typename T>
ThinCursor thinCursorReadSlow(ThinCursor borrowed, T& val, Cursor& fallback) { __builtin_trap() /* STUB: not implemented */; }

inline ThinCursor thinCursorSkipSlow(
    ThinCursor borrowed, Cursor& fallback, size_t len) { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail

template <class Derived>
class Writable {
 public:
  /**
   * Write a value to the cursor.
   *
   * @methodset Writing
   *
   * May throw if there isn't enough space and the derived cursor type does not
   * support extending the IOBuf's writable range.
   */
  template <class T>
  typename std::enable_if<std::is_arithmetic<T>::value>::type write(
      T value, size_t n = sizeof(T)) { __builtin_trap() /* STUB: not implemented */; }
  template <class T>
  typename std::enable_if<std::is_arithmetic<T>::value>::type write(
      tag_t<T>, T value, size_t n = sizeof(T)) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Write a value to the cursor in Big-Endian.
   *
   * @methodset Writing
   *
   * May throw if there isn't enough space and the derived cursor type does not
   * support extending the IOBuf's writable range.
   */
  template <class T>
  void writeBE(T value) { __builtin_trap() /* STUB: not implemented */; }
  template <class T>
  void writeBE(tag_t<T>, T value) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Write a value to the cursor in Little-Endian.
   *
   * @methodset Writing
   *
   * May throw if there isn't enough space and the derived cursor type does not
   * support extending the IOBuf's writable range.
   */
  template <class T>
  void writeLE(T value) { __builtin_trap() /* STUB: not implemented */; }
  template <class T>
  void writeLE(tag_t<T>, T value) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Write bytes to the cursor.
   *
   * @methodset Writing
   *
   * @throw out_of_range if there isn't enough space in the cursor.
   */
  void push(const uint8_t* buf, size_t len) { __builtin_trap() /* STUB: not implemented */; }

  void push(ByteRange buf) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Write bytes to the cursor; stop writing if the end of the cursor is
   * reached.
   *
   * @methodset Writing
   */
  size_t pushAtMost(ByteRange buf) { __builtin_trap() /* STUB: not implemented */; }

  void push(Cursor cursor, size_t len) { __builtin_trap() /* STUB: not implemented */; }

  size_t pushAtMost(Cursor cursor, size_t len) { __builtin_trap() /* STUB: not implemented */; }
};

enum class CursorAccess { PRIVATE, UNSHARE };

template <CursorAccess access>
class RWCursor
    : public CursorBase<RWCursor<access>, IOBuf>,
      public Writable<RWCursor<access>> {
  friend class CursorBase<RWCursor<access>, IOBuf>;

 public:
  explicit RWCursor(IOBuf* buf) noexcept
      : CursorBase<RWCursor<access>, IOBuf>(buf), maybeShared_(true) { __builtin_trap() /* STUB: not implemented */; }

  explicit RWCursor(IOBufQueue& queue) noexcept
      : RWCursor((queue.flushCache(), queue.head_.get())) { __builtin_trap() /* STUB: not implemented */; }

  // Efficient way to advance to position cursor to the end of the queue,
  // using cached length instead of a walk via advanceToEnd().
  struct AtEnd {};
  /**
   * Create the cursor initially pointing to the end of queue.
   */
  RWCursor(IOBufQueue& queue, AtEnd) noexcept : RWCursor(queue) { __builtin_trap() /* STUB: not implemented */; }

  template <class OtherDerived, class OtherBuf>
  explicit RWCursor(const CursorBase<OtherDerived, OtherBuf>& cursor) noexcept
      : CursorBase<RWCursor<access>, IOBuf>(cursor), maybeShared_(true) { __builtin_trap() /* STUB: not implemented */; }
  /**
   * Gather at least n bytes contiguously into the current buffer,
   * by coalescing subsequent buffers from the chain as necessary.
   *
   * @methodset Modifiers
   *
   * @throw overflow_error if there aren't enough bytes to gather
   */
  void gather(size_t n) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Gather at most n bytes contiguously into the current buffer,
   * by coalescing subsequent buffers from the chain as necessary.
   *
   * @methodset Modifiers
   */
  void gatherAtMost(size_t n) { __builtin_trap() /* STUB: not implemented */; }

  using Writable<RWCursor<access>>::pushAtMost;
  size_t pushAtMost(const uint8_t* buf, size_t len) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Insert data at the cursor position.
   *
   * @methodset Writing
   *
   * Data in the IOBuf after the cursor will not be overwritten, though it might
   * be moved.
   *
   * After this operator, the cursor will point to the data just after the
   * inserted data.
   */
  void insert(std::unique_ptr<folly::IOBuf> buf) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get a raw pointer to the writable section controlled by this cursor.
   *
   * @methodset Accessors
   */
  uint8_t* writableData() { __builtin_trap() /* STUB: not implemented */; }

 private:
  void maybeUnshare() { __builtin_trap() /* STUB: not implemented */; }

  void advanceDone() { __builtin_trap() /* STUB: not implemented */; }

  bool maybeShared_;
};

using RWPrivateCursor = RWCursor<CursorAccess::PRIVATE>;
using RWUnshareCursor = RWCursor<CursorAccess::UNSHARE>;

/**
 * Append to the end of a buffer chain, growing the chain (by allocating new
 * buffers) in increments of at least growth bytes every time.  Won't grow
 * (and push() and ensure() will throw) if growth == 0.
 *
 * TODO(tudorb): add a flavor of Appender that reallocates one IOBuf instead
 * of chaining.
 */
class Appender : public Writable<Appender> {
 public:
  Appender(IOBuf* buf, std::size_t growth) noexcept
      : buffer_(buf), crtBuf_(buf->prev()), growth_(growth) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get the writable tail of the IOBuf this cursor points to.
   *
   * @methodset Accessors
   */
  uint8_t* writableData() noexcept { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get the amount of writable tailroom of the IOBuf this cursor points to.
   *
   * @methodset Capacity
   */
  size_t length() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Mark n bytes (must be <= length()) as appended, as per the
   * IOBuf::append() method.
   *
   * @methodset Appending
   */
  void append(size_t n) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Ensure at least n contiguous bytes available to write.
   * Postcondition: length() >= n.
   *
   * @methodset Appending
   */
  void ensure(std::size_t n) { __builtin_trap() /* STUB: not implemented */; }

  using Writable<Appender>::pushAtMost;
  size_t pushAtMost(const uint8_t* buf, size_t len) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Append to the end of this buffer, using a printf() style
   * format specifier.
   *
   * @methodset Appending
   *
   * Note that folly/Format.h provides nicer and more type-safe mechanisms
   * for formatting strings, which should generally be preferred over
   * printf-style formatting.  Appender objects can be used directly as an
   * output argument for Formatter objects.  For example:
   *
   *   Appender app(&iobuf);
   *   format("{} {}", "hello", "world")(app);
   *
   * However, printf-style strings are still needed when dealing with existing
   * third-party code in some cases.
   *
   * This will always add a nul-terminating character after the end
   * of the output.  However, the buffer data length will only be updated to
   * include the data itself.  The nul terminator will be the first byte in the
   * buffer tailroom.
   *
   * This method may throw exceptions on error.
   */
  void printf(FOLLY_PRINTF_FORMAT const char* fmt, ...)
      FOLLY_PRINTF_FORMAT_ATTR(2, 3);

  /// @methodset Appending
  void vprintf(const char* fmt, va_list ap);

  /**
   * Append a StringPiece to the buffer.
   *
   * @methodset Appending
   *
   * This allows Appender objects to be used directly with Formatter.
   */
  void operator()(StringPiece sp) { __builtin_trap() /* STUB: not implemented */; }

 private:
  bool tryGrowChain() { __builtin_trap() /* STUB: not implemented */; }

  IOBuf* buffer_;
  IOBuf* crtBuf_;
  std::size_t growth_;
};

class QueueAppender : public Writable<QueueAppender> {
 public:
  /**
   * Create an Appender that writes to a IOBufQueue.  When we allocate space in
   * the queue, each new buffer will be sized between minGrowth and maxGrowth,
   * with an exponential schedule (unless you call ensure() with a bigger value
   * yourself).
   */
  QueueAppender(
      IOBufQueue* queue, std::size_t minGrowth, std::size_t maxGrowth) noexcept
      : queueCache_(queue) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Convenience constructor to use constant buffer growth.
   */
  QueueAppender(IOBufQueue* queue, std::size_t growth) noexcept
      : QueueAppender(queue, growth, growth) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Resets this, as if constructed anew.
   */
  void reset(
      IOBufQueue* queue,
      std::size_t minGrowth,
      std::size_t maxGrowth) noexcept { __builtin_trap() /* STUB: not implemented */; }

  void reset(IOBufQueue* queue, std::size_t growth) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get a pointer to the writable tail.
   *
   * @methodset Accessors
   */
  uint8_t* writableData() noexcept { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get the size of the writable tail.
   *
   * @methodset Capacity
   */
  size_t length() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Append n bytes.
   *
   * @methodset Appending
   */
  void append(size_t n) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Ensure that there are at least n contiguous bytes available for writing.
   *
   * @methodset Modifiers
   *
   * Can go above maxGrowth.
   *
   * May throw if there isn't enough room.
   */
  void ensure(size_t n) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Ensures up to n contiguous bytes available, without surpassing maxGrowth_.
   *
   * @methodset Modifiers
   *
   * Cannot go above maxGrowth.
   *
   * May throw if there isn't enough room.
   */
  void ensureWithinMaxGrowth(size_t n) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Write an object to the cursor.
   *
   * @param n The number of bytes of value to write; defaults to sizeof(T)
   */
  template <class T>
  typename std::enable_if<std::is_arithmetic<T>::value>::type write(
      T value, size_t n = sizeof(T)) { __builtin_trap() /* STUB: not implemented */; }
  template <class T>
  typename std::enable_if<std::is_arithmetic<T>::value>::type write(
      tag_t<T>, T value, size_t n = sizeof(T)) { __builtin_trap() /* STUB: not implemented */; }

  using Writable<QueueAppender>::pushAtMost;
  size_t pushAtMost(const uint8_t* buf, size_t len) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Inserts data at the current cursor position.
   *
   * @methodset Writing
   */
  void insert(std::unique_ptr<folly::IOBuf> buf, bool pack = true) { __builtin_trap() /* STUB: not implemented */; }

  void insert(const folly::IOBuf& buf, bool pack = true) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get a RWCursor for this IOBufQueue.
   *
   * @methodset Accessors
   */
  template <CursorAccess access>
  explicit operator RWCursor<access>() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Get a RWCursor for the last n bytes of this IOBufQueue.
   *
   * @methodset Accessors
   */
  template <CursorAccess access>
  RWCursor<access> tail(size_t n) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Remove n bytes from the end of this IOBufQueue.
   *
   * @methodset Modifiers
   */
  void trimEnd(size_t n) { __builtin_trap() /* STUB: not implemented */; }

 private:
  folly::IOBufQueue::WritableRangeCache queueCache_{nullptr};
  size_t growth_{0};
  size_t maxGrowth_{0};

  void resetGrowth(std::size_t minGrowth, std::size_t maxGrowth) noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE void ensureSlowNoinline(size_t n) { __builtin_trap() /* STUB: not implemented */; }

  void ensureSlow(size_t n) { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace io
} // namespace folly

#include <folly/io/Cursor-inl.h>
