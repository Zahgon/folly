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

#include <cstdint>
#include <folly/Portability.h>
#include <folly/detail/base64_detail/Base64HiddenConstants.h>

#if FOLLY_SSE_PREREQ(4, 2)
#include <immintrin.h>

namespace folly::detail::base64_detail {

/*
 *  NOTE: PLEASE SEE README FOR A DETAILED EXPLANATIONS
 *        VIRTUALLY IMPOSSIBLE TO DECIPHER OTHERWISE.
 */

struct Base64_SSE4_2_Platform {
  using reg_t = __m128i;
  static constexpr std::size_t kRegisterSize = 16;

  // Encode ------------------------------

  static reg_t encodeToIndexesPshuvbMask() { __builtin_trap() /* STUB: not implemented */; }

  static reg_t encodeToIndexes(reg_t in) { __builtin_trap() /* STUB: not implemented */; }

  static reg_t lookupByIndex(reg_t in, std::int8_t const* offsetTablePtr) { __builtin_trap() /* STUB: not implemented */; }

  // Decode ------------------------------------------------------------

  // > 128 changes but stays > 128
  // > '+' stays the same
  // <= '+' becomes closer to 0 so that higher nibble in '+' is 1.
  // Using 0x0f as offset because we'll need it in a different place too.
  static reg_t separatePlusAndSlash(reg_t reg) { __builtin_trap() /* STUB: not implemented */; }

  static reg_t initError() { __builtin_trap() /* STUB: not implemented */; }

  static bool hasErrors(reg_t errorAccumulator) { __builtin_trap() /* STUB: not implemented */; }

  static reg_t decodeErrorDetection(reg_t reg, reg_t higherNibbles) { __builtin_trap() /* STUB: not implemented */; }

  static reg_t decodeComputeIndexes(reg_t reg, reg_t higherNibbles) { __builtin_trap() /* STUB: not implemented */; }

  static reg_t decodeToIndex(reg_t reg, reg_t& errorAccumulator) { __builtin_trap() /* STUB: not implemented */; }

  static reg_t packIndexesToBytes(reg_t reg) { __builtin_trap() /* STUB: not implemented */; }

  static reg_t loadu(const void* ptr) { __builtin_trap() /* STUB: not implemented */; }

  static void storeu(void* ptr, reg_t reg) { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace folly::detail::base64_detail

#endif // FOLLY_SSE_PREREQ(4, 2)
