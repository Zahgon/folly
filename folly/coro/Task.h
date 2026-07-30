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

//
// Docs: https://fburl.com/fbcref_coro_task
//

#pragma once

#include <exception>
#include <functional>
#include <type_traits>

#include <glog/logging.h>

#include <folly/CancellationToken.h>
#include <folly/DefaultKeepAliveExecutor.h>
#include <folly/Executor.h>
#include <folly/GLog.h>
#include <folly/Portability.h>
#include <folly/ScopeGuard.h>
#include <folly/Traits.h>
#include <folly/Try.h>
#include <folly/coro/BasePromise.h>
#include <folly/coro/Coroutine.h>
#include <folly/coro/Invoke.h>
#include <folly/coro/Result.h>
#include <folly/coro/ScopeExit.h>
#include <folly/coro/Traits.h>
#include <folly/coro/ViaIfAsync.h>
#include <folly/coro/WithAsyncStack.h>
#include <folly/coro/WithCancellation.h>
#include <folly/coro/detail/InlineTask.h>
#include <folly/coro/detail/Malloc.h>
#include <folly/coro/detail/Traits.h>
#include <folly/futures/Future.h>
#include <folly/io/async/Request.h>
#include <folly/lang/Assume.h>
#include <folly/lang/MustUseImmediately.h>
#include <folly/lang/SafeAlias-fwd.h>
#include <folly/result/result.h>
#include <folly/result/try.h>
#include <folly/tracing/AsyncStack.h>

#if FOLLY_HAS_COROUTINES

namespace folly::coro {

template <typename T = void>
class Task;

template <typename T = void>
class TaskWithExecutor;

namespace detail {

class TaskPromiseBase;

class TaskPromisePrivate {
 private:
  friend TaskPromiseBase;
  TaskPromisePrivate() = default;
};

class TaskPromiseBase : public BasePromise<> {
  static TaskPromisePrivate privateTag() { __builtin_trap() /* STUB: not implemented */; }

 protected:
  class FinalAwaiter {
   public:
    bool await_ready() noexcept { __builtin_trap() /* STUB: not implemented */; }

    template <typename Promise>
    coroutine_handle<> await_suspend_promise(Promise& promise) noexcept { __builtin_trap() /* STUB: not implemented */; }

    template <typename Promise>
    FOLLY_CORO_AWAIT_SUSPEND_NONTRIVIAL_ATTRIBUTES coroutine_handle<>
    await_suspend(coroutine_handle<Promise> coro) noexcept { __builtin_trap() /* STUB: not implemented */; }

    [[noreturn]] void await_resume() noexcept { __builtin_trap() /* STUB: not implemented */; }
  };

  TaskPromiseBase() noexcept = default;
  ~TaskPromiseBase() = default;

 public:
  static void* operator new(std::size_t size) { __builtin_trap() /* STUB: not implemented */; }

  static void operator delete(void* ptr, std::size_t size) { __builtin_trap() /* STUB: not implemented */; }

  suspend_always initial_suspend() noexcept { __builtin_trap() /* STUB: not implemented */; }

  FinalAwaiter final_suspend() noexcept { __builtin_trap() /* STUB: not implemented */; }

  folly::Executor::KeepAlive<> getExecutor() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  // These getters exist so that `FinalAwaiter` can interact with wrapped
  // `TaskPromise`s, and not just `TaskPromiseBase` descendants.  We use a
  // private tag to let `TaskWrapper` call them without becoming a `friend`.
  auto& scopeExitRef(TaskPromisePrivate /*unused*/) { __builtin_trap() /* STUB: not implemented */; }
  // FIXME: `result/coro.h` checks if this overload is callable to decide when
  // something is a task-promise.  A second use-case would merit a concept.
  auto& continuationRef(TaskPromisePrivate /*unused*/) { __builtin_trap() /* STUB: not implemented */; }
  // Unlike `getExecutor()`, does not copy an atomic.
  auto& executorRef(TaskPromisePrivate /*unused*/) { __builtin_trap() /* STUB: not implemented */; }

 private:
  template <typename>
  friend class folly::coro::TaskWithExecutor;

  template <typename>
  friend class folly::coro::Task;

  friend coroutine_handle<ScopeExitTaskPromiseBase> tag_invoke(
      cpo_t<co_attachScopeExit> /*unused*/,
      TaskPromiseBase& p,
      coroutine_handle<ScopeExitTaskPromiseBase> scopeExit) noexcept { __builtin_trap() /* STUB: not implemented */; }

