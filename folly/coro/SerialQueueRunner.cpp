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

#include <folly/coro/SerialQueueRunner.h>

#include <functional>
#include <stdexcept>
#include <utility>

#if FOLLY_HAS_COROUTINES

namespace folly::coro {

void SerialQueueRunner::add(Work task) { __builtin_trap() /* STUB: not implemented */; }

void SerialQueueRunner::done() { __builtin_trap() /* STUB: not implemented */; }

Task<> SerialQueueRunner::run() { __builtin_trap() /* STUB: not implemented */; }

void SerialQueueRunner::cancel() { __builtin_trap() /* STUB: not implemented */; }

Task<> SerialQueueRunner::await() { __builtin_trap() /* STUB: not implemented */; }

Task<SerialQueueRunner::PullResult> SerialQueueRunner::pull() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly::coro

#endif
