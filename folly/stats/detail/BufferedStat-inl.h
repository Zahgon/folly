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
namespace detail {

template <typename TimePoint, typename Duration>
TimePoint roundUpTimePoint(TimePoint t, Duration d) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
void removeEmpty(std::vector<T>& v) { __builtin_trap() /* STUB: not implemented */; }

template <typename DigestT, typename ClockT>
BufferedStat<DigestT, ClockT>::BufferedStat(
    typename ClockT::duration bufferDuration,
    size_t bufferSize,
    size_t digestSize)
    : bufferDuration_(bufferDuration),
      expiry_(roundUp(ClockT::now())),
      digestBuilder_(bufferSize, digestSize) { __builtin_trap() /* STUB: not implemented */; }

template <typename DigestT, typename ClockT>
void BufferedStat<DigestT, ClockT>::append(double value, TimePoint now) { __builtin_trap() /* STUB: not implemented */; }

template <typename DigestT, typename ClockT>
typename BufferedStat<DigestT, ClockT>::TimePoint
BufferedStat<DigestT, ClockT>::roundUp(TimePoint t) { __builtin_trap() /* STUB: not implemented */; }

template <typename DigestT, typename ClockT>
std::unique_lock<SharedMutex> BufferedStat<DigestT, ClockT>::updateIfExpired(
    TimePoint now) { __builtin_trap() /* STUB: not implemented */; }

template <typename DigestT, typename ClockT>
void BufferedStat<DigestT, ClockT>::flush() { __builtin_trap() /* STUB: not implemented */; }

template <typename DigestT, typename ClockT>
void BufferedStat<DigestT, ClockT>::doUpdate(
    TimePoint now,
    const std::unique_lock<SharedMutex>& g,
    UpdateMode updateMode) { __builtin_trap() /* STUB: not implemented */; }

template <typename DigestT, typename ClockT>
BufferedDigest<DigestT, ClockT>::BufferedDigest(
    typename ClockT::duration bufferDuration,
    size_t bufferSize,
    size_t digestSize)
    : BufferedStat<DigestT, ClockT>(bufferDuration, bufferSize, digestSize),
      digest_(digestSize) { __builtin_trap() /* STUB: not implemented */; }

template <typename DigestT, typename ClockT>
DigestT BufferedDigest<DigestT, ClockT>::get(TimePoint now) { __builtin_trap() /* STUB: not implemented */; }

template <typename DigestT, typename ClockT>
void BufferedDigest<DigestT, ClockT>::onNewDigest(
    DigestT digest,
    TimePoint /*newExpiry*/,
    TimePoint /*oldExpiry*/,
    const std::unique_lock<SharedMutex>& /*g*/) { __builtin_trap() /* STUB: not implemented */; }

template <typename DigestT, typename ClockT>
BufferedSlidingWindow<DigestT, ClockT>::BufferedSlidingWindow(
    size_t nBuckets,
    typename ClockT::duration bufferDuration,
    size_t bufferSize,
    size_t digestSize)
    : BufferedStat<DigestT, ClockT>(bufferDuration, bufferSize, digestSize),
      slidingWindow_([=]() { return DigestT(digestSize); }, nBuckets) { __builtin_trap() /* STUB: not implemented */; }

template <typename DigestT, typename ClockT>
std::vector<DigestT> BufferedSlidingWindow<DigestT, ClockT>::get(
    TimePoint now) { __builtin_trap() /* STUB: not implemented */; }

template <typename DigestT, typename ClockT>
void BufferedSlidingWindow<DigestT, ClockT>::onNewDigest(
    DigestT digest,
    TimePoint newExpiry,
    TimePoint oldExpiry,
    const std::unique_lock<SharedMutex>& /*g*/) { __builtin_trap() /* STUB: not implemented */; }

template <typename DigestT, typename ClockT>
BufferedMultiSlidingWindow<DigestT, ClockT>::Window::Window(
    TimePoint firstExpiry,
    std::chrono::seconds bucketDur,
    size_t nBuckets,
    size_t digestSize)
    : bucketDuration(bucketDur),
      expiry(roundUpTimePoint(firstExpiry, bucketDur)),
      curBucket(digestSize),
      slidingWindow([=] { return DigestT(digestSize); }, nBuckets) { __builtin_trap() /* STUB: not implemented */; }

template <typename DigestT, typename ClockT>
BufferedMultiSlidingWindow<DigestT, ClockT>::BufferedMultiSlidingWindow(
    Range<const WindowDef*> defs, size_t bufferSize, size_t digestSize)
    : BufferedStat<DigestT, ClockT>(
          std::chrono::seconds{1}, bufferSize, digestSize),
      digestSize_(digestSize),
      allTime_(digestSize) { __builtin_trap() /* STUB: not implemented */; }

template <typename DigestT, typename ClockT>
auto BufferedMultiSlidingWindow<DigestT, ClockT>::get(TimePoint now)
    -> Digests { __builtin_trap() /* STUB: not implemented */; }

template <typename DigestT, typename ClockT>
void BufferedMultiSlidingWindow<DigestT, ClockT>::onNewDigest(
    DigestT digest,
    TimePoint newExpiry,
    TimePoint oldExpiry,
    const std::unique_lock<SharedMutex>& /* g */) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail
} // namespace folly