  // From the base: continuation_, asyncFrame_, executor_, cancelToken_,
  // hasCancelTokenOverride_
  coroutine_handle<ScopeExitTaskPromiseBase> scopeExit_;
};

// Separate from `TaskPromiseBase` so the compiler has less to specialize.
template <typename Promise, typename T>
class TaskPromiseCrtpBase
    : public TaskPromiseBase,
      public ExtendedCoroutinePromiseCrtp<Promise> {
 public:
  using StorageType = detail::lift_lvalue_reference_t<T>;

  Task<T> get_return_object() noexcept;

  void unhandled_exception() noexcept { __builtin_trap() /* STUB: not implemented */; }

  Try<StorageType>& result() { __builtin_trap() /* STUB: not implemented */; }

  auto yield_value(co_error ex) { __builtin_trap() /* STUB: not implemented */; }

  template <typename ContainerRef>
  auto yield_value(co_result<StorageType, ContainerRef> result) { __builtin_trap() /* STUB: not implemented */; }

  using BasePromise<>::await_transform;

  auto await_transform(co_safe_point_t /*unused*/) noexcept { __builtin_trap() /* STUB: not implemented */; }

  // Unlike `getErrorHandleUncheckedImpl`, checks the type of `me`.
  static std::optional<ExtendedCoroutineHandle::ErrorHandle> getErrorHandleImpl(
      Promise& me, exception_wrapper& ex) { __builtin_trap() /* STUB: not implemented */; }

 protected:
  TaskPromiseCrtpBase() noexcept = default;
  ~TaskPromiseCrtpBase() = default;

  Try<StorageType> result_;
};

template <typename T>
class TaskPromise final : public TaskPromiseCrtpBase<TaskPromise<T>, T> {
 public:
  static_assert(
      !std::is_rvalue_reference_v<T>,
      "Task<T&&> is not supported. "
      "Consider using Task<T> or Task<std::unique_ptr<T>> instead.");
  friend class TaskPromiseBase;

  using StorageType =
      typename TaskPromiseCrtpBase<TaskPromise<T>, T>::StorageType;

  template <typename U>
  static constexpr bool IsDeprecatedTryReturn =
      std::is_same_v<remove_cvref_t<U>, Try<StorageType>> ||
      (std::is_same_v<StorageType, Unit> &&
       std::is_same_v<remove_cvref_t<U>, Try<void>>);

  TaskPromise() noexcept = default;

  template <typename U = T>
    requires IsDeprecatedTryReturn<U>
  [[deprecated("Use `co_yield co_result(...)` instead.")]]
  void return_value(U&& value) { __builtin_trap() /* STUB: not implemented */; }

  template <typename U = T>
    requires(!IsDeprecatedTryReturn<U>)
  void return_value(U&& value) { __builtin_trap() /* STUB: not implemented */; }
};

template <>
class TaskPromise<void> final
    : public TaskPromiseCrtpBase<TaskPromise<void>, void> {
 public:
  friend class TaskPromiseBase;

  using StorageType = void;

  TaskPromise() noexcept = default;

  void return_void() noexcept { __builtin_trap() /* STUB: not implemented */; }

  using TaskPromiseCrtpBase<TaskPromise<void>, void>::yield_value;

  template <typename ContainerRef>
  auto yield_value(co_result<Unit, ContainerRef> result) { __builtin_trap() /* STUB: not implemented */; }
};

namespace adl {
// ADL should prefer your `friend co_withExecutor` over this dummy overload.
void co_withExecutor();
// This CPO deliberately does NOT use `tag_invoke`, but rather reuses the
// `co_withExecutor` name as the ADL implementation, just like `co_viaIfAsync`.
// The reason is that `tag_invoke()` would plumb through `Awaitable&&` instead
// of `Awaitable`, but `folly::ext::must_use_immediately_v` types require
// by-value.
struct WithExecutorFunction {
  template <typename Awaitable>
  // Pass `awaitable` by-value, since `&&` would break immediate types
  auto operator()(Executor::KeepAlive<> executor, Awaitable awaitable) const
      FOLLY_DETAIL_FORWARD_BODY(co_withExecutor(
          std::move(executor),
          // NOLINTNEXTLINE(facebook-folly-coro-temporary-by-ref)
          folly::ext::must_use_immediately_unsafe_mover(
              std::move(awaitable))()))
};
} // namespace adl

} // namespace detail

// Semi-awaitables like `Task` should use this CPO to attach executors:
//   auto taskWithExec = co_withExecutor(std::move(exec), std::move(task));
FOLLY_DEFINE_CPO(detail::adl::WithExecutorFunction, co_withExecutor)

/// Represents an allocated but not yet started coroutine that has already
/// been bound to an executor.
///
/// This task, when co_awaited, will launch the task on the bound executor
/// and will resume the awaiting coroutine on the bound executor when it
/// completes.
///
/// More information on how to use this is available at folly::coro::Task.
template <typename T>
class [[nodiscard]] TaskWithExecutor {
  using handle_t = coroutine_handle<detail::TaskPromise<T>>;
  using StorageType = typename detail::TaskPromise<T>::StorageType;

