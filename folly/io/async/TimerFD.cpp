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

#include <folly/io/async/TimerFD.h>

#include <folly/FileUtil.h>

#ifdef FOLLY_HAVE_TIMERFD
#include <sys/timerfd.h>
#endif

namespace folly {
#ifdef FOLLY_HAVE_TIMERFD
// TimerFD
TimerFD::TimerFD(folly::EventBase* eventBase)
    : TimerFD(eventBase, createTimerFd()) { __builtin_trap() /* STUB: not implemented */; }

TimerFD::TimerFD(folly::EventBase* eventBase, int fd)
    : folly::EventHandler(eventBase, NetworkSocket::fromFd(fd)), fd_(fd) { __builtin_trap() /* STUB: not implemented */; }

TimerFD::~TimerFD() { __builtin_trap() /* STUB: not implemented */; }

void TimerFD::close() { __builtin_trap() /* STUB: not implemented */; }

void TimerFD::schedule(std::chrono::microseconds timeout) { __builtin_trap() /* STUB: not implemented */; }

void TimerFD::cancel() { __builtin_trap() /* STUB: not implemented */; }

bool TimerFD::setTimer(std::chrono::microseconds useconds) { __builtin_trap() /* STUB: not implemented */; }

void TimerFD::handlerReady(uint16_t events) noexcept { __builtin_trap() /* STUB: not implemented */; }

int TimerFD::createTimerFd() { __builtin_trap() /* STUB: not implemented */; }
#else
TimerFD::TimerFD(folly::EventBase* eventBase) : timeout_(eventBase, this) { __builtin_trap() /* STUB: not implemented */; }

TimerFD::~TimerFD() { __builtin_trap() /* STUB: not implemented */; }

void TimerFD::schedule(std::chrono::microseconds timeout) { __builtin_trap() /* STUB: not implemented */; }

void TimerFD::cancel() { __builtin_trap() /* STUB: not implemented */; }

TimerFD::TimerFDAsyncTimeout::TimerFDAsyncTimeout(
    folly::EventBase* eventBase, TimerFD* timerFd)
    : folly::AsyncTimeout(eventBase), timerFd_(timerFd) { __builtin_trap() /* STUB: not implemented */; }

void TimerFD::TimerFDAsyncTimeout::timeoutExpired() noexcept { __builtin_trap() /* STUB: not implemented */; }
#endif
} // namespace folly
