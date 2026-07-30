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

#include <limits>

#include <folly/io/async/AtomicNotificationQueue.h>

namespace folly {
namespace detail {

template <template <typename> class Atom>
MeteredExecutorImpl<Atom>::MeteredExecutorImpl(
    KeepAlive keepAlive, Options options)
    : options_(std::move(options)), kaInner_(std::move(keepAlive)) { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> class Atom>
MeteredExecutorImpl<Atom>::MeteredExecutorImpl(
    std::unique_ptr<Executor> executor, Options options)
    : MeteredExecutorImpl(getKeepAliveToken(*executor), std::move(options)) { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> class Atom>
std::unique_ptr<QueueObserver> MeteredExecutorImpl<Atom>::setupQueueObserver() { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> class Atom>
template <class F>
void MeteredExecutorImpl<Atom>::modifyState(F f) { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> class Atom>
void MeteredExecutorImpl<Atom>::add(Func func) { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> class Atom>
bool MeteredExecutorImpl<Atom>::pause() { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> class Atom>
bool MeteredExecutorImpl<Atom>::resume() { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> class Atom>
void MeteredExecutorImpl<Atom>::Task::run() && { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> class Atom>
void MeteredExecutorImpl<Atom>::worker() { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> class Atom>
void MeteredExecutorImpl<Atom>::scheduleWorker() { __builtin_trap() /* STUB: not implemented */; }

template <template <typename> class Atom>
MeteredExecutorImpl<Atom>::~MeteredExecutorImpl() { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail
} // namespace folly
