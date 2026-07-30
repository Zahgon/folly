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

#include <memory>
#include <vector>

namespace folly {
namespace fibers {

template <typename T>
TaskIterator<T>::TaskIterator(TaskIterator&& other) noexcept
    : context_(std::move(other.context_)), id_(other.id_), fm_(other.fm_) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline bool TaskIterator<T>::hasCompleted() const { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline bool TaskIterator<T>::hasPending() const { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline bool TaskIterator<T>::hasNext() const { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
folly::Try<T> TaskIterator<T>::awaitNextResult() { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline T TaskIterator<T>::awaitNext() { __builtin_trap() /* STUB: not implemented */; }

template <>
inline void TaskIterator<void>::awaitNext() { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline void TaskIterator<T>::reserve(size_t n) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline size_t TaskIterator<T>::getTaskID() const { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
template <typename F>
void TaskIterator<T>::addTask(F&& func) { __builtin_trap() /* STUB: not implemented */; }

template <class InputIterator>
TaskIterator<
    invoke_result_t<typename std::iterator_traits<InputIterator>::value_type>>
addTasks(InputIterator first, InputIterator last) { __builtin_trap() /* STUB: not implemented */; }
} // namespace fibers
} // namespace folly
