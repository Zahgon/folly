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

#include <folly/result/epitaph.h>

#include <folly/Portability.h> // FOLLY_HAS_RESULT

// Enabled by default on platforms with ELF+DWARF; BUCK sets this to 0 on
// Android to cut the symbolizer link-time dep that disrupts APK SO-module
// packaging (T257592212).
#include <folly/portability/Config.h> // FOLLY_HAVE_ELF, FOLLY_HAVE_DWARF

#ifndef FOLLY_EPITAPH_USE_SYMBOLIZER
#if FOLLY_HAVE_ELF && FOLLY_HAVE_DWARF
#define FOLLY_EPITAPH_USE_SYMBOLIZER 1
#else
#define FOLLY_EPITAPH_USE_SYMBOLIZER 0
#endif
#endif

#if FOLLY_EPITAPH_USE_SYMBOLIZER
#include <folly/Demangle.h>
#include <folly/debugging/symbolizer/Symbolizer.h>
#endif

#if FOLLY_HAS_RESULT

namespace folly::detail {

void format_epitaph_stack(
    fmt::appender& out,
    const char* msg,
    const uintptr_t* frames,
    const uintptr_t* heap_frames) { __builtin_trap() /* STUB: not implemented */; }

void stack_epitaph_for_unhandled_exception(error_or_stopped& eos) noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly::detail

#endif // FOLLY_HAS_RESULT
