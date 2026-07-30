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

#include <folly/Benchmark.h>

#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>
#include <limits>
#include <map>
#include <memory>
#include <numeric>
#include <sstream>
#include <utility>
#include <vector>

#include <folly/FileUtil.h>
#include <folly/MapUtil.h>
#include <folly/Overload.h>
#include <folly/String.h>
#include <folly/detail/BenchmarkAdaptive.h>
#include <folly/detail/PerfScoped.h>
#include <folly/json/json.h>

// This needs to be at the end because some versions end up including
// Windows.h without defining NOMINMAX, which breaks uses
// of `std::numeric_limits<T>::max()`. We explicitly define NOMINMAX here
// explicitly instead.
#define NOMINMAX 1
#include <boost/regex.hpp>

using namespace std;

// === For benchmark+test combos that gate on `FLAGS_benchmark` ===

FOLLY_GFLAGS_DEFINE_bool(benchmark, false, "Run benchmarks.");

// === Mode ===

FOLLY_GFLAGS_DEFINE_string(
    bm_mode,
    "best-of",
    "'best-of' (default) or 'adaptive'. "
    "Adaptive interleaves samples across all benchmarks to cancel "
    "correlated noise, and runs until the target percentile estimate "
    "is both stable and precise. "
    "Set --bm_max_secs=20-30 for reliable results. "
    "See BenchmarkAdaptive.md.");

// === Benchmark selection ===

FOLLY_GFLAGS_DEFINE_string(
    bm_regex, "", "Only run benchmarks whose names match this regex.");

FOLLY_GFLAGS_DEFINE_string(
    bm_file_regex,
    "",
    "Only run benchmarks whose source filenames match this regex.");

FOLLY_GFLAGS_DEFINE_bool(
    bm_list, false, "Print benchmark names and exit without running.");

// === Adaptive: convergence target ===

FOLLY_GFLAGS_DEFINE_double(
    bm_target_percentile,
    33.3,
    "Adaptive: which percentile of per-slice iteration timings to report. "
    "Default 33.3 approximates the median of good runs, rejecting transient "
    "slowdowns. Higher values (e.g. 90) capture tail behavior. "
    "For comparison, best-of mode always reports the minimum (p0).");

FOLLY_GFLAGS_DEFINE_double(
    bm_target_precision_pct,
    0.4,
    "Adaptive: measurement precision target. A benchmark converges "
    "when the 95% confidence interval around the target percentile "
    "is narrower than this percentage of the estimate. E.g. 0.4 "
    "means the CI for a 100ns benchmark must be under 0.4ns wide. "
    "Tighter values (e.g. 0.1) need longer --bm_max_secs or a "
    "quieter system.");

// === How long to measure ===

FOLLY_GFLAGS_DEFINE_int32(
    bm_max_secs,
    1,
    "Maximum seconds per benchmark. Adaptive: set to 20-30 for "
    "robust results on noisy systems. Default 1s is for quick "
    "iteration.");

FOLLY_GFLAGS_DEFINE_double(
    bm_min_secs,
    0.1,
    "Adaptive: minimum seconds per benchmark before it can converge. "
    "Ensures enough elapsed time to observe system jitter.");

FOLLY_GFLAGS_DEFINE_uint32(
    bm_min_samples,
    20,
    "Adaptive: minimum samples per benchmark before it can converge. "
    "Ensures enough data points for stable percentile and CI "
    "estimates.");

// Best-of mode only:

FOLLY_GFLAGS_DEFINE_int32(
    bm_min_iters,
    1,
    "Best-of: minimum iterations per measurement. The inner loop "
    "doubles from this until duration exceeds --bm_slice_usec.");

FOLLY_GFLAGS_DEFINE_int64(
    bm_max_iters, 1 << 30, "Best-of: maximum iterations per measurement.");

FOLLY_GFLAGS_DEFINE_uint32(
    bm_max_trials,
    1000,
    "Best-of: maximum number of measurement trials (epochs). "
    "The best (minimum-time) trial is reported.");

// === Measurement slice duration ===

FOLLY_GFLAGS_DEFINE_int64(
    bm_slice_usec,
    1000,
    "Duration in microseconds of each contiguous measurement slice. "
    "Values below 1000 risk harness interference affecting results.");

FOLLY_GFLAGS_DEFINE_int64(
    bm_min_usec,
    1000,
    "Deprecated: use --bm_slice_usec (same meaning, same units).");

