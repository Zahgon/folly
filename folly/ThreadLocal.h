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

/**
 * Improved thread local storage for non-trivial types (similar speed as
 * pthread_getspecific but only consumes a single pthread_key_t, and 4x faster
 * than boost::thread_specific_ptr).
 *
 * ThreadLocal objects can be grouped together logically under a tag. Within
 * a tag, each object has a unique id. The combination of tag and id is used to
 * locate the managed object corresponding to the current thread.
 *
 * Also includes an accessor interface to iterate all of the managed
 * objects owned by a ThreadLocal object, each corresponding to a
 * separate thread.  accessAllThreads() initializes an accessor
 * which holds
 * a lock *that blocks all creation and destruction of managed
 * objects managed by the ThreadLocal. The accessor can be used
 * as an iterable container. Note: for now, the accessor also happens to hold
 * other per tag global locks and hence calls to accessAllThreads() are
 * serialized at tag level.
 *
 * accessAllThreads() can race with destruction of thread-local elements. We
 * provide a strict mode which is dangerous because it requires the access lock
 * to be held while destroying thread-local elements which could cause
 * deadlocks. We gate this mode behind the AccessModeStrict template parameter.
 *
 * Intended use is for frequent write, infrequent read data access patterns such
 * as counters.
 *
 * There are two classes here - ThreadLocal and ThreadLocalPtr.  ThreadLocalPtr
 * has semantics similar to boost::thread_specific_ptr. ThreadLocal is a thin
 * wrapper around ThreadLocalPtr that manages allocation automatically.
 */

#pragma once

#include <iterator>
#include <thread>
#include <type_traits>
#include <utility>

#include <folly/Likely.h>
#include <folly/Portability.h>
#include <folly/ScopeGuard.h>
#include <folly/SharedMutex.h>
#include <folly/detail/ThreadLocalDetail.h>

namespace folly {

template <class T, class Tag, class AccessMode>
class ThreadLocalPtr;

template <class T, class Tag = void, class AccessMode = void>
class ThreadLocal {
 public:
  constexpr ThreadLocal() noexcept : constructor_([]() { return T(); }) { }

  template <typename F>
    requires std::is_invocable_r_v<T, F>
  explicit ThreadLocal(F&& constructor)
      : constructor_(std::forward<F>(constructor)) { __builtin_trap() /* STUB: not implemented */; }

  ThreadLocal(ThreadLocal&& that) noexcept
      : tlp_{std::move(that.tlp_)},
        constructor_{std::exchange(that.constructor_, {})} { __builtin_trap() /* STUB: not implemented */; }

  ThreadLocal& operator=(ThreadLocal&& that) noexcept { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ERASE T* get() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    auto const ptr = tlp_.get();
    return FOLLY_LIKELY(!!ptr) ? ptr : makeTlp();
  }

  // may return null
  FOLLY_ERASE T* get_existing() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    return tlp_.get();
  }

  T* operator->() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] { return get(); }

  T& operator*() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] { return *get(); }

  void reset(T* newPtr = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  using Accessor = typename ThreadLocalPtr<T, Tag, AccessMode>::Accessor;
  Accessor accessAllThreads() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  // non-copyable
  ThreadLocal(const ThreadLocal&) = delete;
  ThreadLocal& operator=(const ThreadLocal&) = delete;

  FOLLY_NOINLINE T* makeTlp() const { __builtin_trap() /* STUB: not implemented */; }

  mutable ThreadLocalPtr<T, Tag, AccessMode> tlp_;
  std::function<T()> constructor_;
};