 public:
  /// @private
  ~TaskWithExecutor() { __builtin_trap() /* STUB: not implemented */; }

  TaskWithExecutor(TaskWithExecutor&& t) noexcept
      : coro_(std::exchange(t.coro_, {})) { __builtin_trap() /* STUB: not implemented */; }

  TaskWithExecutor& operator=(TaskWithExecutor t) noexcept { __builtin_trap() /* STUB: not implemented */; }
  /// Returns the executor that the task is bound to
  folly::Executor* executor() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  void swap(TaskWithExecutor& t) noexcept { __builtin_trap() /* STUB: not implemented */; }

  /// Start eager execution of this task.
  ///
  /// This starts execution of the Task on the bound executor.
  /// @returns folly::SemiFuture<T> that will complete with the result.
  FOLLY_NOINLINE SemiFuture<lift_unit_t<StorageType>> start() && { __builtin_trap() /* STUB: not implemented */; }

  /// Start eager execution of the task and call the passed callback on
  /// completion
  ///
  /// This starts execution of the Task on the bound executor, and call the
  /// passed callback upon completion. The callback takes a Try<T> which
  /// represents either th value returned by the Task on success or an
  /// exception thrown by the Task
  /// @param tryCallback a function that takes in a Try<T>
  /// @param cancelToken a CancelationToken object
  template <typename F>
  FOLLY_NOINLINE void start(
      F&& tryCallback, folly::CancellationToken cancelToken = {}) && { __builtin_trap() /* STUB: not implemented */; }

  /// Start eager execution of this task on this thread.
  ///
  /// Assumes the current thread is already on the executor associated with the
  /// Task. Refer to TaskWithExecuter::start(F&& tryCallback,
  /// folly::CancellationToken cancelToken = {}) for more information.
  template <typename F>
  FOLLY_NOINLINE void startInlineUnsafe(
      F&& tryCallback, folly::CancellationToken cancelToken = {}) && { __builtin_trap() /* STUB: not implemented */; }

  /// Start eager execution of this task on this thread.
  ///
  /// Assumes the current thread is already on the executor associated with the
  /// Task. Refer to TaskWithExecuter::start() for more information.
  FOLLY_NOINLINE SemiFuture<lift_unit_t<StorageType>> startInlineUnsafe() && { __builtin_trap() /* STUB: not implemented */; }

 private:
  template <typename F>
  void startImpl(
      F&& tryCallback,
      folly::CancellationToken cancelToken,
      void* returnAddress) && { __builtin_trap() /* STUB: not implemented */; }

  template <typename F>
  void startInlineImpl(
      F&& tryCallback,
      folly::CancellationToken cancelToken,
      void* returnAddress) && { __builtin_trap() /* STUB: not implemented */; }

  template <typename F>
  detail::InlineTaskDetached startImpl(TaskWithExecutor task, F cb) { __builtin_trap() /* STUB: not implemented */; }

  template <typename F>
  detail::InlineTaskDetached startInlineImpl(TaskWithExecutor task, F cb) { __builtin_trap() /* STUB: not implemented */; }

 public:
  class Awaiter {
   public:
    explicit Awaiter(handle_t coro) noexcept : coro_(coro) { __builtin_trap() /* STUB: not implemented */; }

    Awaiter(Awaiter&& other) noexcept : coro_(std::exchange(other.coro_, {})) { __builtin_trap() /* STUB: not implemented */; }

    ~Awaiter() { __builtin_trap() /* STUB: not implemented */; }

    bool await_ready() const noexcept { __builtin_trap() /* STUB: not implemented */; }

