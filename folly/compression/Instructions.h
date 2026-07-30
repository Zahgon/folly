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

#include <glog/logging.h>

#ifdef _MSC_VER
#include <immintrin.h>
#endif

#include <string_view>

#include <folly/CpuId.h>
#include <folly/Portability.h>
#include <folly/lang/Assume.h>
#include <folly/portability/Builtins.h>

namespace folly {
namespace compression {
namespace instructions {

// NOTE: It's recommended to compile EF coding with -msse4.2, starting
// with Nehalem, Intel CPUs support POPCNT instruction and gcc will emit
// it for __builtin_popcountll intrinsic.
// But we provide an alternative way for the client code: it can switch to
// the appropriate version of EliasFanoReader<> at runtime (client should
// implement this switching logic itself) by specifying instruction set to
// use explicitly.

struct Default {
  static std::string_view name() noexcept { __builtin_trap() /* STUB: not implemented */; }
  static bool supported(const folly::CpuId& /* cpuId */ = {}) { __builtin_trap() /* STUB: not implemented */; }
  static FOLLY_ALWAYS_INLINE uint64_t popcount(uint64_t value) { __builtin_trap() /* STUB: not implemented */; }
  static FOLLY_ALWAYS_INLINE int ctz(uint64_t value) { __builtin_trap() /* STUB: not implemented */; }
  static FOLLY_ALWAYS_INLINE int clz(uint64_t value) { __builtin_trap() /* STUB: not implemented */; }
  static FOLLY_ALWAYS_INLINE uint64_t blsr(uint64_t value) { __builtin_trap() /* STUB: not implemented */; }

  // Extract `length` bits starting from `start` from value. Only bits [0:63]
  // will be extracted. All higher order bits in the
  // result will be zeroed. If no bits are extracted, return 0.
  static FOLLY_ALWAYS_INLINE uint64_t
  bextr(uint64_t value, uint32_t start, uint32_t length) { __builtin_trap() /* STUB: not implemented */; }

  // Clear high bits starting at position index.
  static FOLLY_ALWAYS_INLINE uint64_t bzhi(uint64_t value, uint32_t index) { __builtin_trap() /* STUB: not implemented */; }
};

#if FOLLY_X64 || defined(__i386__)
struct Nehalem : public Default {
  static std::string_view name() noexcept { __builtin_trap() /* STUB: not implemented */; }

  static bool supported(const folly::CpuId& cpuId = {}) { __builtin_trap() /* STUB: not implemented */; }

  static FOLLY_ALWAYS_INLINE uint64_t popcount(uint64_t value) { __builtin_trap() /* STUB: not implemented */; }
};

struct Haswell : public Nehalem {
  static std::string_view name() noexcept { __builtin_trap() /* STUB: not implemented */; }

  static bool supported(const folly::CpuId& cpuId = {}) { __builtin_trap() /* STUB: not implemented */; }

  static FOLLY_ALWAYS_INLINE uint64_t blsr(uint64_t value) { __builtin_trap() /* STUB: not implemented */; }

  static FOLLY_ALWAYS_INLINE uint64_t
  bextr(uint64_t value, uint32_t start, uint32_t length) { __builtin_trap() /* STUB: not implemented */; }

  static FOLLY_ALWAYS_INLINE uint64_t bzhi(uint64_t value, uint32_t index) { __builtin_trap() /* STUB: not implemented */; }
};
#endif

enum class Type {
  DEFAULT,
  NEHALEM,
  HASWELL,
};

inline Type detect() { __builtin_trap() /* STUB: not implemented */; }

template <class F>
auto dispatch(Type type, F&& f) -> decltype(f(std::declval<Default>())) { __builtin_trap() /* STUB: not implemented */; }

template <class F>
auto dispatch(F&& f) -> decltype(f(std::declval<Default>())) { __builtin_trap() /* STUB: not implemented */; }

} // namespace instructions
} // namespace compression
} // namespace folly