// === Instrumentation & diagnostics (mode-agnostic) ===

FOLLY_GFLAGS_DEFINE_bool(
    bm_warm_up_iteration,
    false,
    "Run one iteration of each benchmark before measuring, to warm "
    "caches and trigger lazy initialization. Automatically enabled "
    "when --bm_perf_args is set.");

#if FOLLY_PERF_IS_SUPPORTED
FOLLY_GFLAGS_DEFINE_string(
    bm_perf_args,
    "",
    "Attach `perf` during measurement (skips the first iteration "
    "for setup). Example: --bm_perf_args=\"record -g\"");
#endif

FOLLY_GFLAGS_DEFINE_bool(
    bm_verbose,
    false,
    "Log more diagnostic details: convergence progress and baseline "
    "stats (adaptive), measurement phases (best-of).");

FOLLY_GFLAGS_DEFINE_bool(
    bm_quiet, false, "Silence non-actionable diagnostics.");

// === Output & comparison (mode-agnostic) ===

FOLLY_GFLAGS_DEFINE_bool(json, false, "Print results in JSON format.");

FOLLY_GFLAGS_DEFINE_string(
    bm_json_verbose,
    "",
    "Write verbose JSON to this file (for BenchmarkCompare or "
    "--bm_relative_to). Written regardless of --json.");

FOLLY_GFLAGS_DEFINE_string(
    bm_relative_to,
    "",
    "Print results relative to a previous JSON dump "
    "(produced by --bm_json_verbose).");

FOLLY_GFLAGS_DEFINE_uint32(
    bm_result_width_chars, 76, "Width of the results table in characters.");

// === Profiling with constant iterations (best-of mode only) ===

FOLLY_GFLAGS_DEFINE_bool(
    bm_profile,
    false,
    "Best-of: run each benchmark with a fixed iteration count "
    "(--bm_profile_iters) for external profiling. Results will be "
    "jittery -- not for measurement.");

FOLLY_GFLAGS_DEFINE_int64(
    bm_profile_iters,
    1000,
    "Best-of: number of iterations when --bm_profile is set.");

// === Avoid ===

FOLLY_GFLAGS_DEFINE_bool(
    bm_estimate_time,
    false,
    "Best-of: alternative measurement strategy that reports the "
    "geometric mean of p25-p75 latencies. Slower than best-of mode, "
    "with unclear benefits. "
    "Prefer --bm_mode=adaptive for noise-robust measurements.");

