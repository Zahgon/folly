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

#include <folly/Conv.h>

namespace folly {

namespace detail {

template <typename T, typename BucketT>
HistogramBuckets<T, BucketT>::HistogramBuckets(
    ValueType bucketSize,
    ValueType min,
    ValueType max,
    const BucketType& defaultBucket)
    : bucketSize_(bucketSize), min_(min), max_(max) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename BucketType>
size_t HistogramBuckets<T, BucketType>::getBucketIdx(ValueType value) const { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename BucketType>
template <typename CountFn>
uint64_t HistogramBuckets<T, BucketType>::computeTotalCount(
    CountFn countFromBucket) const { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename BucketType>
template <typename CountFn>
size_t HistogramBuckets<T, BucketType>::getPercentileBucketIdx(
    double pct, CountFn countFromBucket, double* lowPct, double* highPct)
    const { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename BucketType>
template <typename CountFn, typename AvgFn>
T HistogramBuckets<T, BucketType>::getPercentileEstimate(
    double pct, CountFn countFromBucket, AvgFn avgFromBucket) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

template <typename T>
std::string Histogram<T>::debugString() const { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
void Histogram<T>::toTSV(std::ostream& out, bool skipEmptyBuckets) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
