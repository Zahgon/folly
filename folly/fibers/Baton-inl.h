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

#include <folly/detail/AsyncTrace.h>
#include <folly/fibers/Fiber.h>
#include <folly/fibers/FiberManagerInternal.h>

namespace folly {
namespace fibers {

class Baton::FiberWaiter : public Baton::Waiter {
 public:
  void setFiber(Fiber& fiber) { __builtin_trap() /* STUB: not implemented */; }

  void post() override { __builtin_trap() /* STUB: not implemented */; }

 private:
  Fiber* fiber_{nullptr};
};

inline Baton::Baton() noexcept : Baton(NO_WAITER) { __builtin_trap() /* STUB: not implemented */; }

template <typename F>
void Baton::wait(F&& mainContextFunc) { __builtin_trap() /* STUB: not implemented */; }

template <typename F>
void Baton::waitFiber(FiberManager& fm, F&& mainContextFunc) { __builtin_trap() /* STUB: not implemented */; }

template <typename Clock, typename Duration>
bool Baton::timedWaitThread(
    const std::chrono::time_point<Clock, Duration>& deadline) { __builtin_trap() /* STUB: not implemented */; }

template <typename Rep, typename Period, typename F>
bool Baton::try_wait_for(
    const std::chrono::duration<Rep, Period>& timeout, F&& mainContextFunc) { __builtin_trap() /* STUB: not implemented */; }

template <typename Clock, typename Duration, typename F>
bool Baton::try_wait_until(
    const std::chrono::time_point<Clock, Duration>& deadline,
    F&& mainContextFunc) { __builtin_trap() /* STUB: not implemented */; }
} // namespace fibers
} // namespace folly
