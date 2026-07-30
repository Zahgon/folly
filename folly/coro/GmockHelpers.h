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

#include <atomic>
#include <type_traits>

#include <folly/coro/BlockingWait.h>
#include <folly/coro/Coroutine.h>
#include <folly/coro/GtestHelpers.h>
#include <folly/coro/Result.h>
#include <folly/coro/Task.h>
#include <folly/portability/GMock.h>

#if FOLLY_HAS_COROUTINES

namespace folly {
namespace coro {
namespace gmock_helpers {

// This helper function is intended for use in GMock implementations where the
// implementation of the method is a coroutine lambda.
//
// The GMock framework internally always takes a copy of an action/lambda
// before invoking it to prevent cases where invoking the method might end
// up destroying itself.
//
// However, this is problematic for coroutine-lambdas-with-captures as the
// return-value from invoking a coroutine lambda will typically capture a
// reference to the copy of the lambda which will immediately become a dangling
// reference as soon as the mocking framework returns that value to the caller.
//
// Use this action-factory instead of Invoke() when passing coroutine-lambdas
// to mock definitions to ensure that a copy of the lambda is kept alive until
// the coroutine completes. It does this by invoking the lambda using the
// folly::coro::co_invoke() helper instead of directly invoking the lambda.
//
//
// Example:
//   using namespace ::testing
//   using namespace folly::coro::gmock_helpers;
//
//   MockFoo mock;
//   int fooCallCount = 0;
//
//   EXPECT_CALL(mock, foo(_))
//     .WillRepeatedly(CoInvoke(
//         [&](int x) -> folly::coro::Task<int> {
//           ++fooCallCount;
//           co_return x + 1;
//         }));
//
template <typename F>
auto CoInvoke(F&& f) { __builtin_trap() /* STUB: not implemented */; }

// Member function overload
template <class Class, typename MethodPtr>
auto CoInvoke(Class* obj_ptr, MethodPtr method_ptr) { __builtin_trap() /* STUB: not implemented */; }

// CoInvoke variant that does not pass arguments to callback function.
//
// Example:
//   using namespace ::testing
//   using namespace folly::coro::gmock_helpers;
//
//   MockFoo mock;
//   int fooCallCount = 0;
//
//   EXPECT_CALL(mock, foo(_))
//     .WillRepeatedly(CoInvokeWithoutArgs(
//         [&]() -> folly::coro::Task<int> {
//           ++fooCallCount;
//           co_return 42;
//         }));
template <typename F>
auto CoInvokeWithoutArgs(F&& f) { __builtin_trap() /* STUB: not implemented */; }

// Member function overload
template <class Class, typename MethodPtr>
auto CoInvokeWithoutArgs(Class* obj_ptr, MethodPtr method_ptr) { __builtin_trap() /* STUB: not implemented */; }

namespace detail {

// Matcher implementation that wraps a Task and delegates to an inner matcher
// (typically ::testing::Throws or ::testing::ThrowsMessage).
// This allows CoThrows/CoThrowsMessage to reuse GMock's exception matchers.
template <typename InnerMatcher>
class CoroExceptionMatcherImpl {
 public:
  explicit CoroExceptionMatcherImpl(InnerMatcher inner_matcher)
      : inner_matcher_(std::move(inner_matcher)),
        // Convert the inner matcher to a concrete Matcher type so we can
        // use its DescribeTo/DescribeNegationTo methods.
        callable_matcher_(inner_matcher_) { __builtin_trap() /* STUB: not implemented */; }

  void DescribeTo(std::ostream* os) const { __builtin_trap() /* STUB: not implemented */; }

  void DescribeNegationTo(std::ostream* os) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename T>
  bool MatchAndExplain(T&& x, ::testing::MatchResultListener* listener) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  InnerMatcher inner_matcher_;
  ::testing::Matcher<std::function<void()>> callable_matcher_;
};

template <typename Fn>
auto makeCoAction(Fn&& fn) { __builtin_trap() /* STUB: not implemented */; }

// Helper class to capture a ByMove return value for mocked coroutine function.
// Adds a test failure if it is moved twice like:
//    .WillRepeatedly(CoReturnByMove...)
template <typename R>
struct OnceForwarder {
  static_assert(std::is_reference_v<R>);
  using V = remove_cvref_t<R>;