    template <typename Promise>
    FOLLY_NOINLINE void await_suspend(
        coroutine_handle<Promise> continuation) noexcept { __builtin_trap() /* STUB: not implemented */; }

    T await_resume() { __builtin_trap() /* STUB: not implemented */; }

    folly::Try<StorageType> await_resume_try() noexcept(
        std::is_nothrow_move_constructible_v<StorageType>) { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_HAS_RESULT
    result<T> await_resume_result() noexcept(
        std::is_nothrow_move_constructible_v<StorageType>) { __builtin_trap() /* STUB: not implemented */; }
#endif

   private:
    handle_t coro_;
  };

  class InlineTryAwaitable {
   public:
    InlineTryAwaitable(handle_t coro) noexcept : coro_(coro) { __builtin_trap() /* STUB: not implemented */; }

    InlineTryAwaitable(InlineTryAwaitable&& other) noexcept
        : coro_(std::exchange(other.coro_, {})) { __builtin_trap() /* STUB: not implemented */; }

    ~InlineTryAwaitable() { __builtin_trap() /* STUB: not implemented */; }

    bool await_ready() noexcept { __builtin_trap() /* STUB: not implemented */; }

    template <typename Promise>
    FOLLY_NOINLINE coroutine_handle<> await_suspend(
        coroutine_handle<Promise> continuation) noexcept { __builtin_trap() /* STUB: not implemented */; }

    folly::Try<StorageType> await_resume() { __builtin_trap() /* STUB: not implemented */; }

   private:
    friend InlineTryAwaitable tag_invoke(
        cpo_t<co_withAsyncStack> /*unused*/,
        InlineTryAwaitable&& awaitable) noexcept { __builtin_trap() /* STUB: not implemented */; }

    handle_t coro_;
  };

 public:
  Awaiter operator co_await() && noexcept { __builtin_trap() /* STUB: not implemented */; }

  std::pair<Task<T>, Executor::KeepAlive<>> unwrap() && { __builtin_trap() /* STUB: not implemented */; }

  friend ViaIfAsyncAwaitable<TaskWithExecutor> co_viaIfAsync(
      Executor::KeepAlive<> executor,
      TaskWithExecutor&& taskWithExecutor) noexcept { __builtin_trap() /* STUB: not implemented */; }

  friend TaskWithExecutor co_withCancellation(
      folly::CancellationToken cancelToken, TaskWithExecutor&& task) noexcept { __builtin_trap() /* STUB: not implemented */; }

  friend TaskWithExecutor tag_invoke(
      cpo_t<co_withAsyncStack> /*unused*/, TaskWithExecutor&& task) noexcept { __builtin_trap() /* STUB: not implemented */; }

  using folly_private_task_without_executor_t = Task<T>;
  // See comment in `Task`, or use `safe_task_with_executor` instead.
  template <safe_alias>
  using folly_private_safe_alias_t = safe_alias_constant<safe_alias::unsafe>;

 private:
  friend class Task<T>;

  explicit TaskWithExecutor(handle_t coro) noexcept : coro_(coro) { __builtin_trap() /* STUB: not implemented */; }

  handle_t coro_;
};

// This macro makes it easier for `TaskWrapper.h` users to apply the correct
// attributes for the wrapped `Task`s.
#define FOLLY_CORO_TASK_ATTRS \
  [[nodiscard]] [[FOLLY_ATTR_CLANG_CORO_AWAIT_ELIDABLE]]

/// Represents an allocated, but not-started coroutine, which is not yet
/// been bound to an executor.
///
/// You can only co_await a Task from within another Task, in which case it
/// is implicitly bound to the same executor as the parent Task.
///
/// Alternatively, you can explicitly provide an executor by calling
/// `co_withExecutor(executor, task())`, which will return a not-yet-started
/// `TaskWithExecutor` that can be `co_await`ed anywhere and that will
/// automatically schedule the coroutine to start executing on the bound
/// executor when it is `co_await`ed.
///
/// Within the body of a Task's coroutine, executor binding to the parent
/// executor is maintained by implicitly transforming all 'co_await expr'
/// expressions into `co_await co_viaIfAsync(parentExecutor, expr)' to ensure
/// that the coroutine always resumes on the parent's executor.
///
/// The Task coroutine is RequestContext-aware
/// and will capture the current RequestContext at the time the coroutine
/// function is either awaited or explicitly started and will save/restore the
/// current RequestContext whenever the coroutine suspends and resumes at a
/// co_await expression.
///
/// More documentation on how to use coroutines is available at
/// https://github.com/facebook/folly/blob/main/folly/coro/README.md
///
/// @refcode folly/docs/examples/folly/coro/Task.cpp
template <typename T>
class FOLLY_CORO_TASK_ATTRS Task {
 public:
  using promise_type = detail::TaskPromise<T>;
  using StorageType = typename promise_type::StorageType;

