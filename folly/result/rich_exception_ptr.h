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

#include <folly/Portability.h> // FOLLY_HAS_RESULT
#include <folly/lang/Exception.h>
#include <folly/result/detail/rich_exception_ptr_storage.h>
#include <folly/result/rich_error_base.h>

#if FOLLY_HAS_RESULT

namespace folly {

struct OperationCancelled;

template <typename, typename, auto...>
class immortal_rich_error_t;

namespace detail {

// This is in `detail` since it's an opt-build fallback for a debug-fatal.
struct bad_result_access_error : public std::exception {};

// Stub types that will be replaced by integrations with other folly/ types.
//
// Will be replaced by real types from OperationCancelled.h, which will both
// derive from `OperationCancelled`.
struct StoppedNoThrow {}; // NOT an `std::exception`
struct StoppedMayThrow : std::exception {
  const char* what() const noexcept override { __builtin_trap() /* STUB: not implemented */; }
};
// Will be replaced by the real types that are currently in Try.h
struct StubUsingUninitializedTry : std::exception {};
struct StubTryException : std::exception {};

// Free function to get a singleton exception_ptr for bad_result_access
const std::exception_ptr& bad_result_access_singleton();

template <typename T>
using detect_folly_detail_base_of_rich_error =
    typename T::folly_detail_base_of_rich_error;

// Tag types for non-public `rich_exception_ptr` interfaces
struct force_slow_rtti_t {};
struct try_rich_exception_ptr_private_t {};

// Passkey for `rich_exception_ptr::format_to` optimization.
// Lets `rich_error_base.cpp` skip a redundant maybe-RTTI "is rich?" check.
class format_to_skip_rich_t {
  friend class ::folly::rich_error_base;
  friend class ::folly::rich_exception_ptr;
  bool skip_;
  explicit format_to_skip_rich_t(bool skip) : skip_(skip) { __builtin_trap() /* STUB: not implemented */; }

 public:
  format_to_skip_rich_t() : skip_(false) { __builtin_trap() /* STUB: not implemented */; }
};

template <typename Derived, typename B>
// `protected` inheritance keeps the members of the storage classes as
// implementation details, while allowing the derived `rich_exception_ptr`
// (which is `final`) to access them for out-of-line member functions.
class rich_exception_ptr_impl : protected B {
 protected:
  // Make unused code dead, while verifying that small-value code paths compile.
  static constexpr bool kImplementsSmallValue = false;

  constexpr const detail::immortal_exception_storage* get_immortal_storage()
      const { return {}; }

 private:
  // This allows comparing REPs with different storage.  Only tests need it,
  // since they explicitly cover both "separate" and "packed" storage, whereas
  // `underlying_ptr()` always uses the default storage.
  template <typename, typename>
  friend class rich_exception_ptr_impl;

  using typename B::bits_t;

  constexpr void set_immortal_storage_and_bits(
      const detail::immortal_exception_storage* p, typename B::bits_t bits) { }

  // Future: Could implement this overload via `folly::copy()`, if you find
  // that `extract_exception_ptr` always optimizes away.
  void assign_owned_eptr_and_bits(
      const std::exception_ptr& ep, typename B::bits_t bits) { __builtin_trap() /* STUB: not implemented */; }

  void assign_owned_eptr_and_bits(
      std::exception_ptr&& ep, typename B::bits_t bits) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Ex>
  consteval static void assert_operation_cancelled_queries() { }

  template <typename MaybeConstEx>
  MaybeConstEx* get_exception_from_nothrow_oc() const { __builtin_trap() /* STUB: not implemented */; }

  template <typename MaybeConstEx>
  MaybeConstEx* get_exception_from_owned_eptr() const { __builtin_trap() /* STUB: not implemented */; }

  static constexpr auto with_underlying_impl(auto* me, auto fn)
      -> decltype(fn(me));

  // Calls `fn` with the underlying exception, bypassing any stack of epitaph
  // wrappers that `this` might represent, and returns the result.
  //
  // Note that `fn` must be generic, ready to accept either of:
  //   - The `rich_exception_ptr_impl<...>` sliced from `rich_exception_ptr`
  //     (default params!) returned by `rich_error_base::underlying_error()`, or
  //   - ... this `rich_exception_ptr_impl*`, if that's a different type.
  constexpr decltype(auto) with_underlying(auto fn) const { }
  constexpr decltype(auto) with_underlying(auto fn) { }

