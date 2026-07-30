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

#include <algorithm>
#include <cstring>
#include <cwchar>
#include <span>
#include <type_traits>

#include <folly/CPortability.h>
#include <folly/algorithm/simd/detail/SimdAnyOf.h>
#include <folly/algorithm/simd/detail/SimdPlatform.h>
#include <folly/container/span.h>

namespace folly::simd::detail {

/*
 * The functions in this file are FOLLY_ERASE to make sure
 * that the only place behind a call boundary is the explicit one.
 */

template <typename T>
FOLLY_ALWAYS_INLINE bool containsImplStd(
    std::span<const T> haystack, T needle) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
constexpr bool hasHandwrittenContains() { return {}; }

template <typename T, typename Platform = SimdPlatform<T>>
FOLLY_ALWAYS_INLINE bool containsImplHandwritten(
    std::span<const T> haystack, T needle) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
FOLLY_ALWAYS_INLINE bool containsImpl(std::span<const T> haystack, T needle) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly::simd::detail
