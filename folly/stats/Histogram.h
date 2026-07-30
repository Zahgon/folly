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

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

#include <folly/CPortability.h>
#include <folly/Traits.h>
#include <folly/lang/Exception.h>
#include <folly/stats/detail/Bucket.h>

namespace folly {

namespace detail {

/*
 * A helper class to manage a set of histogram buckets.
 */
template <typename T, typename BucketT>
class HistogramBuckets {
 public:
  using ValueType = T;
  using BucketType = BucketT;

  /*
   * Create a set of histogram buckets.
   *
   * One bucket will be created for each bucketSize interval of values within
   * the specified range.  Additionally, one bucket will be created to track
   * all values that fall below the specified minimum, and one bucket will be
   * created for all values above the specified maximum.
   *
   * If (max - min) is not a multiple of bucketSize, the last bucket will cover
   * a smaller range of values than the other buckets.
   *
   * (max - min) must be larger than or equal to bucketSize.
   */
  HistogramBuckets(
      ValueType bucketSize,
      ValueType min,
      ValueType max,
      const BucketType& defaultBucket);

  /* Returns the bucket size of each bucket in the histogram. */
  ValueType getBucketSize() const { __builtin_trap() /* STUB: not implemented */; }

  /* Returns the min value at which bucketing begins. */
  ValueType getMin() const { __builtin_trap() /* STUB: not implemented */; }