  // Pre-condition: `rich_exception_ptr` is in any valid state.
  //
  // Post-condition: Any stored owned object (i.e. eptr) is destructed, and
  // all member vars of the object are in an undefined state.  To reuse it,
  // they must be re-set as-if constructing it from scratch.
  constexpr void destroy_owned_state_and_bits_caller_must_reset() { }

  // IMPORTANT: Must not read `this`, it may be after-dtor, or before-ctor
  constexpr void copy_unowned_pointer_sized_state(
      const rich_exception_ptr_impl& other) { }

  // IMPORTANT: Must not read `this`, it may be after-dtor, or before-ctor
  constexpr void copy_from_impl(const rich_exception_ptr_impl& other) { }

  constexpr void make_moved_out(bits_t bits) { }

  // IMPORTANT: Must not read `this`, it may be after-dtor, or before-ctor
  constexpr void move_from_impl(rich_exception_ptr_impl&& other) noexcept { }

  // Must call via `with_underlying()` -- code that rethrows may target `catch`,
  // so the only right behavior is to drop epitaph wrappers.
  template <bool PartOfTryImpl> //  `true` only when called from `Try.h`.
  [[noreturn]] void throw_exception_impl() const { __builtin_trap() /* STUB: not implemented */; }

  // Call ONLY after handling owned-eptr in `to_exception_ptr_...()`
  template <bool PartOfTryImpl> //  `true` only when called from `Try.h`.
  std::exception_ptr to_exception_ptr_non_owned(bits_t bits) const { __builtin_trap() /* STUB: not implemented */; }

  template <bool PartOfTryImpl> //  `true` only when called from `Try.h`.
  std::exception_ptr to_exception_ptr_copy() const { __builtin_trap() /* STUB: not implemented */; }

  template <bool PartOfTryImpl> //  `true` only when called from `Try.h`.
  std::exception_ptr to_exception_ptr_move() { __builtin_trap() /* STUB: not implemented */; }

  template <typename D1, typename B1, typename D2, typename B2>
  static constexpr bool immortal_compares_equal(
      // `B1` & `B2` may differ, see `operator==` and `compare_equal`
      const rich_exception_ptr_impl<D1, B1>* immortal,
      const rich_exception_ptr_impl<D2, B2>* other,
      bits_t other_bits) { return {}; }

  // Must call via `with_underlying()` -- we want to compare the innermost
  // exception, ignoring epitaph wrappers.
  template <typename D1, typename B1, typename D2, typename B2>
  static constexpr bool compare_equal(
      const rich_exception_ptr_impl<D1, B1>* lp,
      // The doc of `operator==` explains the argument asymmetry.
      const rich_exception_ptr_impl<D2, B2>* rp) { return {}; }

 protected:
  // Implementation for `rich_exception_ptr::from_exception_ptr_slow`.
  //
  // Future: This sets to "unknown type" to avoid doing RTTI eagerly.  In
  // theory, our mutable getters could update `bits_` opportunistically.
  rich_exception_ptr_impl(force_slow_rtti_t, std::exception_ptr&& e) { __builtin_trap() /* STUB: not implemented */; }

  template <typename, typename, auto...>
  friend class folly::immortal_rich_error_t;

  // Used only by `immortal_rich_error`.  IMPORTANT: In any new use, address
  // the pointer slicing risk flagged in the `IS_RICH_ERROR_BASE_...` docblock.
  // `consteval` guarantees `p` is immortal.
  template <typename Ex>
  consteval rich_exception_ptr_impl(
      const Ex* ex, const detail::immortal_exception_storage* p) { }

 public:
  constexpr ~rich_exception_ptr_impl() { return {}; }

  /// The default-constructed state is like an empty `std::exception_ptr`
  constexpr rich_exception_ptr_impl() { }

  /// Construct in a sigil state. See `private_rich_exception_ptr_sigil`.
  template <private_rich_exception_ptr_sigil S>
  explicit rich_exception_ptr_impl(vtag_t<S>) { __builtin_trap() /* STUB: not implemented */; }

