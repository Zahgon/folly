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

#include <folly/CppAttributes.h>
#include <folly/coro/Error.h>
#include <folly/lang/MustUseImmediately.h>
#include <folly/result/detail/result_promise.h>
#include <folly/result/result.h>

#if FOLLY_HAS_RESULT

#include <coroutine>

namespace folly {

template <typename>
class or_unwind;

template <typename>
class or_unwind_owning;

class Executor;
template <typename>
class ExecutorKeepAlive;

namespace coro::detail {
struct WithAsyncStackFunction;
class TaskPromisePrivate;
} // namespace coro::detail

namespace detail {

// Base class for non-owning `or_unwind` types that store refs.
//
// Lifetime safety: Storing a reference to a temporary would dangle, but we're
// protected by `must_use_immediately_crtp` (must be awaited in the same
// full-expression) and C++ temporary lifetime extension for the prvalue case.
// The `unsafe_mover` protocol lets `co_viaIfAsync` etc. "move" these types
// despite being must-use-immediately.
//
// KNOWN BUG (LLVM issue #177023): `auto&& ref = co_await or_unwind(rval())`
// dangles because `co_await` hides the lifetime chain from Clang's
// `lifetimebound` analysis. The annotations below DO work for non-coroutine
// code but NOT through `co_await`. See `result.md` for safe alternatives.
template <typename Derived, typename StorageRef>
class result_or_unwind_ref_base
    : public ext::must_use_immediately_crtp<Derived> {
  static_assert(std::is_reference_v<StorageRef>);
  StorageRef storage_;

 protected:
  static constexpr bool kIsErrorOrStopped =
      std::is_same_v<std::remove_cvref_t<StorageRef>, error_or_stopped>;

 private:
  struct my_mover {
    StorageRef storage_;
    explicit my_mover(StorageRef&& s) noexcept
        : storage_(static_cast<StorageRef&&>(s)) { __builtin_trap() /* STUB: not implemented */; }
    Derived operator()() && noexcept { __builtin_trap() /* STUB: not implemented */; }
  };

 protected:
  StorageRef&& storage() && noexcept { __builtin_trap() /* STUB: not implemented */; }
  const auto& storage() const& noexcept { __builtin_trap() /* STUB: not implemented */; }

 public:
  explicit result_or_unwind_ref_base(
      StorageRef&& r [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]]) noexcept
      : storage_(static_cast<StorageRef&&>(r)) { __builtin_trap() /* STUB: not implemented */; }

  [[nodiscard]] decltype(auto) await_resume() noexcept
      [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    if constexpr (kIsErrorOrStopped) {
      // `await_ready()` is false, the coro gets destroyed in `await_suspend()`
      compiler_may_unsafely_assume_unreachable();
    } else {
      // Result type: return a reference into the stored result.
      return static_cast<StorageRef&&>(storage_).value_or_throw();
    }
  }

  // unsafe_mover protocol for must-use-immediately types
  static my_mover unsafe_mover(
      ext::must_use_immediately_private_t, Derived&& me) noexcept { __builtin_trap() /* STUB: not implemented */; }
};

// Base class for `or_unwind_owning` types that own the result-like values.
// Unlike the ref base, these are movable types (no `must_use_immediately` or
// `unsafe_mover`).  `await_resume` returns by value to avoid dangling.
template <typename Derived, typename StorageVal>
class result_or_unwind_value_base {
  static_assert(!std::is_reference_v<StorageVal>);
  StorageVal storage_;

 protected:
  static constexpr bool kIsErrorOrStopped =
      std::is_same_v<StorageVal, error_or_stopped>;

  StorageVal&& storage() && noexcept { __builtin_trap() /* STUB: not implemented */; }
  const StorageVal& storage() const& noexcept { __builtin_trap() /* STUB: not implemented */; }

 public:
  explicit result_or_unwind_value_base(StorageVal s) noexcept
      : storage_(std::move(s)) { __builtin_trap() /* STUB: not implemented */; }

  explicit result_or_unwind_value_base(stopped_result_t s) noexcept
      // Can remove -- this just communicates that `or_unwind{stopped_result}
      // constructs `or_unwind<error_or_stopped>`, not `or_unwind<result<T>>`.
    requires kIsErrorOrStopped
      : storage_(s) { __builtin_trap() /* STUB: not implemented */; }

  [[nodiscard]] decltype(auto) await_resume() noexcept { __builtin_trap() /* STUB: not implemented */; }
};

// Helper to select ref vs value base class.
template <typename Derived, typename Storage>
using result_or_unwind_base = std::conditional_t<
    std::is_reference_v<Storage>,
    result_or_unwind_ref_base<Derived, Storage>,
    result_or_unwind_value_base<Derived, Storage>>;

// Shared awaitable logic for both ref and value storage.
template <typename Derived, typename Storage>
class result_or_unwind_crtp : public result_or_unwind_base<Derived, Storage> {
  using Base = result_or_unwind_base<Derived, Storage>;

  // `result<T>` has `error_or_stopped()`, `value_only_result` does not
  static constexpr bool kHasErrorOrStopped = requires {
    FOLLY_DECLVAL(Storage&&).error_or_stopped();
  };

 public:
  using Base::await_resume;
  using Base::Base;

  // A `result`-like coro is designed for "short-circuiting" -- it expects the
  // frame to be destroyed on suspend.  This marker lets its `await_transform`
  // accept **only** `or_unwind` awaitables.
  //
  // The coro return object lives on the caller (`result_promise_return`).  A
  // truly suspending `co_await`, e.g.  into `TaskWithExecutor<> f()`, would
  // immediately return to the caller with an uninitialized result.  Meanwhile,
  // `f()` could continue to run on another thread, potentially resuming the
  // result coroutine **after** the caller exited & destroyed its stack.  The
  // `return_value()` would then write into already-freed `*value_`.
  using or_unwind_awaitable = void;

  [[nodiscard]] bool await_ready() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  // Suspend into a `result<U>` coroutine.
  template <typename U>
  void await_suspend(result_promise_handle<U> h) noexcept { __builtin_trap() /* STUB: not implemented */; }

  // Suspend into a task-like coroutine (`now_task`, `Task`, etc.).
  //
  // NB: Do NOT support `AsyncGenerator` which also has `co_yield co_error`.
  // It doesn't abort the generator, a surprising semantic for `or_unwind`.
  template <typename Promise>
    requires requires(Promise p, coro::detail::TaskPromisePrivate priv) {
      p.continuationRef(priv);
    }
  auto await_suspend(std::coroutine_handle<Promise> h) noexcept { __builtin_trap() /* STUB: not implemented */; }

  // Bypass `co_viaIfAsync` / `withAsyncStack`: `or_unwind` is synchronous.
  friend auto co_viaIfAsync(
      const ExecutorKeepAlive<Executor>&, Derived r) noexcept { __builtin_trap() /* STUB: not implemented */; }
  // Conventionally, the first arg would be `cpo_t<co_withAsyncStack>`, but
  // that cannot be forward-declared.
  friend auto tag_invoke(
      const coro::detail::WithAsyncStackFunction&, Derived&& r) noexcept { __builtin_trap() /* STUB: not implemented */; }
};

// Aliases to reduce CRTP boilerplate in `or_unwind` specializations.
template <typename R>
using result_or_unwind = result_or_unwind_crtp<::folly::or_unwind<R>, R>;
template <typename R>
using result_or_unwind_owning =
    result_or_unwind_crtp<::folly::or_unwind_owning<R>, R>;

} // namespace detail
} // namespace folly

#endif // FOLLY_HAS_RESULT
