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

#include <compare>

#include <folly/coro/safe/BindCaptures.h>
#include <folly/coro/safe/Captures.h>
#include <folly/lang/SafeAlias.h>
#include <folly/lang/bind/Named.h> // See test `AsyncClosure.captureBackref`
#include <folly/lang/bind/NamedToStorage.h>

/// This header's `async_closure_safeties_and_bindings` implements the
/// argument-binding logic for `async_closure`.
///
/// Before reading further, make sure to get familiar with:
///   - `folly/lang/Bindings.md` for `bind::args` & friends.
///   - `docs/Captures.md` to understand the `capture` type wrappers, and the
///     safety upgrade/downgrade rules for passing them into closures.
/// In particular, know this distinction:
///   * "owned captures" look like `capture<V>`.  These are wrappers tied
///     to the closure whose `bind::capture()` created it. Note that a closure
///     with an outer coro will pass these as `capture<V&>` to the inner task.
///   * "capture references" are `capture<V&>` or `<V&&>, implicitly created
///     for the closure from any caller-provided `capture` (value or ref).
///
/// `async_closure` takes user-specified closure arguments as `bind::args`, an
/// immovable object with 1-expression lifetime.  This header plumbs them
/// through some transformations.  In opt builds, it is intended to be elided
/// by compiler's alias analysis (NB: this needs benchmarks & perhaps tweaks).
///
/// Every variant of `async_closure` invokes `..._safeties_and_bindings()`,
/// which does several jobs.  Here's a summary of the data flow:
///   * Figure out if the closure needs an outer coro, or if it can be elided.
///   * Measure the safety of the closure, as seen by its caller.  This uses
///     the safeties of the arguments **before** any transformations.
///   * Transform the arg tuple:
///       - Convert each entry of the `bind::args` into a `capture` ref (when
///         the caller gave us a `capture`), or one of 4 tag types
///         (`async_closure*_arg` or `async_closure*_self_ref_hack`).  The tag
///         types tells the `async_closure` implementation whether to store the
///         arg, and how to bind it to the inner closure.
///       - Figure out the storage type for each `bind::capture` binding using
///         `bind::bind_to_storage_policy`, to support `bind::in_place*`.
///       - Transform non-owned `capture`s via `to_capture_ref`.  Parents'
///         owned captures are implicitly passed by-ref; `after_cleanup_` refs
///         are "upgraded" if possible.  Docs in `Captures.md`.
///       - Apply special handling to the first argument when the closure runs
///         `FOLLY_INVOKE_MEMBER`.
///       - Other args are perfectly forwarded.
///   * Validate the user inputs and try to issue readable error messages.
///     Also check internal invariants.
///
/// After the validation & transformation, `detail/AsyncClosure.h` is
/// responsible for actually storing the args, and creating the coroutine.
///
/// ## Implementation glossary
///
/// This header classifies the bound arguments into a few categories:
///   * "owned capture" or just "own": Make a new `capture` whose storage (and
///     cleanup) belongs to this closure.
///       - These correspond to `async_closure_{inner,outer}_stored_arg`.
///       - If the closure is shared-cleanup, the safety of the new capture
///         is downgraded to `after_cleanup_ref`.
///       - The inner task sees a `capture` ref for closures with an outer
///         coro, and a `capture` value otherwise.
///   * "pass capture ref" or just "pass": A `capture` from the caller.
///       - These are passed as `capture<Ref>`, even if the input is a value.
///       - The inner coro may see upgraded safety relative to the caller.
///   * "regular arg": The easy / normal case -- simply bind a forwarding
///     reference from the caller to the inner coro.  The reference is dressed
///     in `async_closure_regular_arg`.
///   * "self-reference hack": See `async_closure_scope_self_ref_hack`.

#if FOLLY_HAS_IMMOVABLE_COROUTINES
FOLLY_PUSH_WARNING
FOLLY_DETAIL_LITE_TUPLE_ADJUST_WARNINGS

// Future: If this is used anywhere else, move it to `BindCapturesToStorage.h`.
//
// We extended `bind::ext::bind_info_t` with `capture_kind`, so we must
// explicitly specialize `bind_to_storage_policy`.  We reuse the standard
// rules.  Custom `capture` binding logic lives in `BindAsyncClosure.h`.
namespace folly::bind::ext {
template <auto BI, typename BindingType>
  requires std::same_as< // Written as a constraint to prevent object slicing
      decltype(BI),
      ::folly::bind::detail::capture_bind_info_t>
class bind_to_storage_policy<binding_t<BI, BindingType>> {
 private:
  using standard =
      bind_to_storage_policy<binding_t<bind_info_t{BI}, BindingType>>;

