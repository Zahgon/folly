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

#if defined(__aarch64__) || defined(__arm__)

#include <cstring>
#include <cstddef>

#include <folly/Portability.h>

#if FOLLY_ARM_FEATURE_CRC32

#include <arm_acle.h>

namespace folly::detail {

uint32_t crc32_hw(const uint8_t* buf, size_t len, uint32_t crc) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly::detail

#endif // FOLLY_ARM_FEATURE_CRC32

#endif // __aarch64__ || __arm__
