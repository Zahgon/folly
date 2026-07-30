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

#include <folly/debugging/exception_tracer/SmartExceptionTracer.h>

#include <glog/logging.h>
#include <folly/MapUtil.h>
#include <folly/ScopeGuard.h>
#include <folly/Synchronized.h>
#include <folly/container/F14Map.h>
#include <folly/debugging/exception_tracer/ExceptionTracerLib.h>
#include <folly/debugging/exception_tracer/SmartExceptionTracerSingleton.h>
#include <folly/debugging/exception_tracer/StackTrace.h>
#include <folly/lang/Exception.h>

#if FOLLY_HAVE_ELF && FOLLY_HAVE_DWARF

#if FOLLY_HAS_EXCEPTION_TRACER

namespace folly {
namespace exception_tracer {
namespace {

std::atomic_bool loggedMessage{false};

// ExceptionMetaFunc takes a `const ExceptionMeta&` and
// returns a pair of iterators to represent a range of addresses for
// the stack frames to use.
template <typename ExceptionMetaFunc>
ExceptionInfo getTraceWithFunc(
    void* ex, const std::type_info* typeInfo, ExceptionMetaFunc func) { __builtin_trap() /* STUB: not implemented */; }

template <typename ExceptionMetaFunc>
ExceptionInfo getTraceWithFunc(
    const std::exception_ptr& ptr, ExceptionMetaFunc func) { __builtin_trap() /* STUB: not implemented */; }

template <typename ExceptionMetaFunc>
ExceptionInfo getTraceWithFunc(
    const std::exception& e, ExceptionMetaFunc func) { __builtin_trap() /* STUB: not implemented */; }

template <typename ExceptionMetaFunc>
ExceptionInfo getTraceWithFunc(
    const exception_wrapper& ew, ExceptionMetaFunc func) { __builtin_trap() /* STUB: not implemented */; }

auto getAsyncStackTraceItPair(const detail::ExceptionMeta& meta) { __builtin_trap() /* STUB: not implemented */; }

auto getNormalStackTraceItPair(const detail::ExceptionMeta& meta) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

ExceptionInfo getTrace(const std::exception_ptr& ptr) { __builtin_trap() /* STUB: not implemented */; }

ExceptionInfo getTrace(const exception_wrapper& ew) { __builtin_trap() /* STUB: not implemented */; }

ExceptionInfo getTrace(const std::exception& ex) { __builtin_trap() /* STUB: not implemented */; }

ExceptionInfo getAsyncTrace(const std::exception_ptr& ptr) { __builtin_trap() /* STUB: not implemented */; }

ExceptionInfo getAsyncTrace(const exception_wrapper& ew) { __builtin_trap() /* STUB: not implemented */; }

ExceptionInfo getAsyncTrace(const std::exception& ex) { __builtin_trap() /* STUB: not implemented */; }

} // namespace exception_tracer
} // namespace folly

#endif //  FOLLY_HAS_EXCEPTION_TRACER

#endif // FOLLY_HAVE_ELF && FOLLY_HAVE_DWARF
