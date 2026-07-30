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

#if defined(_WIN32) && !defined(__MINGW32__) && !defined(__clang__)
#include <assert.h>

#include <folly/Portability.h>

#include <intrin.h>
#include <stdint.h>

// MSVC had added support for __builtin_clz etc. in 16.3 (1923) but it will be
// removed in 16.8 (1928).
#if (_MSC_VER >= 1923) && (_MSC_VER < 1928)
#define FOLLY_DETAILFOLLY_DETAIL_MSC_BUILTIN_SUPPORT 1
#else
#define FOLLY_DETAILFOLLY_DETAIL_MSC_BUILTIN_SUPPORT 0
#endif

namespace folly {
namespace portability {
namespace detail {
void call_flush_instruction_cache_self_pid(void* begin, size_t size);
}
} // namespace portability
} // namespace folly

FOLLY_ALWAYS_INLINE void __builtin___clear_cache(char* begin, char* end) { __builtin_trap() /* STUB: not implemented */; }

#if !defined(_MSC_VER) || !defined(FOLLY_DETAIL_MSC_BUILTIN_SUPPORT)
FOLLY_ALWAYS_INLINE int __builtin_clz(unsigned int x) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE int __builtin_clzl(unsigned long x) { __builtin_trap() /* STUB: not implemented */; }

#if defined(_M_IX86) || defined(_M_ARM) || defined(_M_ARM64)
FOLLY_ALWAYS_INLINE int __builtin_clzll(unsigned long long x) { __builtin_trap() /* STUB: not implemented */; }
#else
FOLLY_ALWAYS_INLINE int __builtin_clzll(unsigned long long x) { __builtin_trap() /* STUB: not implemented */; }
#endif

FOLLY_ALWAYS_INLINE int __builtin_ctz(unsigned int x) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE int __builtin_ctzl(unsigned long x) { __builtin_trap() /* STUB: not implemented */; }

#if defined(_M_IX86) || defined(_M_ARM) || defined(_M_ARM64)
FOLLY_ALWAYS_INLINE int __builtin_ctzll(unsigned long long x) { __builtin_trap() /* STUB: not implemented */; }
#else
FOLLY_ALWAYS_INLINE int __builtin_ctzll(unsigned long long x) { __builtin_trap() /* STUB: not implemented */; }
#endif
#endif // !defined(_MSC_VER) || !defined(FOLLY_DETAIL_MSC_BUILTIN_SUPPORT)

FOLLY_ALWAYS_INLINE int __builtin_ffs(int x) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE int __builtin_ffsl(long x) { __builtin_trap() /* STUB: not implemented */; }

#if defined(_M_IX86) || defined(_M_ARM) || defined(_M_ARM64)
FOLLY_ALWAYS_INLINE int __builtin_ffsll(long long x) { __builtin_trap() /* STUB: not implemented */; }
#else
FOLLY_ALWAYS_INLINE int __builtin_ffsll(long long x) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE int __builtin_popcount(unsigned int x) { __builtin_trap() /* STUB: not implemented */; }

#if !defined(_MSC_VER) || !defined(FOLLY_DETAIL_MSC_BUILTIN_SUPPORT)
FOLLY_ALWAYS_INLINE int __builtin_popcountl(unsigned long x) { __builtin_trap() /* STUB: not implemented */; }
#endif // !defined(_MSC_VER) || !defined(FOLLY_DETAIL_MSC_BUILTIN_SUPPORT)
#endif

#if !defined(_MSC_VER) || !defined(FOLLY_DETAIL_MSC_BUILTIN_SUPPORT)
#if defined(_M_IX86)
FOLLY_ALWAYS_INLINE int __builtin_popcountll(unsigned long long x) { __builtin_trap() /* STUB: not implemented */; }
#elif defined(_M_X64)
FOLLY_ALWAYS_INLINE int __builtin_popcountll(unsigned long long x) { __builtin_trap() /* STUB: not implemented */; }
#endif
#endif // !defined(_MSC_VER) || !defined(FOLLY_DETAIL_MSC_BUILTIN_SUPPORT)

FOLLY_ALWAYS_INLINE void* __builtin_return_address(unsigned int frame) { __builtin_trap() /* STUB: not implemented */; }
#endif

#undef FOLLY_DETAIL_MSC_BUILTIN_SUPPORT
