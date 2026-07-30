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

#include <folly/debugging/exception_tracer/ExceptionTracer.h>

#include <cstdlib>
#include <exception>
#include <iostream>

#include <glog/logging.h>

#include <folly/Portability.h>
#include <folly/String.h>
#include <folly/debugging/exception_tracer/ExceptionAbi.h>
#include <folly/debugging/exception_tracer/StackTrace.h>
#include <folly/debugging/symbolizer/Symbolizer.h>

#if __has_include(<dlfcn.h>)
#include <dlfcn.h>
#endif

#if FOLLY_HAVE_ELF && FOLLY_HAVE_DWARF

#if FOLLY_HAS_EXCEPTION_TRACER

namespace {

using namespace ::folly::exception_tracer;
using namespace ::folly::symbolizer;
using namespace __cxxabiv1;

extern "C" {
const StackTraceStack*
folly_exception_tracer_get_caught_exceptions_stack_trace_stack(void)
    __attribute__((__weak__));
const StackTraceStack*
folly_exception_tracer_get_uncaught_exceptions_stack_trace_stack(void)
    __attribute__((__weak__));
typedef const StackTraceStack* (*GetExceptionStackTraceStackType)();
GetExceptionStackTraceStackType getCaughtExceptionStackTraceStackFn;
GetExceptionStackTraceStackType getUncaughtExceptionStackTraceStackFn;
}

} // namespace

namespace folly {
namespace exception_tracer {

std::ostream& operator<<(std::ostream& out, const ExceptionInfo& info) { __builtin_trap() /* STUB: not implemented */; }

void printExceptionInfo(
    std::ostream& out, const ExceptionInfo& info, int options) { __builtin_trap() /* STUB: not implemented */; }

namespace {

/**
 * Is this a standard C++ ABI exception?
 *
 * Dependent exceptions (thrown via std::rethrow_exception) aren't --
 * exc doesn't actually point to a __cxa_exception structure, but
 * the offset of unwindHeader is correct, so exc->unwindHeader actually
 * returns a _Unwind_Exception object.  Yeah, it's ugly like that.
 *
 * Type of exception_class depends on ABI: on some it is defined as a
 * native endian uint64_t, on others a big endian char[8].
 */
struct ArmAbiTag {};
struct AnyAbiTag {};

[[maybe_unused]] bool isAbiCppException(ArmAbiTag, const char (&klazz)[8]) { __builtin_trap() /* STUB: not implemented */; }

[[maybe_unused]] bool isAbiCppException(AnyAbiTag, const uint64_t& klazz) { __builtin_trap() /* STUB: not implemented */; }

bool isAbiCppException(const __cxa_exception* exc) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

std::vector<ExceptionInfo> getCurrentExceptions() { __builtin_trap() /* STUB: not implemented */; }

namespace {

std::terminate_handler origTerminate = abort;

void dumpExceptionStack(const char* prefix) { __builtin_trap() /* STUB: not implemented */; }

void terminateHandler() { __builtin_trap() /* STUB: not implemented */; }

} // namespace

void installHandlers() { __builtin_trap() /* STUB: not implemented */; }

} // namespace exception_tracer
} // namespace folly

#endif //  FOLLY_HAS_EXCEPTION_TRACER

#endif // FOLLY_HAVE_ELF && FOLLY_HAVE_DWARF