  /// Check for a specific sigil state. See `private_rich_exception_ptr_sigil`.
  template <private_rich_exception_ptr_sigil S>
  [[nodiscard]] constexpr bool has_sigil() const noexcept { return {}; }

  /// This constructor makes an "owning" `rich_exception_ptr`.
  ///
  /// Future: When needed, in-place construct from a callable, via either of:
  ///   rich_exception_ptr rep{std::in_place_type<Ex>, ...}
  ///   auto rep = rich_exception_ptr::make_with([](){ return Ex{...}; });
  ///
  /// On supported platforms, this is FAR more efficient than throw-and-catch.
  /// Still, construction allocates, and copy/destroy perform atomic ops.
  ///
  /// For a cheap-to-make and cheap-to-copy "immortal" exception ptr, see
  /// `immortal_rich_error.h`.
  ///
  /// IMPORTANT NOTE: We do NOT want users to construct `rich_exception_ptr`
  /// from type-erased `std::exception_ptr` or `folly::exception_wrapper`,
  /// because that would break RTTI-avoidance optimizations in `result` code.
  template <std::derived_from<std::exception> Ex>
  explicit rich_exception_ptr_impl(Ex ex) { __builtin_trap() /* STUB: not implemented */; }

  /// Copy constructor & assignment
  constexpr rich_exception_ptr_impl(const rich_exception_ptr_impl& other) { }
  rich_exception_ptr_impl& operator=(const rich_exception_ptr_impl& other) { __builtin_trap() /* STUB: not implemented */; }

