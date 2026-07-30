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

#include <folly/io/async/IoUringBufferPoolSharing.h>

#include <algorithm>
#include <optional>

#include <glog/logging.h>

#include <folly/Function.h>
#include <folly/io/async/Liburing.h>

#if FOLLY_HAS_LIBURING
#include <folly/io/async/IoUringBackend.h>
#endif

namespace folly {

namespace {

#if FOLLY_HAS_LIBURING
struct EbBackend {
  folly::EventBase* evb;
  IoUringBackend* backend;
};

bool compareByZcRxQueueId(const EbBackend& a, const EbBackend& b) { __builtin_trap() /* STUB: not implemented */; }
#endif

bool setupIoUringBufferPoolSharingImpl(
    size_t numIoThreads,
    folly::FunctionRef<folly::EventBase*(size_t)> getEventBase,
    size_t numHwQueues) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

bool setupIoUringBufferPoolSharing(
    std::vector<folly::EventBase*>& eventBases, size_t numHwQueues) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