 public:
  using storage_type = typename standard::storage_type;
  using signature_type = typename standard::signature_type;
};
} // namespace folly::bind::ext

namespace folly::coro {
class AsyncObject;
class AsyncScopeSlotObject;
template <typename, size_t>
class safe_async_scope_context_proxy;
template <typename>
class AsyncObjectNonSlotPtr;
} // namespace folly::coro

namespace folly::coro::detail {

template <safe_alias... Vs>
constexpr safe_alias vtag_least_safe_alias(vtag_t<Vs...>) { return {}; }

//
// There are 4 tag types here, which all quack the same interface:
//   * `storage_type`: For storing "owned captures", but also for measuring
//     "caller's point-of-view" safety of regular args.
//   * `bindWrapper_`: A `bind_wrapper_t<T>`, which is literally just `T` but
//     preserving the value category even for references.  It has either the
//     forwarding reference or the value being bound.  Note that `T` is not
//     necessarily related to `storage_type` -- for in-place construction, it
//     is a "maker", which is implicitly-convertible to the `storage_type`.
//
// There's also 5th case without a tag type -- when passing capture refs,
// `async_closure_safeties_and_bindings()` simply emits an unwrapped `capture`,
// and `AsyncClosure.h` detects it via `is_any_capture<Bs>`.
//
// The goal is that none of the 5 cases instantiate any storage, or call
// copy/move constructors until the final moment, when we either:
//   - pass the arg to the inner coro, or
//   - store it in the outer coro's `unique_ptr<tuple<>>` of owned captures.
//

// This is just a fancy forwarding reference, never a value.
template <typename Storage, typename BindWrapper>
struct async_closure_regular_arg {
  using storage_type = Storage;
  BindWrapper bindWrapper_;
};

// Use `is_base_of` since `instantiation_of` cannot handle no-type templates
class async_closure_outer_stored_arg_base {};
template <typename T>
concept is_async_closure_outer_stored_arg =
    std::is_base_of_v<async_closure_outer_stored_arg_base, T>;

// For a given closure, all `_stored_arg` tags are going to be of one flavor.
// With an outer coro, we capture info required to resolve backrefs.  Also, the
// "has outer coro" decision isn't exported in any way besides the "inner" vs
// "outer" stored arg type.  If useful, we could easily refactor this to be one
// `_owned_capture` tag type, and branch on `has_outer_coro` in
// `AsyncClosure.h`.  Reworking things this way would make it possible to have
// an outer coro without storage, which might be needed if someone has a
// legitimate use-case for captures that define `setParentCancelToken()` or
// `setParentExecutor()` without defining `co_cleanup()` (dubious!).
template <is_any_capture Storage, typename BindWrapper, size_t ArgI, auto Tag>
struct async_closure_outer_stored_arg : async_closure_outer_stored_arg_base {
  using storage_type = Storage;
  constexpr static inline size_t arg_idx = ArgI;
  constexpr static inline auto tag = Tag;
  BindWrapper bindWrapper_;
};
template <is_any_capture Storage, typename BindWrapper>
struct async_closure_inner_stored_arg {
  using storage_type = Storage;
  BindWrapper bindWrapper_;
};

// ## Why does this `self_ref_hack` type even exist?
//
// To avoid synchronization costs, `folly::coro` async scopes disallow `add()`
// after `joinAsync()` has completed (violating this is UB).  However, it is
// always safe to call `add()` on an async scope from a task running on that
// **same** scope, even if `joinAsync()` has already started. This is because
// any active scope awaitable prevents its `joinAsync()` from completing.
//
// Unfortunately, though it would be safe, you cannot directly pass an
// `async_arg_cleanup<Scope&>` ref (`shared_cleanup` safety) into a closure
// being scheduled on the SAME async scope (needs `>= co_cleanup_safe_ref`).
// That's because at compile-time, we cannot tell if the "scope being scheduled
// on" is the same as "the scope being referenced".
//
// Moreover, "pass a ref to the current scope" is the ONLY case that is always
// safe [1].  Otherwise, the closure with the scope ref could run `add()` when
// the (other) scope that it references had already been cleaned up.
//
// [1] Future: Thanks to `co_cleanup` ordering, it may later be feasible to
// allow scopes that are passed later (cleaned up earlier) to reference those
// that are passed earlier (cleaned up later).
//
// ## How does `self_ref_hack` help allow safe self-references for scopes?
//
// The solution is to introduce `scheduleScopeClosure()`, which acts just like
// `schedule(async_closure())`, but prepends an "implicit scope parameter" to
// the user-supplied `bind::args{}`.
//
// This implicit param is `self_ref_hack`, which is handled specially inside
// `detail/AsyncClosure*`.  As a result, the user's inner task gets a
// `co_cleanup_capture<Scope&>` as its first argument.
//
// Analogously, `AsyncObject::scheduleSelfClosure()` uses this mechanism to
// allow sub-closures to safely reference the `Slot` of the object, which
// contains the "current" async scope.
//
// ## Why are all aspects of `self_ref_hack` protected?
//
// This is NOT safe to use in other settings, because:
// (1) We instantiates a new `capture` ref from a bare reference, bypassing the
//     usual lifetime safety checks.
// (2) This `ref_hack` object is deliberately excluded from the final
//     `async_closure`'s safety accounting -- it only affects the
//     `shard_cleanup` downgrade.
// Both of these are ONLY okay because the sub-closure's own scope outlives it.
template <typename Storage, typename BindWrapper>
struct async_closure_scope_self_ref_hack {
  using storage_type = Storage;