 private:
  class Awaiter;
  using handle_t = coroutine_handle<promise_type>;

  void setExecutor(folly::Executor::KeepAlive<>&& e) noexcept {
    DCHECK(coro_);
    DCHECK(e);
    coro_.promise().executor_ = std::move(e);
  }

  // `co_withExecutor` implementation detail -- this works around the fact that
  // not all compilers consider the hidden friend `co_withExecutor` to be a
  // friend of `TaskWithExecutor`, and I found no uniform way to add the
  // friendship without making it non-hidden.  Try folding back into
  // `co_withExecutor` in 2027 or so, to see if the old compiler issue is gone.
  TaskWithExecutor<T> asTaskWithExecutor() && {
    return TaskWithExecutor<T>{std::exchange(coro_, {})};
  }

 public:
  Task(const Task& t) = delete;

  /// Create a Task, invalidating the original Task in the process.
  Task(Task&& t) noexcept : coro_(std::exchange(t.coro_, {})) {}

  /// @private
  ~Task() {
    if (coro_) {
      coro_.destroy();
    }
  }

  Task& operator=(Task t) noexcept {
    swap(t);
    return *this;
  }

  void swap(Task& t) noexcept { std::swap(coro_, t.coro_); }

  /// Specify the executor that this task should execute on:
  ///   co_withExecutor(executor, std::move(task))
  //
  /// @param executor An Executor::KeepAlive object, which can be implicitly
  /// constructed from Executor*
  /// @returns a new TaskWithExecutor object, which represents the existing Task
  /// bound to an executor
  friend TaskWithExecutor<T> co_withExecutor(
      Executor::KeepAlive<> executor, Task task) noexcept {
    task.setExecutor(std::move(executor));
    DCHECK(task.coro_);
    return std::move(task).asTaskWithExecutor();
  }
  [[deprecated("Legacy form, prefer `co_withExecutor(exec, yourTask())`.")]]
  TaskWithExecutor<T> scheduleOn(Executor::KeepAlive<> executor) && noexcept {
    return co_withExecutor(std::move(executor), std::move(*this));
  }

  /// Converts a Task into a SemiFuture object.
  ///
  /// The SemiFuture object is implicitly of type Semifuture<Try<T>>, where the
  /// Try represents whether the execution of the converted Task succeeded and T
  /// is the original task's result type.
  /// @returns a SemiFuture object
  FOLLY_NOINLINE
  SemiFuture<folly::lift_unit_t<StorageType>> semi() && {
    return makeSemiFuture().deferExTry(
        [task = std::move(*this),
         returnAddress = FOLLY_ASYNC_STACK_RETURN_ADDRESS()](
            const Executor::KeepAlive<>& executor, Try<Unit>&&) mutable {
          folly::Promise<lift_unit_t<StorageType>> p;

          auto sf = p.getSemiFuture();

          co_withExecutor(executor, std::move(task))
              .startInlineImpl(
                  [promise = std::move(p)](Try<StorageType>&& result) mutable {
                    promise.setTry(std::move(result));
                  },
                  folly::CancellationToken{},
                  returnAddress);

          return sf;
        });
  }

  friend auto co_viaIfAsync(
      Executor::KeepAlive<> executor, Task<T>&& t) noexcept {
    DCHECK(t.coro_);
    // Child task inherits the awaiting task's executor
    t.setExecutor(std::move(executor));
    return Awaiter{std::exchange(t.coro_, {})};
  }

  friend Task co_withCancellation(
      folly::CancellationToken cancelToken, Task&& task) noexcept {
    DCHECK(task.coro_);
    task.coro_.promise().setCancellationToken(std::move(cancelToken));
    return std::move(task);
  }

  template <typename F, typename... A, typename F_, typename... A_>
  friend Task tag_invoke(
      tag_t<co_invoke_fn> /*unused*/,
      tag_t<Task, F, A...> /*unused*/,
      F_ f,
      A_... a) {
    co_yield co_result(
        co_await co_awaitTry(
            std::invoke(static_cast<F&&>(f), static_cast<A&&>(a)...)));
  }

