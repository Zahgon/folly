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

#include <folly/Benchmark.h>

#include <glog/logging.h>

#include <algorithm>
#include <cmath>
#include <sstream>
#include <vector>

namespace folly {
namespace detail {

inline constexpr const char* kANSIBold = "\033[1m";
inline constexpr const char* kANSIBoldGreen = "\033[1;32m";
inline constexpr const char* kANSIBoldYellow = "\033[1;33m";
inline constexpr const char* kANSIBoldRed = "\033[1;31m";
inline constexpr const char* kANSIReset = "\033[0m";

// Below 10ps, keep the row in the output instead of timing out on relative
// precision that has no stable meaning near zero.
inline constexpr double kBenchmarkPrecisionFloorNs = 0.01;

// Confidence interval for a percentile estimate.
struct PercentileCI {
  double lo;
  double hi;
  double estimate;

  double relWidth() const { __builtin_trap() /* STUB: not implemented */; }

  double width() const { __builtin_trap() /* STUB: not implemented */; }
};

inline double precisionBudgetNs(double estimate, double targetPrecisionPct) { __builtin_trap() /* STUB: not implemented */; }

// Sample container with statistical methods. Sorts on construction.
class SortedSamples {
 public:
  explicit SortedSamples(std::vector<double> samples)
      : samples_(std::move(samples)) { __builtin_trap() /* STUB: not implemented */; }

  size_t size() const { __builtin_trap() /* STUB: not implemented */; }

  // Returns the value at the given percentile (0-100).
  // Uses linear interpolation between floor and ceil indices.
  double percentile(double pct) const { __builtin_trap() /* STUB: not implemented */; }

  // Returns CI bounds and estimate for the given percentile.
  //
  // Normal approximation to binomial distribution of order statistics.  The
  // expected position of the p-quantile is (n-1)*p with SE = sqrt(n*p*(1-p)).
  // Conservative for small n, but adequate for n >= 20 that's typical here.
  PercentileCI percentileCI(double pct, double zScore = 1.96) const { __builtin_trap() /* STUB: not implemented */; }

  // Convenience method: returns CI relative width, or 100.0 if < 2 samples.
  double percentileCIRelWidth(double pct, double zScore = 1.96) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  std::vector<double> samples_;
};

// Split-half stability stats for detecting oscillation.
struct StabilityStats {
  PercentileCI firstHalf;
  PercentileCI secondHalf;
  bool isStable;
};

// Compute split-half stability: are the first-half and second-half estimates
// within each other's CIs (with epsilon tolerance)?  Needs at least 4 samples.
StabilityStats computeStabilityStats(
    const std::vector<double>& samples,
    double percentile,
    // Determines epsilon -- inter-half drift below 1/2 of the target precision
    // does not meaningfully affect the final answer.
    double targetPrecisionPct);

struct AdaptiveOptions {
  int64_t sliceUsec;
  double targetPercentile;
  double targetPrecisionPct;
  size_t minSamples;
  double minSecs;
  int32_t maxSecs;
  bool verbose;
  bool quiet;

  std::string toString() const { __builtin_trap() /* STUB: not implemented */; }
};

struct AdaptiveResult {
  std::vector<BenchmarkResult> results;
  size_t totalRounds = 0;
};

AdaptiveResult runBenchmarksAdaptive(
    const std::vector<const BenchmarkRegistration*>&,
    const BenchmarkFun& baseline,
    const BenchmarkFun& suspenderBaseline,
    const AdaptiveOptions&);

// Given current `iterCount` and the duration of the last sample, compute a new
// `iterCount` that would make the next sample closer to `target` duration.
// Monotonically increasing: returns `max(iterCount, candidate)`.
size_t recalibrateIterCount(
    size_t iterCount,
    std::chrono::nanoseconds target,
    std::chrono::nanoseconds dur);

} // namespace detail
} // namespace folly
