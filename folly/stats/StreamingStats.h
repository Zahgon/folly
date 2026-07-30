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
#include <cmath>
#include <functional>
#include <limits>
#include <tuple>
#include <type_traits>

#include <folly/lang/Exception.h>

namespace folly {

// Robust and efficient online computation of statistics,
// using Welford's method for variance.
// https://en.wikipedia.org/wiki/Algorithms_for_calculating_variance#Welford's_online_algorithm

template <typename SampleDataType, typename StatsType = double>
class StreamingStats final {
  // Caclulated statistic result has to be floating point type
  static_assert(std::is_floating_point_v<StatsType>);

 public:
  struct StreamingState {
    size_t count = 0;
    StatsType mean = 0;
    StatsType m2 = 0;
    SampleDataType min = std::numeric_limits<SampleDataType>::max();
    SampleDataType max = std::numeric_limits<SampleDataType>::lowest();
  };

  template <class Iterator>
  StreamingStats(Iterator first, Iterator last) noexcept { __builtin_trap() /* STUB: not implemented */; }

  explicit StreamingStats(StreamingState state)
      : count_(state.count),
        mean_(state.mean),
        m2_(state.m2),
        min_(state.min),
        max_(state.max) { __builtin_trap() /* STUB: not implemented */; }

  StreamingStats() = default;

  ~StreamingStats() = default;

  /// Add sample data via iteratation
  template <class Iterator>
  void add(Iterator first, Iterator last) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /// Add a single sample
  void add(SampleDataType value) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /// Merge with an existing StreamingStats object
  void merge(StreamingStats const& other) { __builtin_trap() /* STUB: not implemented */; }

  size_t count() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  SampleDataType minimum() const { __builtin_trap() /* STUB: not implemented */; }

  SampleDataType maximum() const { __builtin_trap() /* STUB: not implemented */; }

  StatsType mean() const { __builtin_trap() /* STUB: not implemented */; }

  StatsType m2() const { __builtin_trap() /* STUB: not implemented */; }

  StatsType populationVariance() const { __builtin_trap() /* STUB: not implemented */; }

  StatsType sampleVariance() const { __builtin_trap() /* STUB: not implemented */; }

  StatsType populationStandardDeviation() const { __builtin_trap() /* STUB: not implemented */; }

  StatsType sampleStandardDeviation() const { __builtin_trap() /* STUB: not implemented */; }

  StreamingState state() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  void checkMinimumDataSize(size_t const minElements) const { __builtin_trap() /* STUB: not implemented */; }

  StatsType var_(size_t bias) const noexcept { __builtin_trap() /* STUB: not implemented */; }

  StatsType std_(size_t bias) const noexcept { __builtin_trap() /* STUB: not implemented */; }

  size_t count_ = 0;
  StatsType mean_ = 0;
  StatsType m2_ = 0;

  SampleDataType min_ = std::numeric_limits<SampleDataType>::max();
  SampleDataType max_ = std::numeric_limits<SampleDataType>::lowest();
};

} // namespace folly