  /* Returns the max value at which bucketing ends. */
  ValueType getMax() const { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Returns the number of buckets.
   *
   * This includes the total number of buckets for the [min, max) range,
   * plus 2 extra buckets, one for handling values less than min, and one for
   * values greater than max.
   */
  size_t getNumBuckets() const { __builtin_trap() /* STUB: not implemented */; }

  /* Returns the bucket index into which the given value would fall. */
  size_t getBucketIdx(ValueType value) const;

  /* Returns the bucket for the specified value */
  BucketType& getByValue(ValueType value) { __builtin_trap() /* STUB: not implemented */; }

  /* Returns the bucket for the specified value */
  const BucketType& getByValue(ValueType value) const { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Returns the bucket at the specified index.
   *
   * Note that index 0 is the bucket for all values less than the specified
   * minimum.  Index 1 is the first bucket in the specified bucket range.
   */
  BucketType& getByIndex(size_t idx) { __builtin_trap() /* STUB: not implemented */; }

  /* Returns the bucket at the specified index. */
  const BucketType& getByIndex(size_t idx) const { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Returns the minimum threshold for the bucket at the given index.
   *
   * The bucket at the specified index will store values in the range
   * [bucketMin, bucketMin + bucketSize), or [bucketMin, max), if the overall
   * max is smaller than bucketMin + bucketSize.
   */
  ValueType getBucketMin(size_t idx) const { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Returns the maximum threshold for the bucket at the given index.
   *
   * The bucket at the specified index will store values in the range
   * [bucketMin, bucketMin + bucketSize), or [bucketMin, max), if the overall
   * max is smaller than bucketMin + bucketSize.
   */
  ValueType getBucketMax(size_t idx) const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Computes the total number of values stored across all buckets.
   *
   * Runs in O(numBuckets)
   *
   * @param countFn A function that takes a const BucketType&, and returns the
   *                number of values in that bucket
   * @return Returns the total number of values stored across all buckets
   */
  template <typename CountFn>
  uint64_t computeTotalCount(CountFn countFromBucket) const;

  /**
   * Determine which bucket the specified percentile falls into.
   *
   * Looks for the bucket that contains the Nth percentile data point.
   *
   * @param pct     The desired percentile to find, as a value from 0.0 to 1.0.
   * @param countFn A function that takes a const BucketType&, and returns the
   *                number of values in that bucket.
   * @param lowPct  The lowest percentile stored in the selected bucket will be
   *                returned via this parameter.
   * @param highPct The highest percentile stored in the selected bucket will
   *                be returned via this parameter.
   *
   * @return Returns the index of the bucket that contains the Nth percentile
   *         data point.
   */
  template <typename CountFn>
  size_t getPercentileBucketIdx(
      double pct,
      CountFn countFromBucket,
      double* lowPct = nullptr,
      double* highPct = nullptr) const;

  /**
   * Estimate the value at the specified percentile.
   *
   * @param pct     The desired percentile to find, as a value from 0.0 to 1.0.
   * @param countFn A function that takes a const BucketType&, and returns the
   *                number of values in that bucket.
   * @param avgFn   A function that takes a const BucketType&, and returns the
   *                average of all the values in that bucket.
   *
   * @return Returns an estimate for N, where N is the number where exactly pct
   *         percentage of the data points in the histogram are less than N.
   */
  template <typename CountFn, typename AvgFn>
  ValueType getPercentileEstimate(
      double pct, CountFn countFromBucket, AvgFn avgFromBucket) const;

  /*
   * Iterator access to the buckets.
   *
   * Note that the first bucket is for all values less than min, and the last
   * bucket is for all values greater than max.  The buckets tracking values in
   * the [min, max) actually start at the second bucket.
   */
  typename std::vector<BucketType>::const_iterator begin() const { __builtin_trap() /* STUB: not implemented */; }
  typename std::vector<BucketType>::iterator begin() { __builtin_trap() /* STUB: not implemented */; }
  typename std::vector<BucketType>::const_iterator end() const { __builtin_trap() /* STUB: not implemented */; }
  typename std::vector<BucketType>::iterator end() { __builtin_trap() /* STUB: not implemented */; }

 private:
  static constexpr bool kIsExact = std::numeric_limits<ValueType>::is_exact;
  ValueType bucketSize_;
  ValueType min_;
  ValueType max_;
  std::vector<BucketType> buckets_;
};

} // namespace detail

/*
 * A basic histogram class.
 *
 * Groups data points into equally-sized buckets, and stores the overall sum of
 * the data points in each bucket, as well as the number of data points in the
 * bucket.
 *
 * The caller must specify the minimum and maximum data points to expect ahead
 * of time, as well as the bucket width.
 */
template <typename T>
class Histogram {
 public:
  using ValueType = T;
  using Bucket = detail::Bucket<T>;

  Histogram(ValueType bucketSize, ValueType min, ValueType max)
      : buckets_(bucketSize, min, max, Bucket()) { __builtin_trap() /* STUB: not implemented */; }

  /* Add a data point to the histogram */
  void addValue(ValueType value) { __builtin_trap() /* STUB: not implemented */; }

  /* Add multiple same data points to the histogram */
  void addRepeatedValue(ValueType value, uint64_t nSamples) { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Remove a data point to the histogram
   *
   * Note that this method does not actually verify that this exact data point
   * had previously been added to the histogram; it merely subtracts the
   * requested value from the appropriate bucket's sum.
   */
  void removeValue(ValueType value) { __builtin_trap() /* STUB: not implemented */; }

  /* Remove multiple same data points from the histogram */
  void removeRepeatedValue(ValueType value, uint64_t nSamples) { __builtin_trap() /* STUB: not implemented */; }

  /* Remove all data points from the histogram */
  void clear() { __builtin_trap() /* STUB: not implemented */; }

  /* Subtract another histogram data from the histogram */
  void subtract(const Histogram& hist) { __builtin_trap() /* STUB: not implemented */; }

  /* Merge two histogram data together */
  void merge(const Histogram& hist) { __builtin_trap() /* STUB: not implemented */; }

  /* Copy bucket values from another histogram */
  void copy(const Histogram& hist) { __builtin_trap() /* STUB: not implemented */; }

  /* Returns the bucket size of each bucket in the histogram. */
  ValueType getBucketSize() const { __builtin_trap() /* STUB: not implemented */; }
  /* Returns the min value at which bucketing begins. */
  ValueType getMin() const { __builtin_trap() /* STUB: not implemented */; }
  /* Returns the max value at which bucketing ends. */
  ValueType getMax() const { __builtin_trap() /* STUB: not implemented */; }
  /* Returns the number of buckets */
  size_t getNumBuckets() const { __builtin_trap() /* STUB: not implemented */; }

  /* Returns the specified bucket (for reading only!) */
  const Bucket& getBucketByIndex(size_t idx) const { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Returns the minimum threshold for the bucket at the given index.
   *
   * The bucket at the specified index will store values in the range
   * [bucketMin, bucketMin + bucketSize), or [bucketMin, max), if the overall
   * max is smaller than bucketMin + bucketSize.
   */
  ValueType getBucketMin(size_t idx) const { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Returns the maximum threshold for the bucket at the given index.
   *
   * The bucket at the specified index will store values in the range
   * [bucketMin, bucketMin + bucketSize), or [bucketMin, max), if the overall
   * max is smaller than bucketMin + bucketSize.
   */
  ValueType getBucketMax(size_t idx) const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Computes the total number of values stored across all buckets.
   *
   * Runs in O(numBuckets)
   */
  uint64_t computeTotalCount() const { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Get the bucket that the specified percentile falls into
   *
   * The lowest and highest percentile data points in returned bucket will be
   * returned in the lowPct and highPct arguments, if they are not nullptr.
   */
  size_t getPercentileBucketIdx(
      double pct, double* lowPct = nullptr, double* highPct = nullptr) const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Estimate the value at the specified percentile.
   *
   * @param pct     The desired percentile to find, as a value from 0.0 to 1.0.
   *
   * @return Returns an estimate for N, where N is the number where exactly pct
   *         percentage of the data points in the histogram are less than N.
   */
  ValueType getPercentileEstimate(double pct) const { __builtin_trap() /* STUB: not implemented */; }

  /*
   * Get a human-readable string describing the histogram contents
   */
  std::string debugString() const;

  /*
   * Write the histogram contents in tab-separated values (TSV) format.
   * Format is "min max count sum".
   */
  void toTSV(std::ostream& out, bool skipEmptyBuckets = true) const;

  struct CountFromBucket {
    uint64_t operator()(const Bucket& bucket) const { __builtin_trap() /* STUB: not implemented */; }
  };
  struct AvgFromBucket {
    ValueType operator()(const Bucket& bucket) const { __builtin_trap() /* STUB: not implemented */; }
  };

 private:
  template <typename S>
  static constexpr auto to_unsigned(S s) { return {}; }

  detail::HistogramBuckets<ValueType, Bucket> buckets_;
};

} // namespace folly

#include <folly/stats/Histogram-inl.h>
