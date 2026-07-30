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

#include <folly/TimeoutQueue.h>

#include <algorithm>
#include <limits>
#include <vector>

namespace folly {

TimeoutQueue::Id TimeoutQueue::add(
    int64_t now, int64_t delay, Callback callback) { __builtin_trap() /* STUB: not implemented */; }

TimeoutQueue::Id TimeoutQueue::addRepeating(
    int64_t now, int64_t interval, Callback callback) { __builtin_trap() /* STUB: not implemented */; }

int64_t TimeoutQueue::nextExpiration() const { __builtin_trap() /* STUB: not implemented */; }

bool TimeoutQueue::erase(Id id) { __builtin_trap() /* STUB: not implemented */; }

int64_t TimeoutQueue::runInternal(int64_t now, bool onceOnly) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
