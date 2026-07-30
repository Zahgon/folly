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

/*static*/
template <class Q>
QuantileHistogram<Q> QuantileHistogram<Q>::merge(
    Range<const ::folly::QuantileHistogram<Q>*> qhists) { __builtin_trap() /* STUB: not implemented */; }

template <class Q>
QuantileHistogram<Q> QuantileHistogram<Q>::merge(
    Range<const double*> unsortedValues) const { __builtin_trap() /* STUB: not implemented */; }

template <class Q>
void QuantileHistogram<Q>::addValue(double value) { __builtin_trap() /* STUB: not implemented */; }

/*
 * Estimates the value of the given quantile.
 */
template <class Q>
double QuantileHistogram<Q>::estimateQuantile(double q) const { __builtin_trap() /* STUB: not implemented */; }

template <class Q>
std::string QuantileHistogram<Q>::debugString() const { __builtin_trap() /* STUB: not implemented */; }

/*inline*/
template <class Q>
size_t QuantileHistogram<Q>::addValueImpl(
    double value, const decltype(Q::kQuantiles)& oldLocations) { __builtin_trap() /* STUB: not implemented */; }

template <class Q>
void QuantileHistogram<Q>::dcheckSane() const { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
