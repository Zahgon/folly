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

#include <folly/debugging/exception_tracer/ExceptionTracerLib.h>

#include <vector>

#include <folly/Indestructible.h>
#include <folly/Portability.h>
#include <folly/SharedMutex.h>
#include <folly/Synchronized.h>

#if __has_include(<dlfcn.h>)
#include <dlfcn.h>
#endif

#if FOLLY_HAS_EXCEPTION_TRACER

namespace __cxxabiv1 {

extern "C" {
#ifdef FOLLY_INSTALL_STATIC_CXA_FUNCTIONS_WRAPPERS
[[noreturn]] void __real___cxa_throw(
    void* thrownException, std::type_info* type, void (*destructor)(void*));
void* __real___cxa_begin_catch(void* excObj) noexcept;
[[noreturn]] void __real___cxa_rethrow(void);
void __real___cxa_end_catch(void);
#else
__attribute__((__noreturn__)) void __cxa_throw(
    void* thrownException, std::type_info* type, void (*destructor)(void*));
void* __cxa_begin_catch(void* excObj) noexcept;
__attribute__((__noreturn__)) void __cxa_rethrow(void);
void __cxa_end_catch(void);
#endif
}

} // namespace __cxxabiv1

#ifdef FOLLY_INSTALL_STD_RETHROW_EXCEPTION_WRAPPER
extern "C" {
#if __GLIBCXX__
[[noreturn]] void
__real__ZSt17rethrow_exceptionNSt15__exception_ptr13exception_ptrE(
    std::exception_ptr ep);
#endif

#if _LIBCPP_VERSION
[[noreturn]] void __real__ZSt17rethrow_exceptionSt13exception_ptr(
    std::exception_ptr ep);
#endif
} // extern "C"

#endif

using namespace folly::exception_tracer;

namespace {

template <typename Sig>
class CallbackHolder {
 public:
  void registerCallback(Sig& f) { __builtin_trap() /* STUB: not implemented */; }
  void unregisterCallback(Sig& f) { __builtin_trap() /* STUB: not implemented */; }

  // always inline to enforce kInternalFramesNumber
  template <typename... Args>
  FOLLY_ALWAYS_INLINE void invoke(Args... args) { __builtin_trap() /* STUB: not implemented */; }

 private:
  folly::Synchronized<std::vector<Sig*>> callbacks_;
};

} // namespace

namespace folly {
namespace exception_tracer {

#define FOLLY_EXNTRACE_DECLARE_CALLBACK(NAME)                   \
  CallbackHolder<NAME##Sig>& get##NAME##Callbacks() {           \
    static Indestructible<CallbackHolder<NAME##Sig>> Callbacks; \
    return *Callbacks;                                          \
  }                                                             \
  void register##NAME##Callback(NAME##Sig& callback) {          \
    get##NAME##Callbacks().registerCallback(callback);          \
  }                                                             \
  void unregister##NAME##Callback(NAME##Sig& callback) {        \
    get##NAME##Callbacks().unregisterCallback(callback);        \
  }

FOLLY_EXNTRACE_DECLARE_CALLBACK(CxaThrow)
FOLLY_EXNTRACE_DECLARE_CALLBACK(CxaBeginCatch)
FOLLY_EXNTRACE_DECLARE_CALLBACK(CxaRethrow)
FOLLY_EXNTRACE_DECLARE_CALLBACK(CxaEndCatch)
FOLLY_EXNTRACE_DECLARE_CALLBACK(RethrowException)

#undef FOLLY_EXNTRACE_DECLARE_CALLBACK

} // namespace exception_tracer
} // namespace folly

namespace __cxxabiv1 {

#ifdef FOLLY_INSTALL_STATIC_CXA_FUNCTIONS_WRAPPERS
extern "C" {

[[noreturn]] void __wrap___cxa_throw(
    void* thrownException, std::type_info* type, void (*destructor)(void*)) { __builtin_trap() /* STUB: not implemented */; }

[[noreturn]] void __wrap___cxa_rethrow() { __builtin_trap() /* STUB: not implemented */; }

void* __wrap___cxa_begin_catch(void* excObj) noexcept { __builtin_trap() /* STUB: not implemented */; }

void __wrap___cxa_end_catch() { __builtin_trap() /* STUB: not implemented */; }
}

#else

__attribute__((__noreturn__)) void __cxa_throw(
    void* thrownException, std::type_info* type, void (*destructor)(void*)) { __builtin_trap() /* STUB: not implemented */; }

__attribute__((__noreturn__)) void __cxa_rethrow() { __builtin_trap() /* STUB: not implemented */; }

void* __cxa_begin_catch(void* excObj) noexcept { __builtin_trap() /* STUB: not implemented */; }

void __cxa_end_catch() { __builtin_trap() /* STUB: not implemented */; }
#endif

} // namespace __cxxabiv1

#ifdef FOLLY_INSTALL_STD_RETHROW_EXCEPTION_WRAPPER
// Mangled name for std::rethrow_exception
// TODO(tudorb): Dicey, as it relies on the fact that std::exception_ptr
// is typedef'ed to a type in namespace __exception_ptr
extern "C" {

#ifdef __GLIBCXX__
[[noreturn]] void
__wrap__ZSt17rethrow_exceptionNSt15__exception_ptr13exception_ptrE(
    std::exception_ptr ep) { __builtin_trap() /* STUB: not implemented */; }
#endif

#ifdef _LIBCPP_VERSION
[[noreturn]] void __wrap__ZSt17rethrow_exceptionSt13exception_ptr(
    std::exception_ptr ep) { __builtin_trap() /* STUB: not implemented */; }
#endif
}

#else

namespace folly {
constexpr const char* kRethrowExceptionMangledName = kIsGlibcxx
    ? "_ZSt17rethrow_exceptionNSt15__exception_ptr13exception_ptrE"
    : "_ZSt17rethrow_exceptionSt13exception_ptr";
}

namespace std {

__attribute__((__noreturn__)) void rethrow_exception(std::exception_ptr ep) { __builtin_trap() /* STUB: not implemented */; }

} // namespace std
#endif

#endif //  FOLLY_HAS_EXCEPTION_TRACER