/*
 * The idea here is that __thread is faster than pthread_getspecific, so we
 * keep a __thread array of pointers to objects (ThreadEntry::elements) where
 * each array has an index for each unique instance of the ThreadLocalPtr
 * object.  Each ThreadLocalPtr object has a unique id that is an index into
 * these arrays so we can fetch the correct object from thread local storage
 * very efficiently.
 *
 * In order to prevent unbounded growth of the id space and thus huge
 * ThreadEntry::elements, arrays, for example due to continuous creation and
 * destruction of ThreadLocalPtr objects, we keep a set of all active
 * instances.  When an instance is destroyed we remove it from the active
 * set and insert the id into freeIds_ for reuse.  These operations require a
 * global mutex, but only happen at construction and destruction time.
 *
 * We use a single global pthread_key_t per Tag to manage object destruction and
 * memory cleanup upon thread exit because there is a finite number of
 * pthread_key_t's available per machine.
 *
 * NOTE: Apple platforms don't support the same semantics for __thread that
 *       Linux does (and it's only supported at all on i386). For these, use
 *       pthread_setspecific()/pthread_getspecific() for the per-thread
 *       storage.  Windows (MSVC and GCC) does support the same semantics
 *       with __declspec(thread)
 */

template <class T, class Tag = void, class AccessMode = void>
class ThreadLocalPtr {
 private:
  using StaticMeta = threadlocal_detail::StaticMeta<Tag, AccessMode>;

  using AccessAllThreadsEnabled = Negation<std::is_same<Tag, void>>;

 public:
  constexpr ThreadLocalPtr() noexcept : id_() { }

  ThreadLocalPtr(ThreadLocalPtr&& other) noexcept : id_(std::move(other.id_)) { __builtin_trap() /* STUB: not implemented */; }

  ThreadLocalPtr& operator=(ThreadLocalPtr&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  ~ThreadLocalPtr() { __builtin_trap() /* STUB: not implemented */; }

  T* get() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    threadlocal_detail::ElementWrapper& w = StaticMeta::get(&id_);
    return static_cast<T*>(w.ptr);
  }

