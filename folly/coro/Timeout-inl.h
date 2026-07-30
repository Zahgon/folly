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

#include <folly/CancellationToken.h>
#include <folly/coro/Baton.h>
#include <folly/coro/WithCancellation.h>

#if FOLLY_HAS_COROUTINES

namespace folly::coro {

namespace detail {

template <bool>
struct DiscardImpl {
  folly::coro::Baton baton;
  exception_wrapper timeoutResult;
  bool parentCancelled = false;
  bool checkedTimeout = false;
};

template <>
struct DiscardImpl<false> {};

template <
    typename SemiAwaitable,
    typename Duration,
    bool discard,
    typename Fn,
    typename TimekeeperPtr>
typename detail::TimeoutTask<SemiAwaitable, TimekeeperPtr> timeoutImpl(
    Fn semiFn, Duration timeoutDuration, TimekeeperPtr tk) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

template <typename SemiAwaitable, typename Duration, typename TimekeeperPtr>
typename detail::TimeoutTask<SemiAwaitable, TimekeeperPtr> timeout(
    SemiAwaitable semiAwaitable, Duration timeoutDuration, TimekeeperPtr tk) { __builtin_trap() /* STUB: not implemented */; }

template <typename SemiAwaitable, typename Duration, typename TimekeeperPtr>
typename detail::TimeoutTask<SemiAwaitable, TimekeeperPtr> timeoutNoDiscard(
    SemiAwaitable semiAwaitable, Duration timeoutDuration, TimekeeperPtr tk) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly::coro

#endif // FOLLY_HAS_COROUTINES
