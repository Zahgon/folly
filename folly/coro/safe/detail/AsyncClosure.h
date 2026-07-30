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

#include <folly/coro/ValueOrFatal.h>
#include <folly/coro/safe/SafeTask.h>
#include <folly/coro/safe/detail/BindAsyncClosure.h>
#include <folly/detail/tuple.h>

#if FOLLY_HAS_IMMOVABLE_COROUTINES
FOLLY_PUSH_WARNING
FOLLY_DETAIL_LITE_TUPLE_ADJUST_WARNINGS

// DANGER: Do NOT touch this implementation without understanding the contract,
// at least at the level of the tl;dr in `safe/AsyncClosure.h`, and in full
// depth if you're changing `safe_alias` measurements.

namespace folly::coro::detail {

void async_closure_set_cancel_token(
    async_closure_private_t priv, auto&& arg, const CancellationToken& ctok) {
  if constexpr ( // DO NOT USE: for AsyncObject only
      requires { arg.privateHackSetParentCancelToken(arg, priv, ctok); }) {
    arg.privateHackSetParentCancelToken(arg, priv, ctok);
  } else if constexpr ( //
      requires {
        {
          arg.get_lref().setParentCancelToken(priv, ctok)
        } -> std::same_as<void>;
      }) {
    arg.get_lref().setParentCancelToken(priv, ctok);
  }
}

auto async_closure_make_cleanup_tuple(
    async_closure_private_t priv, auto&& arg, const exception_wrapper* err) {
  auto to_lite_tuple = []<typename T>(T task) {
    static_assert(
        value_only_awaitable_v<T> && std::is_void_v<semi_await_result_t<T>>,
        "`co_cleanup()` must return a value-only awaitable `void` coro. "
        "Change your return type to `value_or_fatal<Task<>>` and don't throw.");
    return lite_tuple::tuple{std::move(task)};
  };
  if constexpr (has_async_object_private_hack_co_cleanup<decltype(arg)>) {
    return arg.privateHack_co_cleanup(std::move(arg), priv, err);
  } else {
    using ArgT = typename std::remove_reference_t<decltype(arg)>::capture_type;
    if constexpr (has_async_closure_co_cleanup_with_error<ArgT>) {
      return to_lite_tuple(std::move(arg.get_lref()).co_cleanup(priv, err));
    } else if constexpr (has_async_closure_co_cleanup_error_oblivious<ArgT>) {
      return to_lite_tuple(std::move(arg.get_lref()).co_cleanup(priv));
    } else {
      return lite_tuple::tuple{};
    }
  }
}

template <typename T>
concept has_result_after_cleanup = requires(
    lift_unit_t<T> t, async_closure_private_t priv) {
  std::move(t).result_after_cleanup(priv);
};

template <bool AssertNoexcept, typename T>
  requires(!std::is_reference_v<T>)
auto async_closure_outer_coro_result(async_closure_private_t priv, T r) {
  if constexpr (has_result_after_cleanup<T>) {
    static_assert(
        !AssertNoexcept || noexcept(std::move(r).result_after_cleanup(priv)));
    return std::move(r).result_after_cleanup(priv);
  } else {
    static_assert(!AssertNoexcept || std::is_nothrow_constructible_v<T, T&&>);
    (void)priv;
    return r;
  }
}

template <
    bool SetCancelTok,
    typename ResultT,
    safe_alias OuterSafety,
    bool AssertNoexcept>
auto async_closure_make_outer_coro(
    async_closure_private_t priv, auto inner_mover, auto storage_ptr) {
  return lite_tuple::apply(
      [&](auto... reversed_noexcept_cleanups) {
        return async_closure_outer_coro<
            SetCancelTok,
            ResultT,
            OuterSafety,
            AssertNoexcept>(
            priv,
            // Doesn't downgrade safety, since movers are library-internal
            // "unsafe" types that don't expose the inner type's `safe_alias`.
            std::move(inner_mover),
            std::move(storage_ptr),
            // We don't require a `safe_task` for `co_cleanup` because the coro
            // cannot outlive the object (or `exception_ptr*`) it references.
            manual_safe_val(std::move(reversed_noexcept_cleanups))...);
      },
      // Contract: `co_cleanup()`s are awaited sequentially right-to-left, in
      // the reverse of the construction order.  All cleanups finish before any
      // of the destructors; those also run right-to-left.
      //
      // Implementation notes:
      //   - `bad_alloc` safety: make the tasks before awaiting the inner coro.
      //   - This "apply" is outside of `async_closure_outer_coro` because
      //     that saves us a coro frame allocation.
      lite_tuple::reverse_apply( // Merge `co_cleanup` tuples from all the args
          [&](auto&... args) {
            return lite_tuple::tuple_cat(async_closure_make_cleanup_tuple(
                priv, args, storage_ptr->inner_err_ptr())...);
          },
          storage_ptr->storage_tuple_like()));
}

// IMPORTANT: This must not allow unhandled exceptions to escape, since for
// noexcept-awaitable inner coros, the outer one is marked noexcept-awaitable.
template <
    bool SetCancelTok,
    typename ResultT,
    safe_alias OuterSafety,
    // This coro is value-only awaitable iff `async_closure_outer_coro_result`
    // is `noexcept`. But we don't want to restrict it for coros that are not
    // marked `value_or_fatal` -- this boolean toggles its "is noexcept"
    // asserts.
    bool AssertNoexcept,
    typename OuterResT =
        drop_unit_t<decltype(async_closure_outer_coro_result<AssertNoexcept>(
            std::declval<async_closure_private_t>(),
            std::declval<lift_unit_t<ResultT>&&>()))>>
std::conditional_t<
    OuterSafety >= safe_alias::closure_min_arg_safety,
    safe_task<OuterSafety, OuterResT>,
    now_task<OuterResT>>
async_closure_outer_coro(
    async_closure_private_t priv,
    auto inner_mover,
    auto storage_ptr,
    auto... reversed_noexcept_cleanups) {
  auto& inner_err = *storage_ptr->inner_err_ptr();
  if constexpr (kIsDebug) {
    inner_err.reset(); // Clear `BUG_co_cleanup_must_not_copy_error`
  }

  // Pass our cancellation token to args that want it for cleanup.  The user
  // code can throw -- e.g. `cancellation_token_merge()` may allocate.
  if constexpr (SetCancelTok) {
    const auto& ctok = co_await co_current_cancellation_token;
    inner_err = try_and_catch([&]() {
      lite_tuple::apply(
          [&](auto&&... args) {
            (async_closure_set_cancel_token(priv, args, ctok), ...);
          },
          storage_ptr->storage_tuple_like());
    });
  }

  // Await the inner task (unless some `setParentCancelToken` failed)
  Try<ResultT> res;
  if (!inner_err) {
    // NOTE: Here and below, assume that the semi-awaitable `co_viaIfAsync`
    // machinery for `Task` (or other `inner` type) is non-throwing.
    // I would love a `static_assert(noexcept(...))` to prove this, but that
    // requires plumbing `noexcept(noexcept(...))` annotations through more
    // of `ViaIfAsync.h`.
    res = co_await co_awaitTry(std::move(inner_mover)());
    if (res.hasException()) {
      inner_err = std::move(res.exception());
    }
  }

  // We took the cleanup tasks as a pack to let us await them without making an
  // extra coro frame.
  (co_await std::move(reversed_noexcept_cleanups.get()), ...);

  if (FOLLY_LIKELY(res.hasValue())) {
    if constexpr (std::is_void_v<ResultT>) {
      co_return;
    } else {
      co_return async_closure_outer_coro_result<AssertNoexcept>(
          priv, std::move(res).value());
    }
  } else if (FOLLY_LIKELY(res.hasException())) {
    co_yield co_error(std::move(inner_err));
  } else { // should never happen
    co_yield co_error(UsingUninitializedTry{});
  }
  (void)storage_ptr; // This param keeps the stored args alive
}

// E.g. maps <0, 2, 1, 0, 2> to <0, 2, 3, 3> -- see Test.cpp
template <auto Sum, auto...>
inline constexpr auto cumsum_except_last = vtag<>;
template <auto Sum, auto Head, auto... Tail>
inline constexpr auto cumsum_except_last<Sum, Head, Tail...> =
    []<auto... Vs>(vtag_t<Vs...>) {
      return vtag<Sum, Vs...>;
    }(cumsum_except_last<Sum + Head, Tail...>);

// When returned from `bind_captures_to_closure`, this wraps a coroutine
// instance.  This reconciles two goals:
//  - Let tests cover the `is_safe()` logic.
//  - `static_assert()` the closure's safety before releasing it.
//
// Closure safety checks follow the model of `SafeTask.h` -- and actually
// reuse most of that implementation by requiring the inner coro to be a
// `safe_task`.
//
// Note that we don't check whether the callable passed into `async_closure`
// is stateless, and we don't need to -- it is executed eagerly, and may be
// a coroutine wrapper.  The coro callable underlying the inner `safe_task`
// will have been verified to be stateless.
//
// Future: An `AsyncGenerator` closure flavor is possible, just think about
// safety assertions on the yielded type, and review
// https://fburl.com/asyncgenerator_delegation
template < // inner coro safety is measured BEFORE re-wrapping it!
    safe_alias OuterSafety,
    safe_alias InnerSafety,
    typename NoexceptWrap,
    typename OuterMover>
class async_closure_wrap_coro {
 private:
  OuterMover outer_mover_;

