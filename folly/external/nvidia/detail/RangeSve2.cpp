/*
 * Copyright (c) 2024 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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

#include <folly/external/nvidia/detail/RangeSve2.h>

#include <folly/Portability.h>

#if !FOLLY_ARM_FEATURE_SVE2
namespace folly {
namespace detail {
size_t qfind_first_byte_of_sve2(
    const StringPieceLite haystack, const StringPieceLite needles) { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail
} // namespace folly
#else
#include <cassert>

#include <arm_sve.h>

namespace folly {
namespace detail {

// helper method for case where needles.size() <= 16
size_t qfind_first_byte_of_needles16(
    const StringPieceLite haystack, const StringPieceLite needles) { __builtin_trap() /* STUB: not implemented */; }

size_t qfind_first_byte_of_sve2(
    const StringPieceLite haystack, const StringPieceLite needles) { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail
} // namespace folly
#endif