  using PrivateAwaiterTypeForTests = Awaiter;
  // Use `safe_task` instead of `Task` to move tasks into other safe coro APIs.
  //
  // User-facing stuff from `Task.h` can trivially include unsafe aliasing, the
  // `folly::coro` docs include hundreds of words of pitfalls.  The intent here
  // is to catch people accidentally passing `Task`s into safer primitives, and
  // breaking their memory-safety guarantees.
  template <safe_alias>
  using folly_private_safe_alias_t = safe_alias_constant<safe_alias::unsafe>;

 private:
  friend class detail::TaskPromiseBase;
  friend class detail::TaskPromiseCrtpBase<detail::TaskPromise<T>, T>;
  friend class TaskWithExecutor<T>;

  class Awaiter {
   public:
    explicit Awaiter(handle_t coro) noexcept : coro_(coro) {}

    Awaiter(Awaiter&& other) noexcept : coro_(std::exchange(other.coro_, {})) {}

    Awaiter(const Awaiter&) = delete;

    ~Awaiter() {
      if (coro_) {
        coro_.destroy();
      }
    }

    bool await_ready() noexcept { return false; }

    template <typename Promise>
    FOLLY_NOINLINE auto await_suspend(
        coroutine_handle<Promise> continuation) noexcept {
      DCHECK(coro_);
      auto& promise = coro_.promise();

      promise.continuation_ = continuation;

      auto& calleeFrame = promise.getAsyncFrame();
      calleeFrame.setReturnAddress();

      if constexpr (detail::promiseHasAsyncFrame_v<Promise>) {
        auto& callerFrame = continuation.promise().getAsyncFrame();
        folly::pushAsyncStackFrameCallerCallee(callerFrame, calleeFrame);
        return coro_;
      } else {
        folly::resumeCoroutineWithNewAsyncStackRoot(coro_);
        return;
      }
    }

    T await_resume() {
      DCHECK(coro_);
      SCOPE_EXIT {
        std::exchange(coro_, {}).destroy();
      };
      return std::move(coro_.promise().result()).value();
    }

    folly::Try<StorageType> await_resume_try() noexcept(
        std::is_nothrow_move_constructible_v<StorageType>) {
      DCHECK(coro_);
      SCOPE_EXIT {
        std::exchange(coro_, {}).destroy();
      };
      return std::move(coro_.promise().result());
    }

#if FOLLY_HAS_RESULT
    result<T> await_resume_result() noexcept(
        std::is_nothrow_move_constructible_v<StorageType>) {
      DCHECK(coro_);
      SCOPE_EXIT {
        std::exchange(coro_, {}).destroy();
      };
      return try_to_result(std::move(coro_.promise().result()));
    }
#endif

   private:
    // This overload needed as Awaiter is returned from co_viaIfAsync() which is
    // then passed into co_withAsyncStack().
    friend Awaiter tag_invoke(
        cpo_t<co_withAsyncStack> /*unused*/, Awaiter&& awaiter) noexcept {
      return std::move(awaiter);
    }

    handle_t coro_;
  };

  Task(handle_t coro) noexcept : coro_(coro) {}

  handle_t coro_;
};

/// Make a task that trivially returns a value.
/// @param t value to be returned by the Task
template <class T>
Task<T> makeTask(T t) { __builtin_trap() /* STUB: not implemented */; }

/// Make a Task that trivially returns with no return value.
inline Task<void> makeTask() { __builtin_trap() /* STUB: not implemented */; }
/// Same as makeTask(). See Unit
inline Task<void> makeTask(Unit /*unused*/) { __builtin_trap() /* STUB: not implemented */; }

/// Make a Task that will trivially yield an Exception.
/// @param ew an exception_wrapper object
template <class T>
Task<T> makeErrorTask(exception_wrapper ew) { __builtin_trap() /* STUB: not implemented */; }

/// Make a Task out of a Try.
/// @tparam T the type of the value wrapped by the Try
/// @param t the Try to convert into a Task
/// @returns a Task that will yield the Try's value or exception.
template <class T>
Task<drop_unit_t<T>> makeResultTask(Try<T> t) { __builtin_trap() /* STUB: not implemented */; }

template <typename Promise, typename T>
inline Task<T>
detail::TaskPromiseCrtpBase<Promise, T>::get_return_object() noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly::coro

#endif // FOLLY_HAS_COROUTINES