 protected:
  template <auto>
  friend auto bind_captures_to_closure(auto&&, auto);
  explicit async_closure_wrap_coro(OuterMover outer_mover)
      : outer_mover_(std::move(outer_mover)) { __builtin_trap() /* STUB: not implemented */; }

 public:
  // Don't allow closures with `unsafe*` args.
  static constexpr bool has_safe_args =
      (OuterSafety >= safe_alias::closure_min_arg_safety);

  // The reason we need `safe_task` here is that it have already detected any
  // by-reference arguments (impossible to detect otherwise), stateful
  // coros, and unsafe return types.
  static constexpr bool is_inner_coro_safe =
      (InnerSafety >= safe_alias::unsafe_closure_internal);

  // KEEP IN SYNC with `release_outer_coro`. Separate for testing.
  static consteval bool is_safe() { return {}; }

  // Delay the `static_assert`s so we can test `bind_captures_to_closure`
  // on unsafe inputs.
  auto release_outer_coro() && { __builtin_trap() /* STUB: not implemented */; }
};

// The compiler cannot deduce that `async_closure_outer_stored_arg` cannot
// occur when `storage_ptr` is `nullopt_t`.  This helper function just
// delays instantiation of `storage_ptr->`.
template <size_t Idx>
decltype(auto) get_from_storage_ptr(auto& p) { __builtin_trap() /* STUB: not implemented */; }

template <bool Debug = kIsDebug> // ODR safeguard
inline auto async_closure_default_inner_err() { __builtin_trap() /* STUB: not implemented */; }

template <auto Tag, size_t ArgI, size_t StoredI>
struct async_closure_backref_entry {
  static inline constexpr auto tag = Tag;
  static inline constexpr size_t arg_idx = ArgI;
  static inline constexpr size_t stored_idx = StoredI;
};

template <typename... Entries>
struct async_closure_backref_map : Entries... {};

template <auto Tag, size_t ArgI, size_t StoredI>
async_closure_backref_entry<Tag, ArgI, StoredI> async_closure_backref_get(
    async_closure_backref_entry<Tag, ArgI, StoredI>);

template <typename, size_t, typename T>
  requires(!std::is_lvalue_reference_v<T>)
struct async_closure_backref_populator {
  T&& operator()(capture_private_t, auto&, T&& t) const { __builtin_trap() /* STUB: not implemented */; }
};

template <typename ArgMap, size_t ArgI, typename Arg>
decltype(auto) async_closure_resolve_backref(
    capture_private_t priv, auto& tup, Arg&) { __builtin_trap() /* STUB: not implemented */; }

// Replace `"x"_id` backreferences in the args of `bind::capture_in_place` and
// `bind::capture_in_place_with` with `capture<T&>` references to the
// corresponding capture storage.
//
// Backrefs may ONLY point to capture storage -- any args moved into the inner
// coro are subject to unspecified destruction order, and so could not safely
// reference each other.  In principle, we could allow backrefs to
// `capture<T&>` refs being passed from the parent, but that adds complexity,
// and isn't very useful.
//
// We don't need an explicit "closure has outer coro" test, since the
// backref-population logic ONLY runs against stored args.
template <typename ArgMap, size_t ArgI, typename T, typename... Args>
  requires(requires(Args a) { a.folly_bindings_identifier_tag; } || ...)
struct async_closure_backref_populator<
    ArgMap,
    ArgI,
    bind_wrapper_t<folly::bind::detail::in_place_args_maker<T, Args...>>> {
  using BindWrap =
      bind_wrapper_t<folly::bind::detail::in_place_args_maker<T, Args...>>;
  auto operator()(capture_private_t priv, auto& tup, BindWrap&& bw) const { __builtin_trap() /* STUB: not implemented */; }
};

template <typename ArgMap, typename... Ts>
struct async_closure_storage {
  template <typename... StoredArgs> // no forwarding refs
  explicit async_closure_storage(capture_private_t priv, StoredArgs&&... sas)
      : inner_err_(async_closure_default_inner_err()),
        // Curly braces guarantee that in-place construction is left-to-right
        storage_tuple_{Ts{
            priv,
            async_closure_backref_populator<
                ArgMap,
                StoredArgs::arg_idx,
                decltype(sas.bindWrapper_)>{}(
                priv,
                // Here, we access `storage_tuple_` before it is constructed,
                // which emits an "uninitialized access" warning.  However,
                // this one is safe because:
                //   - lite_tuple constructs elements left-to-right
                //   - we check above that backrefs only point right-to-left
                //
                // clang-format off
                FOLLY_PUSH_WARNING
                FOLLY_GNU_DISABLE_WARNING("-Wuninitialized")
                storage_tuple_,
                FOLLY_POP_WARNING
                // clang-format on
                static_cast<StoredArgs&&>(sas)
                    .bindWrapper_)}...} { __builtin_trap() /* STUB: not implemented */; }

