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

#include <array>
#include <cstdint>
#include <cstring>
#include <folly/CPortability.h>
#include <folly/detail/base64_detail/Base64Common.h>
#include <folly/detail/base64_detail/Base64Constants.h>
#include <folly/detail/base64_detail/Base64HiddenConstants.h>
#include <folly/detail/base64_detail/Base64SWAR.h>
#include <folly/detail/base64_detail/Base64Scalar.h>

namespace folly::detail::base64_detail {

// The funcitons are marked ALWAYS INLINE because there are platform specific
// single instantiations actually inlined in the platform call

template <typename PlatformDelegate, bool isURL>
FOLLY_ALWAYS_INLINE char* base64SimdEncodeImpl(
    const char* f, const char* l, char* o) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename PlatformDelegate>
FOLLY_ALWAYS_INLINE char* base64SimdEncode(
    const char* f, const char* l, char* o) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename PlatformDelegate>
FOLLY_ALWAYS_INLINE char* base64URLSimdEncode(
    const char* f, const char* l, char* o) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename PlatformDelegate>
FOLLY_ALWAYS_INLINE Base64DecodeResult
base64SimdDecode(const char* f, const char* l, char* o) noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly::detail::base64_detail
