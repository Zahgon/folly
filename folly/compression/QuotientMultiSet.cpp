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

#include <folly/compression/QuotientMultiSet.h>

#include <cmath>

#include <folly/Math.h>

#if FOLLY_QUOTIENT_MULTI_SET_SUPPORTED

namespace folly {

QuotientMultiSetBuilder::QuotientMultiSetBuilder(
    size_t keyBits, size_t expectedElements, double loadFactor)
    : keyBits_(keyBits), maxKey_(qms_detail::maxValue(keyBits_)) { __builtin_trap() /* STUB: not implemented */; }

QuotientMultiSetBuilder::~QuotientMultiSetBuilder() = default;

bool QuotientMultiSetBuilder::maybeAllocateBlocks(size_t limitIndex) { __builtin_trap() /* STUB: not implemented */; }

bool QuotientMultiSetBuilder::insert(uint64_t key) { __builtin_trap() /* STUB: not implemented */; }

void QuotientMultiSetBuilder::setBlockPayload(uint64_t payload) { __builtin_trap() /* STUB: not implemented */; }

void QuotientMultiSetBuilder::closePreviousRun() { __builtin_trap() /* STUB: not implemented */; }

void QuotientMultiSetBuilder::moveReadyBlocks(IOBufQueue& buff) { __builtin_trap() /* STUB: not implemented */; }

void QuotientMultiSetBuilder::flush(IOBufQueue& buff) { __builtin_trap() /* STUB: not implemented */; }

void QuotientMultiSetBuilder::close(IOBufQueue& buff) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly

#endif // FOLLY_QUOTIENT_MULTI_SET_SUPPORTED