  // We go through getters so that `AsyncObject` can reuse closure machinery.
  // Note that we only need lvalue refs to the storage tuple, meaning that
  // returning a ref-to-a-tuple is as good as a tuple-of-refs here.
  // We return an rvalue ref for compatibility with the latter scenario.
  auto&& storage_tuple_like() { __builtin_trap() /* STUB: not implemented */; }
  auto* inner_err_ptr() { __builtin_trap() /* STUB: not implemented */; }

  // For `bad_alloc` safety, we must create the cleanup coros before awaiting
  // the inner coro.  This preallocated exception (which is passed to the
  // cleanup coros by-reference) further enables us to create the cleanup coros
  // before we even create the outer coro.  That avoids an extra coro frame
  // that would otherwise be need to await a cleanup tuple.
  exception_wrapper inner_err_;
  lite_tuple::tuple<Ts...> storage_tuple_;
};

template <size_t StorageI, typename Bs, bool DerefResult = false>
decltype(auto) async_closure_bind_inner_coro_arg(
    capture_private_t priv, Bs& bs, auto& storage_ptr) { __builtin_trap() /* STUB: not implemented */; }

template <typename, typename T>
struct with_tag {
  T value;
};

template <bool OnlyGetInnerCoroType, auto Cfg, typename BTup>
auto async_closure_inner_coro_and_storage(auto&& make_inner_coro, BTup& b_tup) { __builtin_trap() /* STUB: not implemented */; }

// Eagerly construct -- but do not await -- an `async_closure`:
//   - Resolve bindings.  For `emit_now_closure` this can  involve a tricky
//     dance with trying two different versions of bindings, as described
//     inside `async_closure_safeties_and_bindings`.
//   - Construct & store args for the user-supplied inner coro.
//   - For ensuring cleanup in the face of `bad_alloc`, pre-allocate the
//     outer task & `co_cleanup` tasks, if needed.
//   - Create the inner coro, passing it `capture` references, or -- if
//     there are no `co_cleanup` args and no outer coro -- quack-alike
//     owning wrappers.
//   - Marks the final user-facing task with the `safe_alias` that
//     describes the memory-safety of the closure's arguments.
//   - Returns the task inside a wrapper that statically checks the memory
//     safety of the return & `make_inner_coro` types when
//     `release_outer_coro()` is called.
//
// NB: Due to the "omit outer coro" optimization, `release_outer_coro()`
// will in some cases return a no-overhead wrapper around the coro returned
// by `make_inner_coro()`.
//
// Rationale: "Eager" is the only option matching user expectations, since
// regular coroutine args are bound eagerly too.  Implementation-wise, all
// `lang/bind/Bind.h` logic has to be resolved within the current statement,
// since the auxiliary reference-bearing objects aren't valid beyond that.
template <auto Cfg>
auto bind_captures_to_closure(auto&& make_inner_coro, auto safeties_and_binds) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly::coro::detail

FOLLY_POP_WARNING
#endif