 protected:
  template <size_t, typename Bs, bool>
  friend decltype(auto) async_closure_bind_inner_coro_arg(
      capture_private_t, Bs&, auto&);
  template <typename, size_t>
  friend class folly::coro::safe_async_scope_context_proxy;
  friend class folly::coro::AsyncScopeSlotObject;
  // The innards are `protected`, since `transform_binding` lets this be
  // supplied from outside the closure machinery.  Any new client being
  // added here must think THOROUGHLY about the risks in the class docblock!
  explicit async_closure_scope_self_ref_hack(BindWrapper b)
      : bindWrapper_(std::move(b)) { __builtin_trap() /* STUB: not implemented */; }
  BindWrapper bindWrapper_;
};

struct binding_helper_cfg {
  bool is_shared_cleanup_closure;
  bool has_outer_coro;
  bool in_safety_measurement_pass;
  constexpr auto operator<=>(const binding_helper_cfg&) const = default;
};

template <typename Binding, auto Cfg, size_t ArgI>
class capture_binding_helper;

struct capture_ref_measurement_stub {};

// This helper class only has static members.  It exists only so that the
// various functions can share some type aliases.
template <
    std::derived_from<bind::ext::bind_info_t> auto BI,
    typename BindingType,
    auto Cfg,
    size_t ArgI>
class capture_binding_helper<bind::ext::binding_t<BI, BindingType>, Cfg, ArgI> {
 private:
  // A constraint on the template would make forward-declarations messy.
  static_assert(std::is_same_v<decltype(Cfg), binding_helper_cfg>);

  using category_t = bind::ext::category_t;
  using ST = typename bind::ext::bind_to_storage_policy<
      bind::ext::binding_t<BI, BindingType>>::storage_type;
  using UncvrefST = std::remove_cvref_t<ST>;

  // "Pass capture ref" validation.  Here, `ST` is either a value or a
  // reference `capture`.  `RetST` is the `capture<Ref>` for the inner task.
  //
  // There is no "business logic" here.  This only documents the possible data
  // flows, `static_assert`s a few common user errors for better compiler
  // messages, and refers to the relevant unit tests.
  template <typename RetST>
  static constexpr void static_assert_passing_capture() { }

  template <typename T>
  static constexpr auto store_as(auto bind_wrapper) { return {}; }

  // "owned capture": The closure creates storage for `bind::capture()` bindings
  static constexpr auto store_capture_binding(auto bind_wrapper) { return {}; }

  template <typename>
  static inline constexpr bool is_supported_capture_bind_info_v = false;

  template <>
  inline constexpr bool
      is_supported_capture_bind_info_v<bind::detail::capture_bind_info_t> =
          true;

