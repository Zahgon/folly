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

namespace folly {
namespace detail {

template <typename BucketT>
SlidingWindow<BucketT>::SlidingWindow(
    Function<BucketT(void)> fn, size_t numBuckets)
    : fn_(std::move(fn)), curHead_(0) { __builtin_trap() /* STUB: not implemented */; }

template <typename BucketT>
SlidingWindow<BucketT>::SlidingWindow(SlidingWindow<BucketT>&& rhs)
    : fn_(std::move(rhs.fn_)),
      buckets_(std::move(rhs.buckets_)),
      curHead_(rhs.curHead_) { __builtin_trap() /* STUB: not implemented */; }

template <typename BucketT>
std::vector<BucketT> SlidingWindow<BucketT>::get() const { __builtin_trap() /* STUB: not implemented */; }

template <typename BucketT>
const BucketT& SlidingWindow<BucketT>::front() const { __builtin_trap() /* STUB: not implemented */; }

template <typename BucketT>
void SlidingWindow<BucketT>::set(size_t idx, BucketT bucket) { __builtin_trap() /* STUB: not implemented */; }

template <typename BucketT>
void SlidingWindow<BucketT>::slide(size_t nBuckets) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail
} // namespace folly
