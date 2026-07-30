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

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <type_traits>

#ifdef _MSC_VER
#include <intrin.h>
#endif

#include <folly/CPortability.h>
#include <folly/Likely.h>

namespace folly {
namespace detail {

template <typename T>
  requires std::is_integral_v<T>
bool generic_checked_add(T* result, T a, T b) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
  requires std::is_unsigned_v<T>
bool generic_checked_small_mul(T* result, T a, T b) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
  requires(std::is_unsigned_v<T> && sizeof(T) < sizeof(uint64_t))
bool generic_checked_mul(T* result, T a, T b) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
  requires(std::is_unsigned_v<T> && sizeof(T) == sizeof(uint64_t))
bool generic_checked_mul(T* result, T a, T b) { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail

template <typename T>
  requires std::is_integral_v<T>
bool checked_add(T* result, T a, T b) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
  requires std::is_unsigned_v<T>
bool checked_add(T* result, T a, T b, T c) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
  requires std::is_unsigned_v<T>
bool checked_add(T* result, T a, T b, T c, T d) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
bool checked_div(T* result, T dividend, T divisor) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
bool checked_mod(T* result, T dividend, T divisor) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
  requires std::is_unsigned_v<T>
bool checked_mul(T* result, T a, T b) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
  requires std::is_unsigned_v<T>
bool checked_muladd(T* result, T base, T mul, T add) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename T2>
  requires(std::is_pointer_v<T> && std::is_unsigned_v<T2>)
bool checked_add(T* result, T a, T2 b) { __builtin_trap() /* STUB: not implemented */; }
} // namespace folly
