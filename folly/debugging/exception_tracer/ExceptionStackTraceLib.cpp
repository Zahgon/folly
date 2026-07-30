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

#include <exception>
#include <type_traits>

#include <folly/Utility.h>
#include <folly/debugging/exception_tracer/ExceptionAbi.h>
#include <folly/debugging/exception_tracer/ExceptionTracer.h>
#include <folly/debugging/exception_tracer/ExceptionTracerLib.h>
#include <folly/debugging/exception_tracer/StackTrace.h>
#include <folly/lang/Exception.h>

#if FOLLY_HAVE_ELF && FOLLY_HAVE_DWARF

#if FOLLY_HAS_EXCEPTION_TRACER

using namespace folly::exception_tracer;

namespace {

// If we somehow ended up in an invalid state, we don't want to print any stack
// trace at all because in could be bogus
thread_local bool invalid;

thread_local StackTraceStack uncaughtExceptions;
thread_local StackTraceStack caughtExceptions;

// StackTraceStack should be usable as thread_local for the entire lifetime of
// a thread, and not just up until thread_local variables are destroyed
static_assert(std::is_trivially_destructible_v<StackTraceStack>);
static_assert(folly::is_constexpr_default_constructible_v<StackTraceStack>);

} // namespace

// These functions are exported and may be found via dlsym(RTLD_NEXT, ...)
extern "C" const StackTraceStack*
folly_exception_tracer_get_uncaught_exceptions_stack_trace_stack() { __builtin_trap() /* STUB: not implemented */; }
extern "C" const StackTraceStack*
folly_exception_tracer_get_caught_exceptions_stack_trace_stack() { __builtin_trap() /* STUB: not implemented */; }

namespace folly {

namespace detail {
/// access_cxxabi
///
/// When building folly with thread sanitizer but using a prebuilt libstdc++ or
/// libc++, folly's accesses here are instrumented while the standard library's
/// accesses are not. This can cause false positive data-race reports. This
/// namespace is here as an easy way to set up thread-sanitizer suppressions.
///
/// One scenario is when the __cxa_end_catch folly hook does an access, then the
/// last std::exception_ptr to the same exception is released. The exception_ptr
/// tor does an uninstrumented access and then calls free, which like malloc is
/// instrumented. The thread-sanitizer runtime observes only an access in folly
/// in one thread followed by a call to free in another thread, but does not
/// observe the synchronizing refcount-decrement in between.
///
/// Aside from suppressions, there are two other solutions:
/// * Never access cxxabi data directly.
/// * Use an instrumented build of the standard library when building folly or
///   the application with instrumentation.
namespace access_cxxabi {

static auto get_caught_exceptions_handler_count() { __builtin_trap() /* STUB: not implemented */; }

} // namespace access_cxxabi

} // namespace detail

namespace {

size_t stackDepth(const StackTraceStack& stack) { __builtin_trap() /* STUB: not implemented */; }

void addActiveException() { __builtin_trap() /* STUB: not implemented */; }

void moveTopException(StackTraceStack& from, StackTraceStack& to) { __builtin_trap() /* STUB: not implemented */; }

struct Initializer {
  Initializer() { __builtin_trap() /* STUB: not implemented */; }
};

Initializer initializer;

} // namespace

} // namespace folly

#endif //  FOLLY_HAS_EXCEPTION_TRACER

#endif // FOLLY_HAVE_ELF && FOLLY_HAVE_DWARF
