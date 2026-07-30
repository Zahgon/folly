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

#include <folly/Function.h>
#include <folly/concurrency/memory/TLRefCount.h>

namespace folly {

template <typename T, typename RefCount>
class ReadMostlyMainPtr;
template <typename T, typename RefCount>
class ReadMostlyWeakPtr;
template <typename T, typename RefCount>
class ReadMostlySharedPtr;
template <typename RefCount>
class ReadMostlyMainPtrDeleter;

using DefaultRefCount = TLRefCount;

namespace detail {

template <typename RefCount = DefaultRefCount>
class ReadMostlySharedPtrCore {
 public:
  std::shared_ptr<const void> getShared() { __builtin_trap() /* STUB: not implemented */; }

  bool incref() { __builtin_trap() /* STUB: not implemented */; }

  void decref() { __builtin_trap() /* STUB: not implemented */; }

  void increfWeak() { __builtin_trap() /* STUB: not implemented */; }

  void decrefWeak() { __builtin_trap() /* STUB: not implemented */; }

  size_t useCount() const { __builtin_trap() /* STUB: not implemented */; }

  ~ReadMostlySharedPtrCore() noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  template <typename T, typename RefCount2>
  friend class folly::ReadMostlyMainPtr;
  friend class ReadMostlyMainPtrDeleter<RefCount>;

  explicit ReadMostlySharedPtrCore(std::shared_ptr<const void> ptr)
      : ptr_(std::move(ptr)) { __builtin_trap() /* STUB: not implemented */; }

  RefCount count_;
  RefCount weakCount_;
  std::shared_ptr<const void> ptr_;
};

template <typename From, typename To>
concept ptr_convertible = std::is_convertible_v<From*, To*>;

} // namespace detail

template <typename T, typename RefCount = DefaultRefCount>
class ReadMostlyMainPtr {
 public:
  ReadMostlyMainPtr() { __builtin_trap() /* STUB: not implemented */; }

  explicit ReadMostlyMainPtr(std::shared_ptr<T> ptr) { __builtin_trap() /* STUB: not implemented */; }

  ReadMostlyMainPtr(const ReadMostlyMainPtr&) = delete;
  ReadMostlyMainPtr& operator=(const ReadMostlyMainPtr&) = delete;

