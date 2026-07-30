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

#include <cstddef>
#include <cstdint>
#include <folly/Utility.h>
#include <folly/detail/base64_detail/Base64Constants.h>

namespace folly::detail::base64_detail {

constexpr std::size_t base64EncodedSize(std::size_t inSize) { return {}; }

constexpr std::size_t base64URLEncodedSize(std::size_t inSize) { return {}; }

// More incorrect usage of '=' padding will be detected during decoding
constexpr std::size_t base64PaddingToSubtract(const char* l) { return {}; }

// Does not detect errors, all of them will be detected during actual decoding.
constexpr std::size_t base64DecodedSize(const char* f, const char* l) { return {}; }

constexpr std::size_t base64URLDecodedSize(const char* f, const char* l) { return {}; }

constexpr std::size_t base64PHPStrictDecodeRequiredOutputSize(
    const char* f, const char* l) { return {}; }

struct Base64DecodeResult {
  bool isSuccess = false;
  char* o;
};

} // namespace folly::detail::base64_detail