  // Future: Right now, we only check that `"x"_id = ` tags are unique at time
  // of use, and this only applies for stored captures.  But, from a pure "code
  // quality" point of view, it would be reasonable to demand that all tags are
  // unique, and that they are all used.  This could be done either as a linter
  // or in this file, at some compile-time cost.
  template <auto Tag>
  static inline constexpr bool is_supported_capture_bind_info_v<
      bind::ext::named_bind_info_t<Tag, bind::detail::capture_bind_info_t>> =
      true;

 public:
  // Transforms the binding as per the file docblock, returns a new binding.
  // (either one of the 4 tag types above, or `capture<Ref>`)
  static constexpr auto transform_binding(auto bind_wrapper) { return {}; }
};

// See `vtag_safety_of_async_closure_args` for the docs.
// NB: As a nested lambda, this breaks on clang-17 due to compiler bugs.
template <bool ParentViewOfSafety, typename T>
auto vtag_safety_of_async_closure_arg() { __builtin_trap() /* STUB: not implemented */; }

// Returns a vtag of `safe_alias_v` for the storage type of the args that
// did not come from `store_capture_binding`.
//
// We have to special-case the stored ones because `Captures.h` marks the
// `capture` wrappers for on-closure stored values `unsafe` to discourage users
// from moving them from the original closure.  And, the wrappers themselves
// check the safety of the underlying type (via `capture_safety`).
//
// The doc in `scheduleScopeClosure()` justifies why our first call to this
// function includes `ref_hack` args in the measurement (we want the
// closure's own args downgraded to `after_cleanup_ref` safety), but not in
// the second (we don't want the emitted `safe_task` to be knocked down to
// `shared_cleanup` safety, since that would make it unschedulable).
template <bool ParentViewOfSafety, typename TransformedBindingList>
constexpr auto vtag_safety_of_async_closure_args() { return {}; }

template <typename BindingT>
constexpr bool capture_needs_outer_coro() { return {}; }

struct async_closure_bindings_cfg {
  bool force_outer_coro;
  bool emit_now_task;
  bool is_invoke_member;
};

// For `is_invoke_member` closures, we must run an additional lifetime-safety
// check.  For convenience, we also implicitly wrap the first argument with
// `bind::capture` when that's the obviously right choice.
template <async_closure_bindings_cfg Cfg>
struct async_closure_invoke_member_bindings {
  constexpr auto operator()(tag_t<>) { return {}; }
  template <auto BI0, typename BT0, auto... BI, typename... BT>
  constexpr auto operator()(
      tag_t<bind::ext::binding_t<BI0, BT0>, bind::ext::binding_t<BI, BT>...>) { return {}; }
};

template <safe_alias ParentView, bool ArgsForceSharedCleanup>
struct async_closure_arg_safety {
  static inline constexpr auto parent_view = ParentView;
  static inline constexpr auto args_force_shared_cleanup =
      ArgsForceSharedCleanup;
};

// Converts forwarded arguments to bindings, figures out the storage policy
// (outer coro?, shared cleanup?), and applies `transform_bindings` to compute
// the final storage & binding outcome for each argument.  The caller should
// create an outer coro iff the resulting `tuple` contains at least one
// `async_closure_outer_stored_arg`.
//
// Returns a 3-tuple:
// [0] `async_closure_arg_safety`, see `vtag_safety_of_async_closure_arg()`
// [1] A tuple `transform_bindings()` outputs, containing:
//       binding OR async_closure_{inner,outer}_stored_arg, ...
//     This tuple is always used by `bind_captures_to_closure`, at least for
//     type computations, if not for creating the actual inner coro.  It is
//     computed as if the closure's shared-cleanup behavior were fully
//     determined by the bound args we see here.
// [2] Either `nullptr`, OR a tuple of `transform_bindings()` outputs identical
//     to [1], except that shared-cleanup is force-enabled.  This tuple is only
//     computed for the cases when `bind_captures_to_closure` would use it.
//
// NB: It's fine for this implementation detail to take `BoundArgs` by-ref
// because `async_closure` & friends took them by value.
template <async_closure_bindings_cfg Cfg, typename BoundArgs>
constexpr auto async_closure_safeties_and_bindings(BoundArgs&& bargs) { return {}; }

} // namespace folly::coro::detail

FOLLY_POP_WARNING
#endif