  ReadMostlyMainPtr(ReadMostlyMainPtr&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  ReadMostlyMainPtr& operator=(ReadMostlyMainPtr&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool operator==(const ReadMostlyMainPtr<T, RefCount>& other) const { __builtin_trap() /* STUB: not implemented */; }

  bool operator==(T* other) const { __builtin_trap() /* STUB: not implemented */; }

  bool operator==(const ReadMostlySharedPtr<T, RefCount>& other) const { __builtin_trap() /* STUB: not implemented */; }

  ~ReadMostlyMainPtr() noexcept { __builtin_trap() /* STUB: not implemented */; }

  void reset() noexcept { __builtin_trap() /* STUB: not implemented */; }

  void reset(std::shared_ptr<T> ptr) { __builtin_trap() /* STUB: not implemented */; }

  T* get() const { __builtin_trap() /* STUB: not implemented */; }

  std::shared_ptr<T> getStdShared() const { __builtin_trap() /* STUB: not implemented */; }

  T& operator*() const { __builtin_trap() /* STUB: not implemented */; }

  T* operator->() const { __builtin_trap() /* STUB: not implemented */; }

  ReadMostlySharedPtr<T, RefCount> getShared() const { __builtin_trap() /* STUB: not implemented */; }

  explicit operator bool() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  template <typename U, typename RefCount2>
  friend class ReadMostlyWeakPtr;
  template <typename U, typename RefCount2>
  friend class ReadMostlySharedPtr;
  friend class ReadMostlyMainPtrDeleter<RefCount>;

  detail::ReadMostlySharedPtrCore<RefCount>* impl_{nullptr};
  T* ptrRaw_{nullptr};
};

template <typename T, typename RefCount = DefaultRefCount>
class ReadMostlyWeakPtr {
 public:
  ReadMostlyWeakPtr() { __builtin_trap() /* STUB: not implemented */; }

  ReadMostlyWeakPtr(const ReadMostlyWeakPtr& other) { __builtin_trap() /* STUB: not implemented */; }

  ReadMostlyWeakPtr(ReadMostlyWeakPtr&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename T2>
    requires detail::ptr_convertible<T2, T>
  ReadMostlyWeakPtr(const ReadMostlyWeakPtr<T2, RefCount>& other) { __builtin_trap() /* STUB: not implemented */; }

  template <typename T2>
    requires detail::ptr_convertible<T2, T>
  ReadMostlyWeakPtr(ReadMostlyWeakPtr<T2, RefCount>&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename T2>
    requires detail::ptr_convertible<T2, T>
  explicit ReadMostlyWeakPtr(const ReadMostlyMainPtr<T2, RefCount>& other) { __builtin_trap() /* STUB: not implemented */; }

  template <typename T2>
    requires detail::ptr_convertible<T2, T>
  explicit ReadMostlyWeakPtr(const ReadMostlySharedPtr<T2, RefCount>& other) { __builtin_trap() /* STUB: not implemented */; }

  ReadMostlyWeakPtr& operator=(const ReadMostlyWeakPtr& other) { __builtin_trap() /* STUB: not implemented */; }

  ReadMostlyWeakPtr& operator=(ReadMostlyWeakPtr&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename T2>
    requires detail::ptr_convertible<T2, T>
  ReadMostlyWeakPtr& operator=(const ReadMostlyWeakPtr<T2, RefCount>& other) { __builtin_trap() /* STUB: not implemented */; }

  template <typename T2>
    requires detail::ptr_convertible<T2, T>
  ReadMostlyWeakPtr& operator=(
      ReadMostlyWeakPtr<T2, RefCount>&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename T2>
    requires detail::ptr_convertible<T2, T>
  ReadMostlyWeakPtr& operator=(const ReadMostlyMainPtr<T2, RefCount>& mainPtr) { __builtin_trap() /* STUB: not implemented */; }

  template <typename T2>
    requires detail::ptr_convertible<T2, T>
  ReadMostlyWeakPtr& operator=(
      const ReadMostlySharedPtr<T2, RefCount>& mainPtr) { __builtin_trap() /* STUB: not implemented */; }

  ~ReadMostlyWeakPtr() noexcept { __builtin_trap() /* STUB: not implemented */; }

  ReadMostlySharedPtr<T, RefCount> lock() { __builtin_trap() /* STUB: not implemented */; }

 private:
  template <typename U, typename RefCount2>
  friend class ReadMostlyWeakPtr;
  template <typename U, typename RefCount2>
  friend class ReadMostlySharedPtr;

  void reset(detail::ReadMostlySharedPtrCore<RefCount>* impl, T* ptrRaw) { __builtin_trap() /* STUB: not implemented */; }

  detail::ReadMostlySharedPtrCore<RefCount>* impl_{nullptr};
  T* ptrRaw_{nullptr};
};

template <typename T, typename RefCount = DefaultRefCount>
class ReadMostlySharedPtr {
 public:
  ReadMostlySharedPtr() { __builtin_trap() /* STUB: not implemented */; }

  ReadMostlySharedPtr(const ReadMostlySharedPtr& other) { __builtin_trap() /* STUB: not implemented */; }

  ReadMostlySharedPtr(ReadMostlySharedPtr&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename T2>
    requires detail::ptr_convertible<T2, T>
  ReadMostlySharedPtr(const ReadMostlySharedPtr<T2, RefCount>& other) { __builtin_trap() /* STUB: not implemented */; }

  template <typename T2>
    requires detail::ptr_convertible<T2, T>
  ReadMostlySharedPtr(ReadMostlySharedPtr<T2, RefCount>&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename T2>
    requires detail::ptr_convertible<T2, T>
  explicit ReadMostlySharedPtr(const ReadMostlyWeakPtr<T2, RefCount>& other) { __builtin_trap() /* STUB: not implemented */; }

  // Generally, this shouldn't be used.
  template <typename T2>
    requires detail::ptr_convertible<T2, T>
  explicit ReadMostlySharedPtr(const ReadMostlyMainPtr<T2, RefCount>& other) { __builtin_trap() /* STUB: not implemented */; }

  ReadMostlySharedPtr& operator=(const ReadMostlySharedPtr& other) { __builtin_trap() /* STUB: not implemented */; }

  ReadMostlySharedPtr& operator=(ReadMostlySharedPtr&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename T2>
    requires detail::ptr_convertible<T2, T>
  ReadMostlySharedPtr& operator=(
      const ReadMostlySharedPtr<T2, RefCount>& other) { __builtin_trap() /* STUB: not implemented */; }

  template <typename T2>
    requires detail::ptr_convertible<T2, T>
  ReadMostlySharedPtr& operator=(
      ReadMostlySharedPtr<T2, RefCount>&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename T2>
    requires detail::ptr_convertible<T2, T>
  ReadMostlySharedPtr& operator=(const ReadMostlyWeakPtr<T2, RefCount>& other) { __builtin_trap() /* STUB: not implemented */; }

  template <typename T2>
    requires detail::ptr_convertible<T2, T>
  ReadMostlySharedPtr& operator=(const ReadMostlyMainPtr<T2, RefCount>& other) { __builtin_trap() /* STUB: not implemented */; }

  ~ReadMostlySharedPtr() noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool operator==(const ReadMostlyMainPtr<T, RefCount>& other) const { __builtin_trap() /* STUB: not implemented */; }

  bool operator==(T* other) const { __builtin_trap() /* STUB: not implemented */; }

  bool operator==(const ReadMostlySharedPtr<T, RefCount>& other) const { __builtin_trap() /* STUB: not implemented */; }

  void reset() { __builtin_trap() /* STUB: not implemented */; }

  T* get() const { __builtin_trap() /* STUB: not implemented */; }

  std::shared_ptr<T> getStdShared() const { __builtin_trap() /* STUB: not implemented */; }

  T& operator*() const { __builtin_trap() /* STUB: not implemented */; }

  T* operator->() const { __builtin_trap() /* STUB: not implemented */; }

  size_t use_count() const { __builtin_trap() /* STUB: not implemented */; }

  bool unique() const { __builtin_trap() /* STUB: not implemented */; }

  explicit operator bool() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  template <typename U, typename RefCount2>
  friend class ReadMostlyWeakPtr;
  template <typename U, typename RefCount2>
  friend class ReadMostlySharedPtr;

  void reset(detail::ReadMostlySharedPtrCore<RefCount>* impl, T* ptrRaw) { __builtin_trap() /* STUB: not implemented */; }

  T* ptrRaw_{nullptr};
  detail::ReadMostlySharedPtrCore<RefCount>* impl_{nullptr};
};

/**
 * This can be used to destroy multiple ReadMostlyMainPtrs at once.
 */
template <typename RefCount = DefaultRefCount>
class ReadMostlyMainPtrDeleter {
 public:
  ~ReadMostlyMainPtrDeleter() noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename T>
  void add(ReadMostlyMainPtr<T, RefCount> ptr) noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  std::vector<RefCount*> refCounts_;
  std::vector<folly::Function<void()>> decrefs_;
};

template <typename T, typename RefCount>
inline bool operator==(
    const ReadMostlyMainPtr<T, RefCount>& ptr, std::nullptr_t) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename RefCount>
inline bool operator==(
    std::nullptr_t, const ReadMostlyMainPtr<T, RefCount>& ptr) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename RefCount>
inline bool operator==(
    const ReadMostlySharedPtr<T, RefCount>& ptr, std::nullptr_t) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename RefCount>
inline bool operator==(
    std::nullptr_t, const ReadMostlySharedPtr<T, RefCount>& ptr) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename RefCount>
inline bool operator!=(
    const ReadMostlyMainPtr<T, RefCount>& ptr, std::nullptr_t) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename RefCount>
inline bool operator!=(
    std::nullptr_t, const ReadMostlyMainPtr<T, RefCount>& ptr) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename RefCount>
inline bool operator!=(
    const ReadMostlySharedPtr<T, RefCount>& ptr, std::nullptr_t) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename RefCount>
inline bool operator!=(
    std::nullptr_t, const ReadMostlySharedPtr<T, RefCount>& ptr) { __builtin_trap() /* STUB: not implemented */; }
} // namespace folly
