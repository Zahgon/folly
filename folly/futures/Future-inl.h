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

#pragma once

#include <algorithm>
#include <atomic>
#include <cassert>
#include <chrono>
#include <deque>
#include <thread>
#include <type_traits>
#include <utility>

#include <folly/Optional.h>
#include <folly/Traits.h>
#include <folly/container/Foreach.h>
#include <folly/detail/AsyncTrace.h>
#include <folly/executors/ExecutorWithPriority.h>
#include <folly/executors/GlobalExecutor.h>
#include <folly/executors/InlineExecutor.h>
#include <folly/executors/QueuedImmediateExecutor.h>
#include <folly/futures/detail/Core.h>
#include <folly/lang/Pretty.h>

namespace folly {

class Timekeeper;

namespace futures {
namespace detail {
typedef folly::fibers::Baton FutureBatonType;
} // namespace detail
} // namespace futures

namespace detail {
// For access to the singleton in tests.
struct TimekeeperSingletonTag {};
std::shared_ptr<Timekeeper> getTimekeeperSingleton();
} // namespace detail

namespace futures {
namespace detail {

// InvokeResultWrapper and wrapInvoke enable wrapping a result value in its
// nearest Future-type counterpart capable of also carrying an exception.
// e.g.
//    (semi)Future<T> -> (semi)Future<T>           (no change)
//    Try<T>          -> Try<T>                    (no change)
//    void            -> Try<folly::Unit>
//    T               -> Try<T>
template <typename T>
struct InvokeResultWrapperBase {
  template <typename F>
  static T wrapResult(F fn) { __builtin_trap() /* STUB: not implemented */; }
  static T wrapException(exception_wrapper&& e) { __builtin_trap() /* STUB: not implemented */; }
};
template <typename T>
struct InvokeResultWrapper : InvokeResultWrapperBase<Try<T>> {};
template <typename T>
struct InvokeResultWrapper<Try<T>> : InvokeResultWrapperBase<Try<T>> {};
template <typename T>
struct InvokeResultWrapper<SemiFuture<T>>
    : InvokeResultWrapperBase<SemiFuture<T>> {};
template <typename T>
struct InvokeResultWrapper<Future<T>> : InvokeResultWrapperBase<Future<T>> {};
template <>
struct InvokeResultWrapper<void> : InvokeResultWrapperBase<Try<Unit>> {
  template <typename F>
  static Try<Unit> wrapResult(F fn) { __builtin_trap() /* STUB: not implemented */; }
};

template <typename T, typename F>
auto wrapInvoke(folly::Try<T>&& t, F&& f) { __builtin_trap() /* STUB: not implemented */; }

//  Guarantees that the stored functor is destructed before the stored promise
//  may be fulfilled. Assumes the stored functor to be noexcept-destructible.
template <typename T, typename F>
class CoreCallbackState {
  using DF = folly::decay_t<F>;

 public:
  CoreCallbackState(Promise<T>&& promise, F&& func) noexcept(
      noexcept(DF(static_cast<F&&>(func))))
      : func_(static_cast<F&&>(func)),
        core_(std::exchange(promise.core_, nullptr)) { __builtin_trap() /* STUB: not implemented */; }

  CoreCallbackState(CoreCallbackState&& that) noexcept(
      noexcept(DF(static_cast<F&&>(that.func_)))) { __builtin_trap() /* STUB: not implemented */; }

  CoreCallbackState& operator=(CoreCallbackState&&) = delete;

