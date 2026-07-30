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
#include <climits>
#include <utility>

#include <folly/Function.h>
#include <folly/Optional.h>
#include <folly/Range.h>
#include <folly/Utility.h>
#include <folly/lang/Exception.h>

namespace folly {

using Func = Function<void()>;

namespace detail {

class ExecutorKeepAliveBase {
 public:
  //  A dummy keep-alive is a keep-alive to an executor which does not support
  //  the keep-alive mechanism.
  static constexpr uintptr_t kDummyFlag = uintptr_t(1) << 0;

  //  An alias keep-alive is a keep-alive to an executor to which there is
  //  known to be another keep-alive whose lifetime surrounds the lifetime of
  //  the alias.
  static constexpr uintptr_t kAliasFlag = uintptr_t(1) << 1;

  static constexpr uintptr_t kFlagMask = kDummyFlag | kAliasFlag;
  static constexpr uintptr_t kExecutorMask = ~kFlagMask;
};

} // namespace detail

class Executor;

/**
 * `ExecutorKeepAlive` is a safe pointer to an `Executor`.
 *
 * For any `Executor` that supports keep-alive functionality, its destructor
 * will block until all the `ExecutorKeepAlive` objects associated with that
 * executor are destroyed.  For executors that don't support the keep-alive
 * functionality, `ExecutorKeepAlive` doesn't provide such protection.
 *
 * `ExecutorKeepAlive` should *always* be used instead of `Executor*`.
 * `ExecutorKeepAlive` can be implicitly constructed from `Executor*`.
 *
 * The `getKeepAliveToken()` helper can be used to construct a keep-alive in
 * templated code if you need to preserve the original executor type.
 */
template <typename ExecutorT = Executor>
class ExecutorKeepAlive : private detail::ExecutorKeepAliveBase {
 public:
  using KeepAliveFunc = Function<void(ExecutorKeepAlive&&)>;

  ExecutorKeepAlive() = default;

  ~ExecutorKeepAlive() { __builtin_trap() /* STUB: not implemented */; }

  ExecutorKeepAlive(ExecutorKeepAlive&& other) noexcept
      : storage_(std::exchange(other.storage_, 0)) { __builtin_trap() /* STUB: not implemented */; }

  ExecutorKeepAlive(const ExecutorKeepAlive& other) noexcept;

  template <
      typename OtherExecutor,
      typename = typename std::enable_if<
          std::is_convertible<OtherExecutor*, ExecutorT*>::value>::type>
  /* implicit */ ExecutorKeepAlive(
      ExecutorKeepAlive<OtherExecutor>&& other) noexcept
      : ExecutorKeepAlive(other.get(), other.storage_ & kFlagMask) { __builtin_trap() /* STUB: not implemented */; }

  template <
      typename OtherExecutor,
      typename = typename std::enable_if<
          std::is_convertible<OtherExecutor*, ExecutorT*>::value>::type>
  /* implicit */ ExecutorKeepAlive(
      const ExecutorKeepAlive<OtherExecutor>& other) noexcept;

  /* implicit */ ExecutorKeepAlive(ExecutorT* executor);