  T* operator->() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] { return get(); }

  T& operator*() const [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] { return *get(); }

  T* release() { __builtin_trap() /* STUB: not implemented */; }

  void reset(T* newPtr = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  explicit operator bool() const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * reset() that transfers ownership from a smart pointer
   */
  template <
      typename SourceT,
      typename Deleter,
      typename = typename std::enable_if<
          std::is_convertible<SourceT*, T*>::value>::type>
  void reset(std::unique_ptr<SourceT, Deleter> source) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * reset() that transfers ownership from a smart pointer with the default
   * deleter
   */
  template <
      typename SourceT,
      typename = typename std::enable_if<
          std::is_convertible<SourceT*, T*>::value>::type>
  void reset(std::unique_ptr<SourceT> source) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * reset() with a custom deleter:
   * deleter(T* ptr, TLPDestructionMode mode)
   * "mode" is ALL_THREADS if we're destructing this ThreadLocalPtr (and thus
   * deleting pointers for all threads), and THIS_THREAD if we're only deleting
   * the member for one thread (because of thread exit or reset()).
   * Invoking the deleter must not throw.
   */
  template <class Deleter>
  void reset(T* newPtr, const Deleter& deleter) { __builtin_trap() /* STUB: not implemented */; }

  void reset(const std::shared_ptr<T>& newPtr) { __builtin_trap() /* STUB: not implemented */; }

  // Holds a global lock for iteration through all thread local child objects.
  // Can be used as an iterable container.
  // Use accessAllThreads() to obtain one.
  class Accessor {
    friend class ThreadLocalPtr<T, Tag, AccessMode>;

    threadlocal_detail::StaticMetaBase& meta_ =
        threadlocal_detail::StaticMeta<Tag, AccessMode>::instance();
    std::unique_lock<SharedMutex> accessAllThreadsLock_;
    std::shared_lock<SharedMutex> forkHandlerLock_;
    uint32_t id_ = 0;

    // Prevent the entry set from changing while we are iterating over it.
    // reset() calls to populate will acquire shared lock on the id's set.
    threadlocal_detail::StaticMetaBase::SynchronizedThreadEntrySet::WLockedPtr
        wlockedThreadEntrySet_;

   public:
    class Iterator;
    friend class Iterator;

    // The iterators obtained from Accessor are bidirectional iterators.
    class Iterator {
      friend class Accessor;
      const Accessor* accessor_{nullptr};
      using InnerVector = threadlocal_detail::ThreadEntrySet::ElementVector;
      using InnerIterator = InnerVector::iterator;

      InnerVector& vec_;
      InnerIterator iter_;

      void increment() { __builtin_trap() /* STUB: not implemented */; }

      void decrement() { __builtin_trap() /* STUB: not implemented */; }

      const T& dereference() const { __builtin_trap() /* STUB: not implemented */; }

      T& dereference() { __builtin_trap() /* STUB: not implemented */; }

      bool equal(const Iterator& other) const { __builtin_trap() /* STUB: not implemented */; }

      void setToEnd() { __builtin_trap() /* STUB: not implemented */; }

      explicit Iterator(const Accessor* accessor, bool toEnd = false)
          : accessor_(accessor),
            vec_(accessor_->wlockedThreadEntrySet_->threadElements),
            iter_(vec_.begin()) { __builtin_trap() /* STUB: not implemented */; }

      // we just need to check the ptr since it can be set to nullptr
      // even if the entry is part of the list
      bool valid() const { __builtin_trap() /* STUB: not implemented */; }

      void incrementToValid() { __builtin_trap() /* STUB: not implemented */; }

      void decrementToValid() { __builtin_trap() /* STUB: not implemented */; }

     public:
      using difference_type = ssize_t;
      using value_type = T;
      using reference = T const&;
      using pointer = T const*;
      using iterator_category = std::bidirectional_iterator_tag;

      Iterator() = default;

      Iterator& operator++() { __builtin_trap() /* STUB: not implemented */; }

      Iterator& operator++(int) { __builtin_trap() /* STUB: not implemented */; }

      Iterator& operator--() { __builtin_trap() /* STUB: not implemented */; }

      Iterator& operator--(int) { __builtin_trap() /* STUB: not implemented */; }

      T& operator*() { __builtin_trap() /* STUB: not implemented */; }

      T const& operator*() const { __builtin_trap() /* STUB: not implemented */; }

      T* operator->() { __builtin_trap() /* STUB: not implemented */; }

      T const* operator->() const { __builtin_trap() /* STUB: not implemented */; }

      bool operator==(Iterator const& rhs) const { __builtin_trap() /* STUB: not implemented */; }

      bool operator!=(Iterator const& rhs) const { __builtin_trap() /* STUB: not implemented */; }

      std::thread::id getThreadId() const { __builtin_trap() /* STUB: not implemented */; }

      uint64_t getOSThreadId() const { __builtin_trap() /* STUB: not implemented */; }
    };

    ~Accessor() { __builtin_trap() /* STUB: not implemented */; }

    Iterator begin() const { __builtin_trap() /* STUB: not implemented */; }

    Iterator end() const { __builtin_trap() /* STUB: not implemented */; }

    Accessor(const Accessor&) = delete;
    Accessor& operator=(const Accessor&) = delete;

    Accessor(Accessor&& other) noexcept
        : meta_(other.meta_),
          accessAllThreadsLock_(std::move(other.accessAllThreadsLock_)),
          forkHandlerLock_(std::move(other.forkHandlerLock_)),
          id_(std::exchange(other.id_, 0)) { __builtin_trap() /* STUB: not implemented */; }

    Accessor& operator=(Accessor&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

    Accessor() = default;

   private:
    explicit Accessor(uint32_t id)
        : accessAllThreadsLock_(meta_.accessAllThreadsLock_, std::defer_lock),
          forkHandlerLock_(meta_.forkHandlerLock_, std::defer_lock),
          id_(id) { __builtin_trap() /* STUB: not implemented */; }

    void release() { __builtin_trap() /* STUB: not implemented */; }
  };

  // accessor allows a client to iterate through all thread local child
  // elements of this ThreadLocal instance.  Holds a global lock for each <Tag>
  Accessor accessAllThreads() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  void destroy() noexcept { __builtin_trap() /* STUB: not implemented */; }

  // non-copyable
  ThreadLocalPtr(const ThreadLocalPtr&) = delete;
  ThreadLocalPtr& operator=(const ThreadLocalPtr&) = delete;

  static auto getForkGuard() { __builtin_trap() /* STUB: not implemented */; }

  mutable typename StaticMeta::EntryID id_;
};

} // namespace folly
