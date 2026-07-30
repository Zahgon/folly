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

#include <numeric>
#include <glog/logging.h>

#include <folly/ConstexprMath.h>

namespace folly {

template <typename VT, typename CT>
MultiLevelTimeSeries<VT, CT>::MultiLevelTimeSeries(
    size_t nBuckets, folly::Range<const Duration*> durations)
    : cachedTime_(), cachedSum_(0), cachedCount_(0) { __builtin_trap() /* STUB: not implemented */; }

/*
 * This is an optimization that allows MultiLevelTimeSeries to cache values
 * longer on the write path before flushing them to the underlying
 * BucketedTimeSeries. It preserves all existing semantics of the
 * timeseries and produces no observable changes to any user if one
 * follows the API contract correctly (e.g. always call `update()` before
 * reading the timeseries to get the latest data).
 * Specifically, if time point T belongs to bucket B, values added at T should
 * be reflected in bucket B. If readers are calling update() correctly, it
 * follows that reading of an entire level (BucketedTimeSeries) or an interval
 * of a level will observe exactly the same value as if every write is flushed
 * immediately with no caching.
 */
template <typename VT, typename CT>
typename MultiLevelTimeSeries<VT, CT>::Duration
MultiLevelTimeSeries<VT, CT>::computeMaxCacheDuration() { __builtin_trap() /* STUB: not implemented */; }

template <typename VT, typename CT>
void MultiLevelTimeSeries<VT, CT>::addValue(
    TimePoint now, const ValueType& val) { __builtin_trap() /* STUB: not implemented */; }

template <typename VT, typename CT>
void MultiLevelTimeSeries<VT, CT>::addValue(
    TimePoint now, const ValueType& val, uint64_t times) { __builtin_trap() /* STUB: not implemented */; }

template <typename VT, typename CT>
void MultiLevelTimeSeries<VT, CT>::addValueAggregated(
    TimePoint now, const ValueType& total, uint64_t nsamples) { __builtin_trap() /* STUB: not implemented */; }

template <typename VT, typename CT>
void MultiLevelTimeSeries<VT, CT>::update(TimePoint now) { __builtin_trap() /* STUB: not implemented */; }

template <typename VT, typename CT>
void MultiLevelTimeSeries<VT, CT>::flush() { __builtin_trap() /* STUB: not implemented */; }

template <typename VT, typename CT>
void MultiLevelTimeSeries<VT, CT>::clear() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