  ExecutorKeepAlive& operator=(ExecutorKeepAlive&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  ExecutorKeepAlive& operator=(ExecutorKeepAlive const& other) { __builtin_trap() /* STUB: not implemented */; }

  template <
      typename OtherExecutor,
      typename = typename std::enable_if<
          std::is_convertible<OtherExecutor*, ExecutorT*>::value>::type>
  ExecutorKeepAlive& operator=(
      ExecutorKeepAlive<OtherExecutor>&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <
      typename OtherExecutor,
      typename = typename std::enable_if<
          std::is_convertible<OtherExecutor*, ExecutorT*>::value>::type>
  ExecutorKeepAlive& operator=(const ExecutorKeepAlive<OtherExecutor>& other) { __builtin_trap() /* STUB: not implemented */; }

  void reset() noexcept;

  explicit operator bool() const { __builtin_trap() /* STUB: not implemented */; }

  ExecutorT* get() const { __builtin_trap() /* STUB: not implemented */; }

  ExecutorT& operator*() const { __builtin_trap() /* STUB: not implemented */; }

  ExecutorT* operator->() const { __builtin_trap() /* STUB: not implemented */; }

  ExecutorKeepAlive copy() const;

  ExecutorKeepAlive get_alias() const { __builtin_trap() /* STUB: not implemented */; }

  template <class KAF>
  void add(KAF&& f) && { __builtin_trap() /* STUB: not implemented */; }

 private:
  friend class Executor;
  template <typename OtherExecutor>
  friend class ExecutorKeepAlive;

  ExecutorKeepAlive(ExecutorT* executor, uintptr_t flags) noexcept
      : storage_(reinterpret_cast<uintptr_t>(executor) | flags) { __builtin_trap() /* STUB: not implemented */; }

  explicit ExecutorKeepAlive(uintptr_t storage) noexcept : storage_(storage) { __builtin_trap() /* STUB: not implemented */; }

  //  Combined storage for the executor pointer and for all flags.
  uintptr_t storage_{reinterpret_cast<uintptr_t>(nullptr)};
};

/// An Executor accepts units of work with add(), which should be
/// threadsafe.
class Executor {
 public:
  virtual ~Executor() = default;

  /// Enqueue a function to be executed by this executor. This and all
  /// variants must be threadsafe.
  virtual void add(Func) = 0;

  /// Enqueue a function with a given priority, where 0 is the medium priority
  /// This is up to the implementation to enforce
  virtual void addWithPriority(Func, int8_t priority);

  virtual uint8_t getNumPriorities() const { __builtin_trap() /* STUB: not implemented */; }

  static constexpr int8_t LO_PRI = SCHAR_MIN;
  static constexpr int8_t MID_PRI = 0;
  static constexpr int8_t HI_PRI = SCHAR_MAX;

  // Compatibility shim.  Cannot be forward-declared, unlike
  // `ExecutorKeepAlive`.
  template <typename ExecutorT = Executor>
  using KeepAlive = ExecutorKeepAlive<ExecutorT>;

  template <typename ExecutorT>
  static KeepAlive<ExecutorT> getKeepAliveToken(ExecutorT* executor) { __builtin_trap() /* STUB: not implemented */; }

  template <typename ExecutorT>
  static KeepAlive<ExecutorT> getKeepAliveToken(ExecutorT& executor) { __builtin_trap() /* STUB: not implemented */; }

  template <typename F>
  FOLLY_ERASE static void invokeCatchingExns(char const* p, F f) noexcept { __builtin_trap() /* STUB: not implemented */; }

 protected:
  template <typename>
  friend class ExecutorKeepAlive;

  /**
   * Returns true if the KeepAlive is constructed from an executor that does
   * not support the keep alive ref-counting functionality
   */
  template <typename ExecutorT>
  static bool isKeepAliveDummy(const KeepAlive<ExecutorT>& keepAlive) { __builtin_trap() /* STUB: not implemented */; }

  static bool keepAliveAcquire(Executor* executor) { __builtin_trap() /* STUB: not implemented */; }
  static void keepAliveRelease(Executor* executor) { __builtin_trap() /* STUB: not implemented */; }

  // Acquire a keep alive token. Should return false if keep-alive mechanism
  // is not supported.
  virtual bool keepAliveAcquire() noexcept;
  // Release a keep alive token previously acquired by keepAliveAcquire().
  // Will never be called if keepAliveAcquire() returns false.
  virtual void keepAliveRelease() noexcept;

  template <typename ExecutorT>
  static KeepAlive<ExecutorT> makeKeepAlive(ExecutorT* executor) { __builtin_trap() /* STUB: not implemented */; }

 private:
  static void invokeCatchingExnsLog(char const* prefix) noexcept;

  template <typename ExecutorT>
  static KeepAlive<ExecutorT> makeKeepAliveDummy(ExecutorT* executor) { __builtin_trap() /* STUB: not implemented */; }
};

template <typename ExecutorT>
ExecutorKeepAlive<ExecutorT>::ExecutorKeepAlive(
    const ExecutorKeepAlive<ExecutorT>& other) noexcept
    : ExecutorKeepAlive(Executor::getKeepAliveToken(other.get())) { __builtin_trap() /* STUB: not implemented */; }

template <typename ExecutorT>
template <typename OtherExecutor, typename>
ExecutorKeepAlive<ExecutorT>::ExecutorKeepAlive(
    const ExecutorKeepAlive<OtherExecutor>& other) noexcept
    : ExecutorKeepAlive(Executor::getKeepAliveToken(other.get())) { __builtin_trap() /* STUB: not implemented */; }

template <typename ExecutorT>
ExecutorKeepAlive<ExecutorT>::ExecutorKeepAlive(ExecutorT* executor) { __builtin_trap() /* STUB: not implemented */; }

template <typename ExecutorT>
void ExecutorKeepAlive<ExecutorT>::reset() noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename ExecutorT>
ExecutorKeepAlive<ExecutorT> ExecutorKeepAlive<ExecutorT>::copy() const { __builtin_trap() /* STUB: not implemented */; }

/// Returns a keep-alive token which guarantees that Executor will keep
/// processing tasks until the token is released (if supported by Executor).
/// KeepAlive always contains a valid pointer to an Executor.
template <typename ExecutorT>
Executor::KeepAlive<ExecutorT> getKeepAliveToken(ExecutorT* executor) { __builtin_trap() /* STUB: not implemented */; }

template <typename ExecutorT>
Executor::KeepAlive<ExecutorT> getKeepAliveToken(ExecutorT& executor) { __builtin_trap() /* STUB: not implemented */; }

template <typename ExecutorT>
Executor::KeepAlive<ExecutorT> getKeepAliveToken(
    Executor::KeepAlive<ExecutorT>& ka) { __builtin_trap() /* STUB: not implemented */; }

struct ExecutorBlockingContext {
  bool forbid;
  bool allowTerminationOnBlocking;
  Executor* ex = nullptr;
  StringPiece tag;
};
static_assert(
    std::is_standard_layout<ExecutorBlockingContext>::value,
    "non-standard layout");

struct ExecutorBlockingList {
  ExecutorBlockingList* prev;
  ExecutorBlockingContext curr;
};
static_assert(
    std::is_standard_layout<ExecutorBlockingList>::value,
    "non-standard layout");

class ExecutorBlockingGuard {
 public:
  struct PermitTag {};
  struct TrackTag {};
  struct ProhibitTag {};

  ~ExecutorBlockingGuard();
  ExecutorBlockingGuard() = delete;

  explicit ExecutorBlockingGuard(PermitTag) noexcept;
  explicit ExecutorBlockingGuard(
      TrackTag, Executor* ex, StringPiece tag) noexcept;
  explicit ExecutorBlockingGuard(
      ProhibitTag, Executor* ex, StringPiece tag) noexcept;

  ExecutorBlockingGuard(ExecutorBlockingGuard&&) = delete;
  ExecutorBlockingGuard(ExecutorBlockingGuard const&) = delete;

  ExecutorBlockingGuard& operator=(ExecutorBlockingGuard const&) = delete;
  ExecutorBlockingGuard& operator=(ExecutorBlockingGuard&&) = delete;

 private:
  ExecutorBlockingList list_;
};

Optional<ExecutorBlockingContext> getExecutorBlockingContext() noexcept;

} // namespace folly