  ~CoreCallbackState() { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Args>
  auto invoke(Args&&... args) noexcept(
      noexcept(FOLLY_DECLVAL(F&&)(static_cast<Args&&>(args)...))) { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Args>
  auto tryInvoke(Args&&... args) noexcept { __builtin_trap() /* STUB: not implemented */; }

  void setTry(Executor::KeepAlive<>&& keepAlive, Try<T>&& t) { __builtin_trap() /* STUB: not implemented */; }

  void setException(Executor::KeepAlive<>&& keepAlive, exception_wrapper&& ew) { __builtin_trap() /* STUB: not implemented */; }

  Promise<T> stealPromise() noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  bool before_barrier() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  union {
    DF func_;
  };
  Core<T>* core_ = nullptr; // Promise<T> is 2 ptrs but Core<T>* is 1 ptr wide
};

template <typename T, typename F>
auto makeCoreCallbackState(Promise<T>&& p, F&& f) noexcept(
    noexcept(CoreCallbackState<T, F>(std::move(p), static_cast<F&&>(f)))) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename R, typename... Args>
auto makeCoreCallbackState(Promise<T>&& p, R (&f)(Args...)) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <class T>
FutureBase<T>::FutureBase(SemiFuture<T>&& other) noexcept : core_(other.core_) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
FutureBase<T>::FutureBase(Future<T>&& other) noexcept : core_(other.core_) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class T2>
  requires(
      !FutureBaseType<std::decay_t<T2>> && !FutureType<std::decay_t<T2>> &&
      !SemiFutureType<std::decay_t<T2>> && std::is_constructible_v<Try<T>, T2>)
FutureBase<T>::FutureBase(T2&& val)
    : core_(Core::make(Try<T>(static_cast<T2&&>(val)))) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <typename T2>
FutureBase<T>::FutureBase(
    typename std::enable_if<std::is_same<Unit, T2>::value>::type*)
    : core_(Core::make(Try<T>(T()))) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
void FutureBase<T>::assign(FutureBase<T>&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <class T>
FutureBase<T>::~FutureBase() { __builtin_trap() /* STUB: not implemented */; }

template <class T>
T& FutureBase<T>::value() & { __builtin_trap() /* STUB: not implemented */; }

template <class T>
T const& FutureBase<T>::value() const& { __builtin_trap() /* STUB: not implemented */; }

template <class T>
T&& FutureBase<T>::value() && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
T const&& FutureBase<T>::value() const&& { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Try<T>& FutureBase<T>::result() & { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Try<T> const& FutureBase<T>::result() const& { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Try<T>&& FutureBase<T>::result() && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Try<T> const&& FutureBase<T>::result() const&& { __builtin_trap() /* STUB: not implemented */; }

template <class T>
bool FutureBase<T>::isReady() const { __builtin_trap() /* STUB: not implemented */; }

template <class T>
bool FutureBase<T>::hasValue() const { __builtin_trap() /* STUB: not implemented */; }

template <class T>
bool FutureBase<T>::hasException() const { __builtin_trap() /* STUB: not implemented */; }

template <class T>
void FutureBase<T>::detach() { __builtin_trap() /* STUB: not implemented */; }

template <class T>
void FutureBase<T>::throwIfInvalid() const { __builtin_trap() /* STUB: not implemented */; }

template <class T>
void FutureBase<T>::throwIfContinued() const { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Optional<Try<T>> FutureBase<T>::poll() { __builtin_trap() /* STUB: not implemented */; }

template <class T>
void FutureBase<T>::raise(exception_wrapper exception) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class F>
void FutureBase<T>::setCallback_(
    F&& func,
    std::shared_ptr<folly::RequestContext>&& context,
    futures::detail::InlineContinuation allowInline) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class F>
void FutureBase<T>::setCallback_(
    F&& func, futures::detail::InlineContinuation allowInline) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
FutureBase<T>::FutureBase(futures::detail::EmptyConstruct) noexcept
    : core_(nullptr) { __builtin_trap() /* STUB: not implemented */; }

// MSVC 2017 Update 7 released with a bug that causes issues expanding to an
// empty parameter pack when invoking a templated member function. It should
// be fixed for MSVC 2017 Update 8.
// TODO: Remove.
namespace detail_msvc_15_7_workaround {
template <typename R, typename State, typename T>
  requires(R::Arg::ArgsSize::value == 0)
decltype(auto) invoke(
    R, State& state, Executor::KeepAlive<>&&, Try<T>&& /* t */) { __builtin_trap() /* STUB: not implemented */; }
template <typename R, typename State, typename T>
  requires(R::Arg::ArgsSize::value == 2)
decltype(auto) invoke(R, State& state, Executor::KeepAlive<>&& ka, Try<T>&& t) { __builtin_trap() /* STUB: not implemented */; }
template <typename R, typename State, typename T>
  requires(R::Arg::ArgsSize::value == 0)
decltype(auto) tryInvoke(
    R, State& state, Executor::KeepAlive<>&&, Try<T>&& /* t */) { __builtin_trap() /* STUB: not implemented */; }
template <typename R, typename State, typename T>
  requires(R::Arg::ArgsSize::value == 2)
decltype(auto) tryInvoke(
    R, State& state, Executor::KeepAlive<>&& ka, Try<T>&& t) { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail_msvc_15_7_workaround

class FutureBaseHelper {
 public:
  // note: using std::pair instead would regress build speed
  template <typename T>
  struct FuturePromisePair {
    Future<T> future;
    Promise<T> promise;
  };
  template <typename T>
  static FuturePromisePair<T> makePromiseContractForThen(
      CoreBase& core, Executor* exec) { __builtin_trap() /* STUB: not implemented */; }
};

// then

// Variant: returns a value
// e.g. f.then([](Try<T>&& t){ return t.value(); });
template <class T>
template <typename F, typename R>
typename std::enable_if< //
    !R::ReturnsFuture::value,
    Future<typename R::value_type>>::type
FutureBase<T>::thenImplementation(
    F&& func, R, futures::detail::InlineContinuation allowInline) { __builtin_trap() /* STUB: not implemented */; }

// Pass through a simple future as it needs no deferral adaptation
template <class T>
Future<T> chainExecutor(Executor::KeepAlive<>, Future<T>&& f) { __builtin_trap() /* STUB: not implemented */; }

// Correctly chain a SemiFuture for deferral
template <class T>
Future<T> chainExecutor(Executor::KeepAlive<> e, SemiFuture<T>&& f) { __builtin_trap() /* STUB: not implemented */; }

// Variant: returns a Future
// e.g. f.then([](T&& t){ return makeFuture<T>(t); });
template <class T>
template <typename F, typename R>
typename std::enable_if< //
    R::ReturnsFuture::value,
    Future<typename R::value_type>>::type
FutureBase<T>::thenImplementation(
    F&& func, R, futures::detail::InlineContinuation allowInline) { __builtin_trap() /* STUB: not implemented */; }

class WaitExecutor final : public folly::Executor {
 public:
  void add(Func func) override { __builtin_trap() /* STUB: not implemented */; }

  void drive() { __builtin_trap() /* STUB: not implemented */; }

  using Clock = std::chrono::steady_clock;

  bool driveUntil(Clock::time_point deadline) { __builtin_trap() /* STUB: not implemented */; }

  void detach() { __builtin_trap() /* STUB: not implemented */; }

  static KeepAlive<WaitExecutor> create() { __builtin_trap() /* STUB: not implemented */; }

 private:
  WaitExecutor() { __builtin_trap() /* STUB: not implemented */; }

  bool keepAliveAcquire() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  void keepAliveRelease() noexcept override { __builtin_trap() /* STUB: not implemented */; }

  struct Queue {
    std::deque<Func> funcs;
    bool detached{false};
  };

  folly::Synchronized<Queue> queue_;
  FutureBatonType baton_;

  std::atomic<ssize_t> keepAliveCount_{1};
};

// Vector-like structure to play with window,
// which otherwise expects a vector of size `times`,
// which would be expensive with large `times` sizes.
struct WindowFakeVector {
  using iterator = std::vector<size_t>::iterator;

  WindowFakeVector(size_t size) : size_(size) { __builtin_trap() /* STUB: not implemented */; }

  size_t operator[](const size_t index) const { __builtin_trap() /* STUB: not implemented */; }
  size_t size() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  size_t size_;
};
} // namespace detail
} // namespace futures

template <class T>
SemiFuture<typename std::decay<T>::type> makeSemiFuture(T&& t) { __builtin_trap() /* STUB: not implemented */; }

// makeSemiFutureWith(SemiFuture<T>()) -> SemiFuture<T>
template <class F>
typename std::enable_if<
    isFutureOrSemiFuture<invoke_result_t<F>>::value,
    SemiFuture<typename invoke_result_t<F>::value_type>>::type
makeSemiFutureWith(F&& func) { __builtin_trap() /* STUB: not implemented */; }

// makeSemiFutureWith(T()) -> SemiFuture<T>
// makeSemiFutureWith(void()) -> SemiFuture<Unit>
template <class F>
typename std::enable_if<
    !(isFutureOrSemiFuture<invoke_result_t<F>>::value),
    SemiFuture<lift_unit_t<invoke_result_t<F>>>>::type
makeSemiFutureWith(F&& func) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
SemiFuture<T> makeSemiFuture(std::exception_ptr const& e) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
SemiFuture<T> makeSemiFuture(exception_wrapper ew) { __builtin_trap() /* STUB: not implemented */; }

template <class T, class E>
  requires std::is_base_of_v<std::exception, decay_t<E>>
SemiFuture<T> makeSemiFuture(E&& e) { __builtin_trap() /* STUB: not implemented */; }

// DEPRECATED const-ref overload for users who EXPLICITLY specify BOTH template
// parameters
template <class T, class E>
  requires std::is_base_of_v<std::exception, E>
SemiFuture<T> makeSemiFuture(const folly::type_identity_t<E>& e) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
SemiFuture<T> makeSemiFuture(Try<T> t) { __builtin_trap() /* STUB: not implemented */; }

// This must be defined after the constructors to avoid a bug in MSVC
// https://connect.microsoft.com/VisualStudio/feedback/details/3142777/out-of-line-constructor-definition-after-implicit-reference-causes-incorrect-c2244
inline SemiFuture<Unit> makeSemiFuture() { __builtin_trap() /* STUB: not implemented */; }

template <class T>
SemiFuture<T> SemiFuture<T>::makeEmpty() { __builtin_trap() /* STUB: not implemented */; }

template <class T>
futures::detail::DeferredWrapper SemiFuture<T>::stealDeferredExecutor() { __builtin_trap() /* STUB: not implemented */; }

template <class T>
void SemiFuture<T>::releaseDeferredExecutor(Core* core) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
SemiFuture<T>::~SemiFuture() { __builtin_trap() /* STUB: not implemented */; }

template <class T>
SemiFuture<T>::SemiFuture(SemiFuture<T>&& other) noexcept
    : futures::detail::FutureBase<T>(std::move(other)) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
SemiFuture<T>::SemiFuture(Future<T>&& other) noexcept
    : futures::detail::FutureBase<T>(std::move(other)) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
SemiFuture<T>& SemiFuture<T>::operator=(SemiFuture<T>&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <class T>
SemiFuture<T>& SemiFuture<T>::operator=(Future<T>&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T> SemiFuture<T>::via(Executor::KeepAlive<> executor) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T> SemiFuture<T>::viaInlineUnsafe(Executor::KeepAlive<> executor) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T> SemiFuture<T>::via(
    Executor::KeepAlive<> executor, int8_t priority) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T> SemiFuture<T>::toUnsafeFuture() && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <typename F>
SemiFuture<typename futures::detail::tryCallableResult<T, F>::value_type>
SemiFuture<T>::defer(F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <typename F>
SemiFuture<
    typename futures::detail::tryExecutorCallableResult<T, F>::value_type>
SemiFuture<T>::deferExTry(F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <typename F>
SemiFuture<typename futures::detail::valueCallableResult<T, F>::value_type>
SemiFuture<T>::deferValue(F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <typename F>
SemiFuture<
    typename futures::detail::valueExecutorCallableResult<T, F>::value_type>
SemiFuture<T>::deferExValue(F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class ExceptionType, class F>
SemiFuture<T> SemiFuture<T>::deferError(tag_t<ExceptionType>, F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class F>
SemiFuture<T> SemiFuture<T>::deferError(F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class F>
SemiFuture<T> SemiFuture<T>::deferEnsure(F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
SemiFuture<Unit> SemiFuture<T>::unit() && { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
SemiFuture<T> SemiFuture<T>::delayed(HighResDuration dur, Timekeeper* tk) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T> Future<T>::makeEmpty() { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T>::Future(Future<T>&& other) noexcept
    : futures::detail::FutureBase<T>(std::move(other)) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T>& Future<T>::operator=(Future<T>&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

// unwrap

template <class T>
template <class F>
  requires FutureType<F>
Future<typename isFuture<T>::Inner> Future<T>::unwrap() && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T> Future<T>::via(Executor::KeepAlive<> executor) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T> Future<T>::via(Executor::KeepAlive<> executor, int8_t priority) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T> Future<T>::via(Executor::KeepAlive<> executor) & { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T> Future<T>::via(Executor::KeepAlive<> executor, int8_t priority) & { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
template <typename R, typename Caller, typename... Args>
Future<typename isFuture<R>::Inner> Future<T>::then(
    R (Caller::*func)(Args...), Caller* instance) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <typename F>
Future<typename futures::detail::tryCallableResult<T, F>::value_type>
Future<T>::thenTry(F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <typename F>
Future<typename futures::detail::tryCallableResult<T, F>::value_type>
Future<T>::thenTryInline(F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <typename F>
Future<typename futures::detail::tryExecutorCallableResult<T, F>::value_type>
Future<T>::thenExTry(F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <typename F>
Future<typename futures::detail::tryExecutorCallableResult<T, F>::value_type>
Future<T>::thenExTryInline(F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <typename F>
Future<typename futures::detail::valueCallableResult<T, F>::value_type>
Future<T>::thenValue(F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <typename F>
Future<typename futures::detail::valueCallableResult<T, F>::value_type>
Future<T>::thenValueInline(F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <typename F>
Future<typename futures::detail::valueExecutorCallableResult<T, F>::value_type>
Future<T>::thenExValue(F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <typename F>
Future<typename futures::detail::valueExecutorCallableResult<T, F>::value_type>
Future<T>::thenExValueInline(F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class ExceptionType, class F>
typename std::enable_if<
    isFutureOrSemiFuture<invoke_result_t<F, ExceptionType>>::value,
    Future<T>>::type
Future<T>::thenError(tag_t<ExceptionType>, F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class ExceptionType, class F>
// typename std::enable_if<
//     isFutureOrSemiFuture<invoke_result_t<F, ExceptionType>>::value,
//     Future<T>>::type
Future<T> Future<T>::thenErrorInline(tag_t<ExceptionType>, F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class ExceptionType, class F>
typename std::enable_if<
    isFutureOrSemiFuture<invoke_result_t<F, ExceptionType>>::value,
    Future<T>>::type
Future<T>::thenErrorImpl(
    tag_t<ExceptionType>,
    F&& func,
    futures::detail::InlineContinuation allowInline) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class ExceptionType, class F>
typename std::enable_if<
    !isFutureOrSemiFuture<invoke_result_t<F, ExceptionType>>::value,
    Future<T>>::type
Future<T>::thenError(tag_t<ExceptionType>, F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class ExceptionType, class F>
typename std::enable_if<
    !isFutureOrSemiFuture<invoke_result_t<F, ExceptionType>>::value,
    Future<T>>::type
Future<T>::thenErrorImpl(
    tag_t<ExceptionType>,
    F&& func,
    futures::detail::InlineContinuation allowInline) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class F>
typename std::enable_if<
    isFutureOrSemiFuture<invoke_result_t<F, exception_wrapper>>::value,
    Future<T>>::type
Future<T>::thenError(F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class F>
typename std::enable_if<
    !isFutureOrSemiFuture<invoke_result_t<F, exception_wrapper>>::value,
    Future<T>>::type
Future<T>::thenError(F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class F>
Future<T> Future<T>::thenErrorInline(F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class F>
typename std::enable_if<
    isFutureOrSemiFuture<invoke_result_t<F, exception_wrapper>>::value,
    Future<T>>::type
Future<T>::thenErrorImpl(
    F&& func, futures::detail::InlineContinuation allowInline) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class F>
typename std::enable_if<
    !isFutureOrSemiFuture<invoke_result_t<F, exception_wrapper>>::value,
    Future<T>>::type
Future<T>::thenErrorImpl(
    F&& func, futures::detail::InlineContinuation allowInline) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<Unit> Future<T>::then() && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class F>
Future<T> Future<T>::ensure(F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class F>
Future<T> Future<T>::ensureInline(F&& func) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class F>
Future<T> Future<T>::onTimeout(
    HighResDuration dur, F&& func, Timekeeper* tk) && { __builtin_trap() /* STUB: not implemented */; }

template <class Func>
auto via(Executor::KeepAlive<> x, Func&& func)
    -> Future<typename isFutureOrSemiFuture<
        decltype(static_cast<Func&&>(func)())>::Inner> { __builtin_trap() /* STUB: not implemented */; }

// makeFuture

template <class T>
Future<typename std::decay<T>::type> makeFuture(T&& t) { __builtin_trap() /* STUB: not implemented */; }

inline Future<Unit> makeFuture() { __builtin_trap() /* STUB: not implemented */; }

// makeFutureWith(Future<T>()) -> Future<T>
template <class F>
typename std::
    enable_if<isFuture<invoke_result_t<F>>::value, invoke_result_t<F>>::type
    makeFutureWith(F&& func) { __builtin_trap() /* STUB: not implemented */; }

// makeFutureWith(T()) -> Future<T>
// makeFutureWith(void()) -> Future<Unit>
template <class F>
typename std::enable_if<
    !(isFuture<invoke_result_t<F>>::value),
    Future<lift_unit_t<invoke_result_t<F>>>>::type
makeFutureWith(F&& func) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T> makeFuture(std::exception_ptr const& e) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T> makeFuture(exception_wrapper ew) { __builtin_trap() /* STUB: not implemented */; }

template <class T, class E>
  requires std::is_base_of_v<std::exception, decay_t<E>>
Future<T> makeFuture(E&& e) { __builtin_trap() /* STUB: not implemented */; }

// DEPRECATED const-ref overload for users who EXPLICITLY specify BOTH template
// parameters
template <class T, class E>
  requires std::is_base_of_v<std::exception, E>
Future<T> makeFuture(const folly::type_identity_t<E>& e) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T> makeFuture(Try<T> t) { __builtin_trap() /* STUB: not implemented */; }

// via
Future<Unit> via(Executor::KeepAlive<> executor) { __builtin_trap() /* STUB: not implemented */; }

Future<Unit> via(Executor::KeepAlive<> executor, int8_t priority) { __builtin_trap() /* STUB: not implemented */; }

namespace futures {
namespace detail {

template <typename V, typename... Fs, std::size_t... Is>
FOLLY_ERASE void foreach_(std::index_sequence<Is...>, V&& v, Fs&&... fs) { __builtin_trap() /* STUB: not implemented */; }
template <typename V, typename... Fs>
FOLLY_ERASE void foreach(V&& v, Fs&&... fs) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
futures::detail::DeferredExecutor* getDeferredExecutor(SemiFuture<T>& future) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
futures::detail::DeferredWrapper stealDeferredExecutor(SemiFuture<T>& future) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
futures::detail::DeferredWrapper stealDeferredExecutor(Future<T>&) { __builtin_trap() /* STUB: not implemented */; }

template <typename... Ts>
void stealDeferredExecutorsVariadic(
    std::vector<futures::detail::DeferredWrapper>& executors, Ts&... ts) { __builtin_trap() /* STUB: not implemented */; }

template <class InputIterator>
void stealDeferredExecutors(
    std::vector<futures::detail::DeferredWrapper>& executors,
    InputIterator first,
    InputIterator last) { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail
} // namespace futures

// collectAll (variadic)

template <typename... Fs>
SemiFuture<std::tuple<Try<typename remove_cvref_t<Fs>::value_type>...>>
collectAll(Fs&&... fs) { __builtin_trap() /* STUB: not implemented */; }

template <typename... Fs>
Future<std::tuple<Try<typename remove_cvref_t<Fs>::value_type>...>>
collectAllUnsafe(Fs&&... fs) { __builtin_trap() /* STUB: not implemented */; }

// collectAll (iterator)

template <class InputIterator>
SemiFuture<std::vector<
    Try<typename std::iterator_traits<InputIterator>::value_type::value_type>>>
collectAll(InputIterator first, InputIterator last) { __builtin_trap() /* STUB: not implemented */; }

template <class InputIterator>
Future<std::vector<
    Try<typename std::iterator_traits<InputIterator>::value_type::value_type>>>
collectAllUnsafe(InputIterator first, InputIterator last) { __builtin_trap() /* STUB: not implemented */; }

// collect (iterator)

template <class InputIterator>
SemiFuture<std::vector<
    typename std::iterator_traits<InputIterator>::value_type::value_type>>
collect(InputIterator first, InputIterator last) { __builtin_trap() /* STUB: not implemented */; }

template <class InputIterator>
Future<std::vector<
    typename std::iterator_traits<InputIterator>::value_type::value_type>>
collectUnsafe(InputIterator first, InputIterator last) { __builtin_trap() /* STUB: not implemented */; }

// collect (variadic)

template <typename... Fs>
SemiFuture<std::tuple<typename remove_cvref_t<Fs>::value_type...>> collect(
    Fs&&... fs) { __builtin_trap() /* STUB: not implemented */; }

template <typename... Fs>
Future<std::tuple<typename remove_cvref_t<Fs>::value_type...>> collectUnsafe(
    Fs&&... fs) { __builtin_trap() /* STUB: not implemented */; }

// collectAny (iterator)

template <class InputIterator>
SemiFuture<std::pair<
    size_t,
    Try<typename std::iterator_traits<InputIterator>::value_type::value_type>>>
collectAny(InputIterator first, InputIterator last) { __builtin_trap() /* STUB: not implemented */; }

// collectAnyWithoutException (iterator)

template <class InputIterator>
SemiFuture<std::pair<
    size_t,
    typename std::iterator_traits<InputIterator>::value_type::value_type>>
collectAnyWithoutException(InputIterator first, InputIterator last) { __builtin_trap() /* STUB: not implemented */; }

// collectN (iterator)

template <class InputIterator>
SemiFuture<std::vector<std::pair<
    size_t,
    Try<typename std::iterator_traits<InputIterator>::value_type::value_type>>>>
collectN(InputIterator first, InputIterator last, size_t n) { __builtin_trap() /* STUB: not implemented */; }

// reduce (iterator)

template <class It, class T, class F>
Future<T> reduce(It first, It last, T&& initial, F&& func) { __builtin_trap() /* STUB: not implemented */; }

// window (collection)

template <class Collection, class F, class ItT, class Result>
std::vector<Future<Result>> window(Collection input, F func, size_t n) { __builtin_trap() /* STUB: not implemented */; }

template <class F>
auto window(size_t times, F func, size_t n)
    -> std::vector<invoke_result_t<F, size_t>> { __builtin_trap() /* STUB: not implemented */; }

template <class Collection, class F, class ItT, class Result>
std::vector<Future<Result>> window(
    Executor::KeepAlive<> executor, Collection input, F func, size_t n) { __builtin_trap() /* STUB: not implemented */; }

// reduce

template <class T>
template <class In, class F>
Future<In> Future<T>::reduce(In&& initial, F&& func) && { __builtin_trap() /* STUB: not implemented */; }

// unorderedReduce (iterator)

template <class It, class T, class F>
SemiFuture<T> unorderedReduceSemiFuture(It first, It last, T initial, F func) { __builtin_trap() /* STUB: not implemented */; }

template <class It, class T, class F>
Future<T> unorderedReduce(It first, It last, T initial, F func) { __builtin_trap() /* STUB: not implemented */; }

// within

template <class T>
Future<T> Future<T>::within(HighResDuration dur, Timekeeper* tk) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class E>
Future<T> Future<T>::within(HighResDuration dur, E e, Timekeeper* tk) && { __builtin_trap() /* STUB: not implemented */; }

namespace futures {
namespace detail {

struct WithinInterruptHandler {
  std::weak_ptr<CoreBase> ptr;
  void operator()(exception_wrapper const& ew) const;
};

struct WithinContextBase {
  using PromiseSetExceptionSig = void(WithinContextBase&, exception_wrapper&&);
  PromiseSetExceptionSig* doPromiseSetException{};
  exception_wrapper exception;
  SemiFuture<Unit> thisFuture{SemiFuture<Unit>::makeEmpty()};
  SemiFuture<Unit> afterFuture{SemiFuture<Unit>::makeEmpty()};
  std::atomic<bool> token{false};
  explicit WithinContextBase(
      PromiseSetExceptionSig* fun, exception_wrapper&& e) noexcept
      : doPromiseSetException{fun}, exception{std::move(e)} { __builtin_trap() /* STUB: not implemented */; }
};

struct WithinAfterFutureCallback {
  std::weak_ptr<WithinContextBase> ctx;
  void operator()(Try<Unit>&& t);
};

} // namespace detail
} // namespace futures

template <class T>
template <typename E>
SemiFuture<T> SemiFuture<T>::within(
    HighResDuration dur, E e, Timekeeper* tk) && { __builtin_trap() /* STUB: not implemented */; }

// delayed

template <class T>
Future<T> Future<T>::delayed(HighResDuration dur, Timekeeper* tk) && { __builtin_trap() /* STUB: not implemented */; }

namespace futures {
namespace detail {

template <class FutureType, typename T = typename FutureType::value_type>
void waitImpl(FutureType& f) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T> convertFuture(SemiFuture<T>&& sf, const Future<T>& f) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
SemiFuture<T> convertFuture(SemiFuture<T>&& sf, const SemiFuture<T>&) { __builtin_trap() /* STUB: not implemented */; }

template <class FutureType, typename T = typename FutureType::value_type>
void waitImpl(FutureType& f, HighResDuration dur) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
void waitViaImpl(Future<T>& f, DrivableExecutor* e) { __builtin_trap() /* STUB: not implemented */; }

template <class T, typename Rep, typename Period>
void waitViaImpl(
    Future<T>& f,
    TimedDrivableExecutor* e,
    const std::chrono::duration<Rep, Period>& timeout) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail
} // namespace futures

template <class T>
SemiFuture<T>& SemiFuture<T>::wait() & { __builtin_trap() /* STUB: not implemented */; }

template <class T>
SemiFuture<T>&& SemiFuture<T>::wait() && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
SemiFuture<T>& SemiFuture<T>::wait(HighResDuration dur) & { __builtin_trap() /* STUB: not implemented */; }

template <class T>
bool SemiFuture<T>::wait(HighResDuration dur) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
T SemiFuture<T>::get() && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
T SemiFuture<T>::get(HighResDuration dur) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Try<T> SemiFuture<T>::getTry() && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Try<T> SemiFuture<T>::getTry(HighResDuration dur) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T>& Future<T>::wait() & { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T>&& Future<T>::wait() && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T>& Future<T>::wait(HighResDuration dur) & { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T>&& Future<T>::wait(HighResDuration dur) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T>& Future<T>::waitVia(DrivableExecutor* e) & { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T>&& Future<T>::waitVia(DrivableExecutor* e) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T>& Future<T>::waitVia(TimedDrivableExecutor* e, HighResDuration dur) & { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Future<T>&& Future<T>::waitVia(
    TimedDrivableExecutor* e, HighResDuration dur) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
T Future<T>::get() && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
T Future<T>::get(HighResDuration dur) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Try<T> Future<T>::getTry() && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Try<T> Future<T>::getTry(HighResDuration dur) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
T Future<T>::getVia(DrivableExecutor* e) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
T Future<T>::getVia(TimedDrivableExecutor* e, HighResDuration dur) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Try<T> Future<T>::getTryVia(DrivableExecutor* e) && { __builtin_trap() /* STUB: not implemented */; }

template <class T>
Try<T> Future<T>::getTryVia(TimedDrivableExecutor* e, HighResDuration dur) && { __builtin_trap() /* STUB: not implemented */; }

namespace futures {
namespace detail {
template <class T>
struct TryEquals {
  static bool equals(const Try<T>& t1, const Try<T>& t2) { __builtin_trap() /* STUB: not implemented */; }
};
} // namespace detail
} // namespace futures

template <class T>
Future<bool> Future<T>::willEqual(Future<T>& f) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
template <class F>
Future<T> Future<T>::filter(F&& predicate) && { __builtin_trap() /* STUB: not implemented */; }

template <class F>
auto when(bool p, F&& thunk) -> decltype(static_cast<F&&>(thunk)().unit()) { __builtin_trap() /* STUB: not implemented */; }

template <class P, class F>
typename std::
    enable_if<isSemiFuture<invoke_result_t<F>>::value, SemiFuture<Unit>>::type
    whileDo(P&& predicate, F&& thunk) { __builtin_trap() /* STUB: not implemented */; }

template <class P, class F>
typename std::enable_if<isFuture<invoke_result_t<F>>::value, Future<Unit>>::type
whileDo(P&& predicate, F&& thunk) { __builtin_trap() /* STUB: not implemented */; }

template <class F>
auto times(const int n, F&& thunk) { __builtin_trap() /* STUB: not implemented */; }

namespace futures {
template <class It, class F, class ItT, class Result>
  requires is_invocable_v<F, typename ItT::value_type&&>
std::vector<Future<Result>> mapValue(It first, It last, F func) { __builtin_trap() /* STUB: not implemented */; }

template <class It, class F, class ItT, class Result>
  requires(!is_invocable_v<F, typename ItT::value_type &&>)
std::vector<Future<Result>> mapTry(It first, It last, F func, int) { __builtin_trap() /* STUB: not implemented */; }

template <class It, class F, class ItT, class Result>
  requires is_invocable_v<F, typename ItT::value_type&&>
std::vector<Future<Result>> mapValue(
    Executor& exec, It first, It last, F func) { __builtin_trap() /* STUB: not implemented */; }

template <class It, class F, class ItT, class Result>
  requires(!is_invocable_v<F, typename ItT::value_type &&>)
std::vector<Future<Result>> mapTry(
    Executor& exec, It first, It last, F func, int) { __builtin_trap() /* STUB: not implemented */; }

template <typename F, class Ensure>
auto ensure(F&& f, Ensure&& ensure) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
void detachOn(folly::Executor::KeepAlive<> exec, folly::SemiFuture<T>&& fut) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
void detachOnGlobalCPUExecutor(folly::SemiFuture<T>&& fut) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
void maybeDetachOnGlobalExecutorAfter(
    HighResDuration dur, folly::SemiFuture<T>&& fut) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
void detachWithoutExecutor(folly::SemiFuture<T>&& fut) { __builtin_trap() /* STUB: not implemented */; }

} // namespace futures

template <class Clock>
SemiFuture<Unit> Timekeeper::at(std::chrono::time_point<Clock> when) { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_USE_EXTERN_FUTURE_UNIT
// limited to the instances unconditionally forced by the futures library
namespace futures {
namespace detail {
extern template class FutureBase<Unit>;
} // namespace detail
} // namespace futures
extern template class Future<Unit>;
extern template class SemiFuture<Unit>;
#endif
} // namespace folly
