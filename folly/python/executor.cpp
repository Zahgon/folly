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

#define FOLLY_PYTHON_EXECUTOR_DETAIL_DEFS
#include <folly/python/executor.h>
#include <folly/python/import.h>

namespace folly {
namespace python {

namespace executor_detail {

AsyncioExecutor* (*get_running_executor)(int) = nullptr;
int (*set_executor_for_loop)(PyObject*, AsyncioExecutor*) = nullptr;

void FOLLY_PYTHON_EXECUTOR_API assign_funcs(
    AsyncioExecutor* (*_get_running_executor)(int),
    int (*_set_executor_for_loop)(PyObject*, AsyncioExecutor*)) { __builtin_trap() /* STUB: not implemented */; }

} // namespace executor_detail

int import_folly_executor_impl() { __builtin_trap() /* STUB: not implemented */; }

constinit static import_cache import_folly_executor{
    import_folly_executor_impl, "folly.executor"};

FOLLY_PYTHON_EXECUTOR_API folly::Executor* getExecutor() { __builtin_trap() /* STUB: not implemented */; }

FOLLY_PYTHON_EXECUTOR_API int setExecutorForLoop(
    PyObject* loop, AsyncioExecutor* executor) { __builtin_trap() /* STUB: not implemented */; }

} // namespace python
} // namespace folly
