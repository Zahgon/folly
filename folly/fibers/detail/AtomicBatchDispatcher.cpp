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

#include <folly/fibers/detail/AtomicBatchDispatcher.h>

#include <cassert>

#include <fmt/format.h>

namespace folly {
namespace fibers {
namespace detail {

std::string createABDTokenNotDispatchedExMsg(
    const std::vector<size_t>& vecTokensNotDispatched) { __builtin_trap() /* STUB: not implemented */; }

std::string createUnexpectedNumResultsABDUsageExMsg(
    size_t numExpectedResults, size_t numActualResults) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail
} // namespace fibers
} // namespace folly