namespace folly {
namespace detail {

BenchmarkingState<std::chrono::high_resolution_clock>& globalBenchmarkState() { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

using BenchmarkFun = std::function<detail::TimeIterData(unsigned int)>;

#define FB_FOLLY_GLOBAL_BENCHMARK_BASELINE fbFollyGlobalBenchmarkBaseline
#define FB_FOLLY_GLOBAL_BENCHMARK_SUSPENDER_BASELINE \
  fbFollyGlobalBenchmarkSuspenderBaseline
#define FB_STRINGIZE_X2(x) FOLLY_PP_STRINGIZE(x)

constexpr const char kGlobalBenchmarkBaseline[] =
    FB_STRINGIZE_X2(FB_FOLLY_GLOBAL_BENCHMARK_BASELINE);

constexpr const char kGlobalBenchmarkSuspenderBaseline[] =
    FB_STRINGIZE_X2(FB_FOLLY_GLOBAL_BENCHMARK_SUSPENDER_BASELINE);

// Add the global baseline
BENCHMARK(FB_FOLLY_GLOBAL_BENCHMARK_BASELINE) {
#ifdef _MSC_VER
  _ReadWriteBarrier();
#else
  asm volatile("");
#endif
}

// Add the suspender overhead baseline
BENCHMARK(FB_FOLLY_GLOBAL_BENCHMARK_SUSPENDER_BASELINE) {
  BENCHMARK_SUSPEND {}
}

#undef FB_STRINGIZE_X2
#undef FB_FOLLY_GLOBAL_BENCHMARK_BASELINE

static std::pair<double, UserCounters> runBenchmarkGetNSPerIteration(
    const BenchmarkFun& fun, const double globalBaseline, int64_t sliceUsec) { __builtin_trap() /* STUB: not implemented */; }

static std::pair<double, UserCounters> runBenchmarkGetNSPerIterationEstimate(
    const BenchmarkFun& fun, const double globalBaseline) { __builtin_trap() /* STUB: not implemented */; }

static std::pair<double, UserCounters> runProfilingGetNSPerIteration(
    const BenchmarkFun& fun, const double globalBaseline) { __builtin_trap() /* STUB: not implemented */; }

struct ScaleInfo {
  double boundary;
  const char* suffix;
};

static const ScaleInfo kTimeSuffixes[]{
    {365.25 * 24 * 3600, "years"},
    {24 * 3600, "days"},
    {3600, "hr"},
    {60, "min"},
    {1, "s"},
    {1E-3, "ms"},
    {1E-6, "us"},
    {1E-9, "ns"},
    {1E-12, "ps"},
    {1E-15, "fs"},
    {0, nullptr},
};

static const ScaleInfo kMetricSuffixes[]{
    {1E24, "Y"}, // yotta
    {1E21, "Z"}, // zetta
    {1E18, "X"}, // "exa" written with suffix 'X' so as to not create
                 //   confusion with scientific notation
    {1E15, "P"}, // peta
    {1E12, "T"}, // terra
    {1E9, "G"}, // giga
    {1E6, "M"}, // mega
    {1E3, "K"}, // kilo
    {1, ""},
    {1E-3, "m"}, // milli
    {1E-6, "u"}, // micro
    {1E-9, "n"}, // nano
    {1E-12, "p"}, // pico
    {1E-15, "f"}, // femto
    {1E-18, "a"}, // atto
    {1E-21, "z"}, // zepto
    {1E-24, "y"}, // yocto
    {0, nullptr},
};

static string humanReadable(
    double n, unsigned int decimals, const ScaleInfo* scales) { __builtin_trap() /* STUB: not implemented */; }

namespace detail {
string readableTime(double n, unsigned int decimals) { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail

static string metricReadable(double n, unsigned int decimals) { __builtin_trap() /* STUB: not implemented */; }

namespace {

constexpr std::string_view kUnitHeaders = "relative  time/iter   iters/s";
constexpr std::string_view kUnitHeadersPadding = "     ";

std::string headerContents(std::string_view file, size_t columns) { __builtin_trap() /* STUB: not implemented */; }

class BenchmarkResultsPrinter {
 public:
  explicit BenchmarkResultsPrinter(
      std::set<std::string> counterNames = {},
      std::ostream* os = &std::cout,
      std::string_view indent = "",
      size_t columnsAdjust = 0)
      : counterNames_(std::move(counterNames)),
        namesLength_{std::accumulate(
            counterNames_.begin(),
            counterNames_.end(),
            size_t{0},
            [](size_t acc, auto&& name) { return acc + 2 + name.length(); })},
        os_(os),
        indent_(indent),
        columns_(FLAGS_bm_result_width_chars + namesLength_ - columnsAdjust) { __builtin_trap() /* STUB: not implemented */; }

  void separator(char pad) { __builtin_trap() /* STUB: not implemented */; }

  void header(std::string_view file) { __builtin_trap() /* STUB: not implemented */; }

  void print(
      const vector<detail::BenchmarkResult>& data,
      const std::vector<std::string>& annotations = {}) { __builtin_trap() /* STUB: not implemented */; }

 private:
  bool isBaselineSet() { __builtin_trap() /* STUB: not implemented */; }

  void line(std::string_view s) { __builtin_trap() /* STUB: not implemented */; }

  std::set<std::string> counterNames_;
  size_t namesLength_{0};
  std::ostream* os_;
  std::string indent_;
  size_t columns_{0};
  double baselineNsPerIter_{numeric_limits<double>::max()};
  string lastFile_;
};
} // namespace

static void printBenchmarkResultsAsJson(
    const vector<detail::BenchmarkResult>& data) { __builtin_trap() /* STUB: not implemented */; }

void benchmarkResultsToDynamic(
    const vector<detail::BenchmarkResult>& data, dynamic& out) { __builtin_trap() /* STUB: not implemented */; }

void benchmarkResultsFromDynamic(
    const dynamic& d, vector<detail::BenchmarkResult>& results) { __builtin_trap() /* STUB: not implemented */; }

static pair<StringPiece, StringPiece> resultKey(
    const detail::BenchmarkResult& result) { __builtin_trap() /* STUB: not implemented */; }

void printResultComparison(
    const vector<detail::BenchmarkResult>& base,
    const vector<detail::BenchmarkResult>& test) { __builtin_trap() /* STUB: not implemented */; }

void checkRunMode() { __builtin_trap() /* STUB: not implemented */; }

namespace {

struct BenchmarksToRun {
  const detail::BenchmarkRegistration* baseline = nullptr;
  const detail::BenchmarkRegistration* suspenderBaseline = nullptr;
  std::vector<const detail::BenchmarkRegistration*> benchmarks;
  std::vector<size_t> separatorsAfter;
};

void addSeparator(BenchmarksToRun& res) { __builtin_trap() /* STUB: not implemented */; }

BenchmarksToRun selectBenchmarksToRun(
    const std::vector<detail::BenchmarkRegistration>& benchmarks) { __builtin_trap() /* STUB: not implemented */; }

void maybeRunWarmUpIteration(const BenchmarksToRun& toRun) { __builtin_trap() /* STUB: not implemented */; }

class ShouldDrawLineTracker {
 public:
  explicit ShouldDrawLineTracker(const std::vector<size_t>& separatorsAfter)
      : separatorsAfter_(&separatorsAfter) { __builtin_trap() /* STUB: not implemented */; }

  bool operator()() { __builtin_trap() /* STUB: not implemented */; }

 private:
  const std::vector<std::size_t>* separatorsAfter_;
  std::size_t curI_ = 0;
  std::size_t drawAfterI_ = 0;
};

// Helper for adaptive mode
auto runAdaptiveMode(
    auto* printer, const BenchmarksToRun& toRun, int64_t sliceUsec) { __builtin_trap() /* STUB: not implemented */; }

// Returns true when a user overrode a gflag on the command line.
bool userSetGflag([[maybe_unused]] const char* name) { __builtin_trap() /* STUB: not implemented */; }

// Check that no mode-incompatible flags were explicitly set.
void validateFlagCombinations() { __builtin_trap() /* STUB: not implemented */; }

// Resolve `--bm_slice_usec` / `--bm_min_usec` (deprecated alias).
int64_t resolveSliceUsec() { __builtin_trap() /* STUB: not implemented */; }

std::pair<std::set<std::string>, std::vector<detail::BenchmarkResult>>
runBenchmarksWithPrinterImpl(
    BenchmarkResultsPrinter* FOLLY_NULLABLE printer,
    const BenchmarksToRun& toRun) {
  vector<detail::BenchmarkResult> results;
  results.reserve(toRun.benchmarks.size());

  auto const sliceUsec = resolveSliceUsec();
  if (sliceUsec < 1000) {
    LOG(WARNING) << detail::kANSIBoldYellow << "--bm_slice_usec=" << sliceUsec
                 << " is below 1000; benchmark harness overhead may "
                 << "interfere with results." << detail::kANSIReset;
  }

  validateFlagCombinations();

  // PLEASE KEEP QUIET. MEASUREMENTS IN PROGRESS.

  // Adaptive mode: interleaved sampling with paired correction for both
  // baseline and suspender overhead. Does NOT set suspenderOverhead static;
  // instead uses late correction based on suspensionCount.
  if (FLAGS_bm_mode == "adaptive") {
    return runAdaptiveMode(printer, toRun, sliceUsec);
  }
  // Encourage users to try `adaptive` when `--bm_mode` was not passed.
  if (!userSetGflag("bm_mode")) {
    std::cerr
        << "NOTE: Default may change to " << detail::kANSIBold
        << "faster & more robust `--bm_mode=adaptive`." << detail::kANSIReset
        << "\n"
        << "      Details in BenchmarkAdaptive.md.\n"
        << "Pass `--bm_mode=best-of` to keep current behavior -- report trial "
        << "with lowest\n"
        << "iteration cost, each `1-2 * bm_slice_usec` long, repeated per "
        << "benchmark up to\n"
        << "`bm_max_trials` or `bm_max_secs`.\n";
  }

  // Best-of mode: measure suspender overhead upfront and set static for
  // immediate correction in tally().
  if (FLAGS_bm_verbose) {
    LOG(INFO) << "Measuring suspenderBaseline...";
  }
  auto const globalSuspenderBaseline = runBenchmarkGetNSPerIteration(
      toRun.suspenderBaseline->func, 0, sliceUsec);

  BenchmarkSuspender::suspenderOverhead = chrono::nanoseconds(
      static_cast<chrono::high_resolution_clock::rep>(
          globalSuspenderBaseline.first));

  if (FLAGS_bm_verbose) {
    LOG(INFO) << "suspenderOverhead=" << globalSuspenderBaseline.first
              << " ns/iter";
  }

  if (FLAGS_bm_verbose) {
    LOG(INFO) << "Measuring globalBaseline...";
  }
  auto const globalBaseline =
      runBenchmarkGetNSPerIteration(toRun.baseline->func, 0, sliceUsec);
  if (FLAGS_bm_verbose) {
    LOG(INFO) << "globalBaseline=" << globalBaseline.first << " ns/iter";
  }

  std::set<std::string> counterNames;
  ShouldDrawLineTracker shouldDrawLineTracker(toRun.separatorsAfter);
  for (std::size_t i = 0; i != toRun.benchmarks.size(); ++i) {
    std::pair<double, UserCounters> elapsed;
    const detail::BenchmarkRegistration& bm = *toRun.benchmarks[i];
    bool shouldDrawLineAfter = shouldDrawLineTracker();

    if (FLAGS_bm_profile) {
      elapsed = runProfilingGetNSPerIteration(bm.func, globalBaseline.first);
    } else {
      elapsed = FLAGS_bm_estimate_time
          ? runBenchmarkGetNSPerIterationEstimate(bm.func, globalBaseline.first)
          : runBenchmarkGetNSPerIteration(
                bm.func, globalBaseline.first, sliceUsec);
    }

    // if customized user counters is used, it cannot print the result in real
    // time as it needs to run all cases first to know the complete set of
    // counters have been used, then the header can be printed out properly
    if (printer != nullptr) {
      printer->print({{bm.file, bm.name, elapsed.first, elapsed.second}});
      if (shouldDrawLineAfter) {
        printer->separator('-');
      }
    }
    results.push_back({bm.file, bm.name, elapsed.first, elapsed.second});

    // get all counter names
    for (auto const& kv : elapsed.second) {
      counterNames.insert(kv.first);
    }
  }

  // MEASUREMENTS DONE.

  return std::make_pair(std::move(counterNames), std::move(results));
}

std::vector<detail::BenchmarkResult> resultsFromFile(
    const std::string& filename) { __builtin_trap() /* STUB: not implemented */; }

bool writeResultsToFile(
    const std::vector<detail::BenchmarkResult>& results,
    const std::string& filename) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

namespace detail {

std::ostream& operator<<(std::ostream& os, const BenchmarkResult& x) { __builtin_trap() /* STUB: not implemented */; }

bool operator==(const BenchmarkResult& x, const BenchmarkResult& y) { __builtin_trap() /* STUB: not implemented */; }

std::chrono::high_resolution_clock::duration BenchmarkSuspenderBase::timeSpent;
std::chrono::high_resolution_clock::duration
    BenchmarkSuspenderBase::suspenderOverhead;
size_t BenchmarkSuspenderBase::suspensionCount;

void BenchmarkingStateBase::addBenchmarkImpl(
    std::string file, std::string name, BenchmarkFun fun, bool useCounter) { __builtin_trap() /* STUB: not implemented */; }

bool BenchmarkingStateBase::useCounters() const { __builtin_trap() /* STUB: not implemented */; }

std::vector<std::string> BenchmarkingStateBase::getBenchmarkList() { __builtin_trap() /* STUB: not implemented */; }

// static
folly::StringPiece BenchmarkingStateBase::getGlobalBaselineNameForTests() { __builtin_trap() /* STUB: not implemented */; }

folly::StringPiece
BenchmarkingStateBase::getGlobalSuspenderBaselineNameForTests() { __builtin_trap() /* STUB: not implemented */; }

PerfScoped BenchmarkingStateBase::doSetUpPerfScoped(
    const std::vector<std::string>& args) const { __builtin_trap() /* STUB: not implemented */; }

PerfScoped BenchmarkingStateBase::setUpPerfScoped() const { __builtin_trap() /* STUB: not implemented */; }

template <typename Printer>
std::pair<std::set<std::string>, std::vector<BenchmarkResult>>
BenchmarkingStateBase::runBenchmarksWithPrinter(Printer* printer) const { __builtin_trap() /* STUB: not implemented */; }

std::vector<BenchmarkResult> BenchmarkingStateBase::runBenchmarksWithResults()
    const { __builtin_trap() /* STUB: not implemented */; }

std::vector<BenchmarkResult> runBenchmarksWithResults() { __builtin_trap() /* STUB: not implemented */; }

std::string benchmarkResultsToString(
    const std::vector<BenchmarkResult>& results,
    std::string_view indent,
    const std::vector<std::string>& annotations) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

void runBenchmarks() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