  /// Move constructor & assignment
  constexpr rich_exception_ptr_impl(rich_exception_ptr_impl&& other) noexcept { }
  rich_exception_ptr_impl& operator=(rich_exception_ptr_impl&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

  // AVOID.  Prefer `rich_exception_ptr{YourErr{}}`, since knowing the type
  // statically can avoid RTTI for `rich_error.h` types, and can speed up
  // `result<T>::has_stopped()`.
  //
  // Pass by-&& because `std::exception_ptr` isn't always efficiently movable,
  // and we have a workaround for this.
  static Derived from_exception_ptr_slow(std::exception_ptr&& e) { __builtin_trap() /* STUB: not implemented */; }

  // PRIVATE, not for end users -- the non-stub type will be in `detail`.
  // Users will instead use `co_yield co_stopped_nothrow` in coros.
  explicit rich_exception_ptr_impl(StoppedNoThrow) { __builtin_trap() /* STUB: not implemented */; }

  /// Throws the innermost exception, ignoring epitaph wrappers.
  ///
  /// Precondition: Contains a nonempty exception.  Terminates on empty
  /// `exception_ptr`, on invalid internal state.  Small-value is debug-fatal.
  [[noreturn]] void throw_exception() const { __builtin_trap() /* STUB: not implemented */; }
  // PRIVATE TO `Try`: `throw_exception()` with slight behavior differences.
  [[noreturn]] void throw_exception(try_rich_exception_ptr_private_t) const { __builtin_trap() /* STUB: not implemented */; }

  /// Returns the `std::exception_ptr` for the innermost exception, DISCARDING
  /// epitaph wrappers.
  ///
  /// Overload differences:
  ///   - `const&` copies the inner eptr (cost: an atomic refcount increment).
  ///   - `&&` moves the inner eptr, destroys any epitaph wrappers, and
  ///     leaves `this` in a moved-out, empty eptr state.
  ///
  /// Precondition: Contains an exception, or empty eptr (debug-fatal otherwise)
  [[nodiscard]] std::exception_ptr to_exception_ptr_slow() const& { __builtin_trap() /* STUB: not implemented */; }
  [[nodiscard]] std::exception_ptr to_exception_ptr_slow() && { __builtin_trap() /* STUB: not implemented */; }
  // PRIVATE TO `Try`: `to_exception_ptr_slow()` with edge case differences.
  [[nodiscard]] std::exception_ptr to_exception_ptr_slow(
      try_rich_exception_ptr_private_t) const& { __builtin_trap() /* STUB: not implemented */; }
  [[nodiscard]] std::exception_ptr to_exception_ptr_slow(
      try_rich_exception_ptr_private_t) && { __builtin_trap() /* STUB: not implemented */; }

  /// Returns `true` when both `lhs` and `rhs`...
  ///  - ... point at the same underlying exception, per the details below.
  ///  - ... occur in the `Try` implementation, and both contain empty `Try`
  ///        (similarly for other non-user-observable sigils)
  ///
  /// When `lhs` and `rhs` are both representable as eptrs, we compare the
  /// underlying exception object **pointers** -- ignoring epitaph wrappers.
  ///
  /// Caveat 1: If the same `immortal_rich_error<...>::ptr()` is instantiated
  /// in multiple DSOs, then you may end up with multiple copies of the
  /// underlying error, and their pointers will compare unequal.  To stop this,
  /// pick a single link unit to instantiate your `immortal_rich_error`, and
  /// expose only the `rich_exception_ptr` via the corresponding header.
  ///
  /// Caveat 2: Since `std::exception_ptr` isn't `constexpr`, an immortal rich
  /// errors lazily makes an eptr singleton once needed.  Actually, there are
  /// two singletons -- immutable & mutable -- for reasons discussed on
  /// `get_outer_exception()`.  It is worth knowing that `operator==` can
  /// compare an "owned eptr" with the mutable singleton of a "immortal rich
  /// error".  This will happen, for example, if you copy
  /// `to_exception_ptr_slow`:
  ///
  ///   auto rep1 = immortal_error<YourErr>::get();
  ///   auto rep2 = rich_exception_ptr::from_exception_ptr_slow(
  ///       rep.to_exception_ptr_slow());
  ///   assert(rep1 == rep2);
  ///
  /// The immutable singleton is never exposed as an eptr, so the 2-singleton
  /// inconsistency is not observable via this `operator==`.
  template <typename D2, typename B2>
  friend constexpr inline bool operator==(
      const rich_exception_ptr_impl& lhs,
      // The template setup is asymmetric, but the implementation should anyhow
      // be symmetric in lhs & rhs, so I don't expect issues from that.
      //
      // Besides symmetry, the key implementation constraint is NEVER to
      // use the union members or `bits_`.  Always, use the base-independent
      // accessors -- this is required to support cross-base comparison.
      //
      // Note that this doesn't allow cross-value comparisons YET, just like
      // `folly::result`, but this can be extended to follow `std::expected`.
      const rich_exception_ptr_impl<D2, B2>& rhs) { return {}; }

  // Like `folly::get_exception<Ex>()`, but accesses the actual outermost
  // exception, even if it's wrapping another one -- instead of walking to the
  // underlying error.
  //
  // CAREFUL: The type of this exception is different from whatever error
  // actually occurred, see `epitaph.h` for the most common example.
  //
  // This is used by `rich_error_base::format_to` to walk the epitaph stack.
  template <typename Ex>
  constexpr Ex const* get_outer_exception() const noexcept
      [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    assert_operation_cancelled_queries<Ex>();
    bits_t bits = B::get_bits();
    if (B::IS_IMMORTAL_RICH_ERROR_OR_EMPTY_eq == bits) {
      if (!get_immortal_storage()) {
        return nullptr; // empty eptr
      }

      // The goal of the branches below is to hide from the end user that
      // (until C++26) `rich_error<UserBase>` cannot be `constexpr`, and thus
      // `immortal_ptr_` is `immortal_rich_error_storage<UserBase>`.
      //
      // So, the below tests for `folly_detail_base_of_rich_error` (2nd) and
      // `std::exception` (1st) aren't just optimizations, we need them to
      // correctly query `Ex` types that derive from `std::exception`.
      //
      // Internally, both `get_immortal_storage()->as_immutable_*` calls
      // instantiate an immortal singleton of `rich_error<UserBase>` with a
      // copy of the `constexpr` instance of `UserBase`.
      if constexpr (std::is_same_v<const std::exception, const Ex>) {
        return get_immortal_storage()->as_immutable_std_exception();
      }

      const rich_error_base* immortal_ptr =
          get_immortal_storage()->immortal_ptr_;

      // WATCH OUT: The `rich_error<Err>` part of this "fast path" logic is NOT
      // best-effort, but mandatory, see the prior comment.
      //
      // The "exact type" tests below can never pass if `Ex` isn't related to
      // `rich_error_base` (e.g.  `std::runtime_error`), and the `static_cast`
      // won't even compile.
      if constexpr (std::derived_from<Ex, rich_error_base>) {
        // Querying for `rich_error<Err>`?
        if constexpr (is_detected_v<
                          detect_folly_detail_base_of_rich_error,
                          Ex>) {
          // Querying for `rich_error<Err>` when the immortal has `Err`.
          if (&typeid(Ex) == get_immortal_storage()->rich_error_leaf_type_ ||
              // We MUST fall back to the slower comparison of `type_info`
              // objects, since in multi-DSO programs, there may exist multiple
              // `type_info` pointers for the same type.
              typeid(Ex) == *get_immortal_storage()->rich_error_leaf_type_) {
            return static_cast<const Ex*>(
                get_immortal_storage()->as_immutable_leaf_rich_error());
          }
          // Since we compared `type_info`s (and not just pointers), there's no
          // need to fall back to `dynamic_cast` -- `rich_error<>` is final.
          return nullptr;
        } else { // Querying for non-leaf (abstract) `Ex`...
          // Querying for `Ex` when the immortal stores `Ex`.
          //
          // Best-effort "fast path" to avoid RTTI when the query type exactly
          // matches the stored type.  This optimization may fail in multi-DSO
          // code (where many copies of the same `type_info` may exist at
          // different addresses).  Like `exception_ptr_get_object_hint`, this
          // gives a nice speedup for the common case.
          //
          // Only compare pointers, not `type_info` -- falling back to
          // `dynamic_cast` will do that part anyway.
          //
          // Future: Neither this branch, nor the `get_mutable_exception` one
          // uses `Ex::folly_get_exception_hint_types`, since the "exact type"
          // checks take care of the common case.  Implementing hint support is
          // possible, but first we need a use-case where it matters.
          if (&typeid(Ex) == get_immortal_storage()->user_base_type_) {
            return static_cast<const Ex*>(immortal_ptr);
          }
        }
      }
      // Fallback. Cheap & RTTI-free only when `Ex == rich_error_base`.
      //
      // Future: See `docs/future_fast_rtti.md` for how to avoid RTTI entirely.
      //
      // Future: If we do later support non-rich immortals, keep in mind that
      // `dynamic_cast` only works when the pointed-to expression is
      // polymorphic -- deriving from `std::exception` or `rich_error_base` is
      // fine.  We may require one of these bases for immortals.
      return dynamic_cast<const Ex*>(immortal_ptr);
    } else if (B::OWNS_EXCEPTION_PTR_and & bits) {
      return get_exception_from_owned_eptr<const Ex>();
    } else if (B::NOTHROW_OPERATION_CANCELLED_eq == bits) {
      return get_exception_from_nothrow_oc<const Ex>();
    }
    // The remaining bit states are not exceptions, so `nullptr` is a good
    // match for `folly::get_exception(result<T>)` semantics.
    B::debug_assert(
        "const get_outer_exception unexpected bits",
        B::SIGIL_eq == bits || B::SMALL_VALUE_eq == bits);
    return nullptr;
  }

  /// See docs on the `const` overload of `get_outer_exception<Ex>()`.  The
  /// mutable one mainly exists to implement `folly::get_mutable_exception<>()`.
  ///
  /// IMPORTANT: For immortal errors, there is no read-after-write consistency
  /// in the sense that you might expect.  Rather, this returns a pointer into
  /// a mutable, immortal singleton of `rich_error<UserBase>` that is
  /// completely separate from the one that the `const` overload accesses.
  ///
  /// ## Why don't you have ONE read/write singleton for immortals?
  ///
  /// We could, but it would broadly add cost for a use-case that shouldn't
  /// really come up.  If your edge-case usage relies on mutable access to an
  /// immortal, you're probably aware of this gotcha, and can arrange to
  /// call `get_mutable_exception` or the non-`const` overload of
  /// `get_outer_exception` where it matters.
  ///
  /// Here's a closer look at the downsides of a 1-singleton implementation:
  ///   - `get_exception<UserBase>()` & `get_exception<rich_error<UserBase>>()`
  ///     must access the same instance.  To achieve this, immortals would need
  ///     a mutable pointer to redirect from the constexpr `UserBase` to the
  ///     immortal singleton, as soon as the first mutable access happens.
  ///   - This pointer needs to be a relaxed read / relaxed write atomic,
  ///     which, while not very costly, adds indirection.  This also implies a
  ///     second indirection, for a virtual `immortal_ptr()` instead of the
  ///     current `immortal_ptr_`.  Finally, there'd be an extra branch.  The
  ///     expected extra cost is 3-5ns without memory contention, which is as
  ///     much as the current `get_rich_error()` latency.
  ///   - A further plus for the current 2-singletons implementation is that
  ///     it’s technically possible to avoid the atomic-increment cost of
  ///     `to_exception_ptr_slow()` through some bithacking.  Namely, the
  ///     mutable singleton `std::exception_ptr` is initially prepared with a
  ///     Very High Refcount of 2^63, and we reset it if it goes too low or too
  ///     high.  A concrete pattern would involve a relaxed-atomic check of the
  ///     first 2 bits.  If the bits are 00, or 11, then reset back to 2^63.
  ///     This allows safely handing out copies without bumping the refcount --
  ///     it would only break if a user simultaneously stored over 2^63 eptrs.
  template <typename Ex>
  constexpr Ex* get_outer_exception() noexcept
      [[FOLLY_ATTR_CLANG_LIFETIMEBOUND]] {
    assert_operation_cancelled_queries<Ex>();
    // This mirrors the `const` overload, read that first for the comments.
    bits_t bits = B::get_bits();
    if (B::IS_IMMORTAL_RICH_ERROR_OR_EMPTY_eq == bits) {
      if (!get_immortal_storage()) {
        return nullptr;
      }
      B::debug_assert(
          "mutable get_outer_exception",
          B::get_bits() == B::IS_IMMORTAL_RICH_ERROR_OR_EMPTY_eq);
      if constexpr (std::is_same_v<const std::exception, const Ex>) {
        return get_immortal_storage()->as_mutable_std_exception();
      }
      auto* leaf_rich_error =
          get_immortal_storage()->as_mutable_leaf_rich_error();
      if constexpr (std::derived_from<Ex, rich_error_base>) {
        // Try to avoid RTTI when the immortal stores `Err` and the query is
        // either `Err` or `rich_error<Err>`.
        auto* type_to_match =
            is_detected_v<detect_folly_detail_base_of_rich_error, Ex>
            // NB: This could "miss" 8x faster by reusing the `const` pattern,
            // but...  people really shouldn't use mutable errors, anyhow!
            ? get_immortal_storage()->rich_error_leaf_type_
            : get_immortal_storage()->user_base_type_;
        // Best-effort optimization, may fail in multi-DSO code: Compare only
        // ptrs, not `type_info` -- `dynamic_cast` will do that part anyway.
        if (&typeid(Ex) == type_to_match) {
          return static_cast<Ex*>(leaf_rich_error);
        }
      }
      return dynamic_cast<Ex*>(leaf_rich_error);
    } else if (B::OWNS_EXCEPTION_PTR_and & bits) {
      return get_exception_from_owned_eptr<Ex>();
    } else if (B::NOTHROW_OPERATION_CANCELLED_eq == bits) {
      return get_exception_from_nothrow_oc<Ex>();
    }
    B::debug_assert(
        "mutable get_outer_exception unexpected bits",
        B::SIGIL_eq == bits || B::SMALL_VALUE_eq == bits);
    return nullptr;
  }

 private:
  /// Returns the `typeid` of the innermost exception object, ignoring
  /// epitaph wrappers.  If no exception object is stored, returns null.
  ///
  /// UNFINISHED: Could perhaps be made public, currently PRIVATE due to the API
  /// design issue with immortals documented inline.  That would simplify the
  /// `rich_error_base` plumbing.
  constexpr const std::type_info* UNFINISHED_exception_type() const noexcept { return {}; }

  // Calls `get_outer_exception` on the underlying error in the epitaph stack
  template <typename CEx>
  static constexpr rich_ptr_to_underlying_error<CEx> get_exception_impl(
      auto* rep);

 public:
  /// Implementation of `folly::get_exception<Ex>(rich_exception_ptr)`
  ///
  /// Transparently handles errors with epitaph wrappers -- the returned
  /// pointer-like resolves to the underlying, original exception. But, `fmt` or
  /// `ostream::operator<<` will display the full epitaph stack.
  ///
  /// Avoid converting the result to `Ex*`, or you will lose the epitaphs.
  ///
  /// Sample usage:
  ///
  ///   if (auto ex = get_exception<Ex>(...)) { // NOT `Ex* ex`!
  ///     LOG(INFO) << ex; // Will include epitaphs
  ///   }
  ///
  /// IMPORTANT: For immortal errors, this `const` accessor will access a
  /// different instance than `get_mutable_exception` does.  This will not
  /// matter for 99% of usage, since mutating exceptions is VERY rare, and
  /// likely a design smell.  In short, this was done is to avoid globally
  /// imposing the cost of synchronization for the sake of a tiny minority
  /// use-case.  The non-`const` overload of `get_outer_exception` says more.
  ///
  /// Future: There's no return state for "did not match `Ex` (aka `nullptr`),
  /// but still have epitaphs" -- but it is easy to add if useful.
  template <typename Ex>
  constexpr rich_ptr_to_underlying_error<const Ex> get_exception(
      get_exception_tag_t) const noexcept { return {}; }
  // IMPORTANT: For immortal errors, this will access a different instance than
  // `get_exception` does, see the details in the non-`const` overload of
  // `get_outer_exception`.
  template <typename Ex>
  constexpr rich_ptr_to_underlying_error<Ex> get_mutable_exception(
      get_exception_tag_t) noexcept { return {}; }
};

using rich_exception_ptr_base = rich_exception_ptr_impl<
    rich_exception_ptr,
    conditional_t<
        rich_exception_ptr_packed_storage::is_supported,
        rich_exception_ptr_packed_storage,
        rich_exception_ptr_separate_storage>>;

} // namespace detail

/// `rich_exception_ptr` is an analog of `exception_wrapper` or
/// `std::exception_ptr`, with some extra efficiency optimizations, and
/// integration with `rich_error` / `epitaph`.  It was designed to
/// support rich-error features in `result.h`.
///
/// This class typically owns a `std::exception_ptr`, or stores a cheap-to-copy
/// pointer to an immortal exception.  Unlike `exception_wrapper`, it enables
/// RTTI-free lookup for `rich_error_base` & `result<T>::has_stopped()`.
///
/// However, private APIs can store some other states in its internal union.
/// For this reason, `rich_exception_ptr` should not be used in most end-user
/// code.  Instead, use `error_or_stopped`.
///
/// While generally aligned to `exception_wrapper`, this API is much smaller.
/// Notably, the ONLY way to test `rich_exception_ptr` for the presence of the
/// exception type `Ex` is via `folly::get_exception<Ex>(rich_eptr)`.
class [[nodiscard]]
rich_exception_ptr final : public detail::rich_exception_ptr_base {
  using detail::rich_exception_ptr_base::rich_exception_ptr_base;

 public:
  void format_to(
      fmt::appender out, detail::format_to_skip_rich_t opts = {}) const;
};

namespace detail {

template <typename Derived, typename B>
/*static*/ constexpr inline auto
rich_exception_ptr_impl<Derived, B>::with_underlying_impl(auto* me, auto fn)
    -> decltype(fn(me)) { return {}; }

// Specializes the `with_underlying()` traversal for `get_exception<>()`, while
// populating `top_rich_error_` to support formatting with epitaphs.
//
// Future: A possible micro-optimization idea to try to save 1-2ns would be to
// deduplicate the PLT call to `exception_ptr_get_object` (one per
// `get_outer_exception` call below).
template <typename Derived, typename B>
template <typename CEx>
constexpr inline auto rich_exception_ptr_impl<Derived, B>::get_exception_impl(
    auto* rep) -> rich_ptr_to_underlying_error<CEx> { return {}; }

} // namespace detail

std::ostream& operator<<(std::ostream&, const rich_exception_ptr&);

} // namespace folly

template <>
struct fmt::formatter<folly::rich_exception_ptr> {
  constexpr fmt::format_parse_context::iterator parse(
      fmt::format_parse_context& ctx) { return {}; }
  fmt::format_context::iterator format(
      const folly::rich_exception_ptr& rep, fmt::format_context& ctx) const { __builtin_trap() /* STUB: not implemented */; }
};

#endif // FOLLY_HAS_RESULT
