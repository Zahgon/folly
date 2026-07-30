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

#include <folly/detail/RangeSse42.h>

#include <cassert>

#include <folly/Portability.h>

//  Essentially, two versions of this file: one with an SSE42 implementation
//  and one with a fallback implementation. We determine which version to use by
//  testing for the presence of the required headers.
//
//  TODO: Maybe this should be done by the build system....
#if !FOLLY_SSE_PREREQ(4, 2)
namespace folly {
namespace detail {
size_t qfind_first_byte_of_sse42(
    const StringPieceLite haystack, const StringPieceLite needles) { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail
} // namespace folly
#else
#include <emmintrin.h>
#include <nmmintrin.h>
#include <smmintrin.h>

#include <cstdint>
#include <string>

#include <folly/Likely.h>
#include <folly/detail/Sse.h>

namespace folly {
namespace detail {

// It's okay if pages are bigger than this (as powers of two), but they should
// not be smaller.
static constexpr size_t kMinPageSize = 4096;
static_assert(
    kMinPageSize >= 16, "kMinPageSize must be at least SSE register size");

template <typename T>
static inline uintptr_t page_for(T* addr) { __builtin_trap() /* STUB: not implemented */; }

static inline size_t nextAlignedIndex(const char* arr) { __builtin_trap() /* STUB: not implemented */; }

// helper method for case where needles.size() <= 16
size_t qfind_first_byte_of_needles16(
    const StringPieceLite haystack, const StringPieceLite needles) { __builtin_trap() /* STUB: not implemented */; }

// Scans a 16-byte block of haystack (starting at blockStartIdx) to find first
// needle. If HAYSTACK_ALIGNED, then haystack must be 16byte aligned.
// If !HAYSTACK_ALIGNED, then caller must ensure that it is safe to load the
// block.
template <bool HAYSTACK_ALIGNED>
size_t scanHaystackBlock(
    const StringPieceLite haystack,
    const StringPieceLite needles,
    uint64_t blockStartIdx) { __builtin_trap() /* STUB: not implemented */; }

size_t qfind_first_byte_of_sse42(
    const StringPieceLite haystack, const StringPieceLite needles);

size_t qfind_first_byte_of_sse42(
    const StringPieceLite haystack, const StringPieceLite needles) { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail
} // namespace folly
#endif
