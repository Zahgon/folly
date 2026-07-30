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

namespace folly {

template <typename T, typename CT, typename C>
TimeseriesHistogram<T, CT, C>::TimeseriesHistogram(
    ValueType bucketSize,
    ValueType min,
    ValueType max,
    const ContainerType& copyMe)
    : buckets_(bucketSize, min, max, copyMe) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename CT, typename C>
void TimeseriesHistogram<T, CT, C>::addValue(
    TimePoint now, const ValueType& value) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename CT, typename C>
void TimeseriesHistogram<T, CT, C>::addValue(
    TimePoint now, const ValueType& value, uint64_t times) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename CT, typename C>
void TimeseriesHistogram<T, CT, C>::addValues(
    TimePoint now, const folly::Histogram<ValueType>& hist) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename CT, typename C>
T TimeseriesHistogram<T, CT, C>::getPercentileEstimate(
    double pct, size_t level) const { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename CT, typename C>
T TimeseriesHistogram<T, CT, C>::getPercentileEstimate(
    double pct, TimePoint start, TimePoint end) const { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename CT, typename C>
size_t TimeseriesHistogram<T, CT, C>::getPercentileBucketIdx(
    double pct, size_t level) const { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename CT, typename C>
size_t TimeseriesHistogram<T, CT, C>::getPercentileBucketIdx(
    double pct, TimePoint start, TimePoint end) const { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename CT, typename C>
void TimeseriesHistogram<T, CT, C>::clear() { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename CT, typename C>
void TimeseriesHistogram<T, CT, C>::update(TimePoint now) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename CT, typename C>
std::string TimeseriesHistogram<T, CT, C>::getString(size_t level) const { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename CT, typename C>
std::string TimeseriesHistogram<T, CT, C>::getString(
    TimePoint start, TimePoint end) const { __builtin_trap() /* STUB: not implemented */; }

template <class T, class CT, class C>
void TimeseriesHistogram<T, CT, C>::computeAvgData(
    ValueType* total, uint64_t* nsamples, size_t level) const { __builtin_trap() /* STUB: not implemented */; }

template <class T, class CT, class C>
void TimeseriesHistogram<T, CT, C>::computeAvgData(
    ValueType* total, uint64_t* nsamples, TimePoint start, TimePoint end)
    const { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename CT, typename C>
void TimeseriesHistogram<T, CT, C>::computeRateData(
    ValueType* total, Duration* elapsed, size_t level) const { __builtin_trap() /* STUB: not implemented */; }

template <class T, class CT, class C>
void TimeseriesHistogram<T, CT, C>::computeRateData(
    ValueType* total, Duration* elapsed, TimePoint start, TimePoint end) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