  explicit OnceForwarder(R r) noexcept(std::is_nothrow_constructible_v<V>)
      : val_(static_cast<R>(r)) { __builtin_trap() /* STUB: not implemented */; }

  R operator()() noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  V val_;
  std::atomic<bool> performed_ = false;
};

// Allow to return a value by providing a convertible value.
// This works similarly to Return(x):
// MOCK_METHOD1(Method, T(U));
// EXPECT_CALL(mock, Method(_)).WillOnce(Return(F()));
// should work as long as F is convertible to T.
template <typename T>
class CoReturnImpl {
 public:
  explicit CoReturnImpl(T&& value) : value_(std::move(value)) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Result, typename ArgumentTuple>
  Result Perform(const ArgumentTuple& /* unused */) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  T value_;
};

template <typename T>
class CoReturnByMoveImpl {
 public:
  explicit CoReturnByMoveImpl(std::shared_ptr<OnceForwarder<T&&>> forwarder)
      : forwarder_(std::move(forwarder)) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Result, typename ArgumentTuple>
  Result Perform(const ArgumentTuple& /* unused */) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  std::shared_ptr<OnceForwarder<T&&>> forwarder_;
};

} // namespace detail

// Helper functions to adapt CoRoutines enabled functions to be mocked using
// gMock. CoReturn and CoThrows are gMock Action types that mirror the Return
// and Throws Action types used in EXPECT_CALL|ON_CALL invocations.
//
// Example:
//   using namespace ::testing
//   using namespace folly::coro::gmock_helpers;
//
//   MockFoo mock;
//   std::string result = "abc";
//
//   EXPECT_CALL(mock, co_foo(_))
//     .WillRepeatedly(CoReturn(result));
//
//   // For Task<void> return types.
//   EXPECT_CALL(mock, co_bar(_))
//     .WillRepeatedly(CoReturn());
//
//   // For returning by move.
//   EXPECT_CALL(mock, co_bar(_))
//     .WillRepeatedly(CoReturnByMove(std::move(result)));
//
//   // For returning by move.
//   EXPECT_CALL(mock, co_bar(_))
//     .WillRepeatedly(CoReturnByMove(std::make_unique(result)));
//
//
//  EXPECT_CALL(mock, co_foo(_))
//     .WillRepeatedly(CoThrow<std::string>(std::runtime_error("error")));
template <typename T>
auto CoReturn(T ret) { __builtin_trap() /* STUB: not implemented */; }

inline auto CoReturn() { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
auto CoReturnByMove(T&& ret) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename Ex>
auto CoThrow(Ex&& e) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
auto CoStoppedMayThrow() { __builtin_trap() /* STUB: not implemented */; }

// CoThrows()
// CoThrows(exceptionMatcher)
// CoThrowsMessage(messageMatcher)
//
// These matchers accept a folly::coro::Task and verify that when awaited,
// it throws an exception with the given type and properties.
//
// Examples:
//
//   EXPECT_THAT(
//       []() -> folly::coro::Task<void> {
//         throw std::runtime_error("message");
//         co_return;
//       }(),
//       CoThrows<std::runtime_error>());
//
//   EXPECT_THAT(
//       []() -> folly::coro::Task<void> {
//         throw std::runtime_error("message");
//         co_return;
//       }(),
//       CoThrowsMessage<std::runtime_error>(HasSubstr("message")));
//
//   EXPECT_THAT(
//       []() -> folly::coro::Task<void> {
//         throw std::runtime_error("message");
//         co_return;
//       }(),
//       CoThrows<std::runtime_error>(
//           Property(&std::runtime_error::what, HasSubstr("message"))));

template <typename Err>
auto CoThrows() { __builtin_trap() /* STUB: not implemented */; }

template <typename Err, typename ExceptionMatcher>
auto CoThrows(const ExceptionMatcher& exception_matcher) { __builtin_trap() /* STUB: not implemented */; }

template <typename Err, typename MessageMatcher>
auto CoThrowsMessage(MessageMatcher&& message_matcher) { __builtin_trap() /* STUB: not implemented */; }

} // namespace gmock_helpers
} // namespace coro
} // namespace folly

#define CO_ASSERT_THAT(value, matcher) \
  CO_ASSERT_PRED_FORMAT1(              \
      ::testing::internal::MakePredicateFormatterFromMatcher(matcher), value)

#endif // FOLLY_HAS_COROUTINES
