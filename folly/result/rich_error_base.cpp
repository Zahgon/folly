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

#include <folly/result/rich_error_base.h>
#include <folly/result/rich_exception_ptr.h>

#include <folly/lang/SafeAssert.h>

#include <ostream>

#if FOLLY_HAS_RESULT

namespace folly {

source_location rich_error_base::source_location() const noexcept { __builtin_trap() /* STUB: not implemented */; }

const rich_exception_ptr* rich_error_base::next_error_for_epitaph()
    const noexcept { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const rich_error_base& e) { __builtin_trap() /* STUB: not implemented */; }

void rich_error_base::format_to(fmt::appender& out) const { __builtin_trap() /* STUB: not implemented */; }

namespace {

struct FormatterState {
  // Skips potentially-RTTI "is rich?" check when we have a non-rich error.
  detail::format_to_skip_rich_t skip_rich_;

  // Multiple stacked epitaph wrappers can share the same underlying error,
  // but we only want to show that underlying error once.
  const rich_exception_ptr* seen_underlying_rep_ = nullptr;
  // Deduplicating `rich_exception_ptr*` is not enough -- when printing an
  // underlying `rich_error_base*`, there might NOT EXIST an original
  // `rich_exception_ptr*` to compare against.
  const rich_error_base* seen_underlying_rex_ = nullptr;
  bool need_after_separator_ = false;

  void mark_underlying_as_seen(
      const rich_exception_ptr* rep, const rich_error_base* rex) { __builtin_trap() /* STUB: not implemented */; }

  void format_separator_if_needed(fmt::appender& out) { __builtin_trap() /* STUB: not implemented */; }

  void format_rich(fmt::appender& out, const rich_error_base* rex) { __builtin_trap() /* STUB: not implemented */; }

  void format_non_rich(fmt::appender& out, const rich_exception_ptr& rep) { __builtin_trap() /* STUB: not implemented */; }

  // Handle an epitaph wrapper -- outputs "underlying [via] wrapper"
  void format_underlying_and_epitaph(
      fmt::appender& out, const rich_error_base* wrapper) { __builtin_trap() /* STUB: not implemented */; }

  void format_epitaph_stack_entry(
      fmt::appender& out, const rich_error_base* current) { __builtin_trap() /* STUB: not implemented */; }

  // Precondition: `current` was already formatted.
  void format_rest_of_chain(fmt::appender& out, const rich_error_base* rex) { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace

// Format this epitaph stack, starting with its underlying error.
// Outputs: "Underlying [via] OuterWrapper [after] InnerWrapper"
void rich_error_base::format_with_epitaphs(fmt::appender& out) const { __builtin_trap() /* STUB: not implemented */; }

// Format only the epitaph stack (caller had already formatted underlying).
// Precondition: `this` is a wrapper, not an underlying error.
// Outputs: " [via] OuterWrapper [after] InnerWrapper"
void rich_error_base::format_with_epitaphs_without_first_underlying(
    fmt::appender& out) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly

#endif // FOLLY_HAS_RESULT
