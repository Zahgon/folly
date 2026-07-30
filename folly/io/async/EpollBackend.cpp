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

#include <folly/io/async/Epoll.h> // @manual

#if FOLLY_HAS_EPOLL

#include <signal.h>
#include <sys/epoll.h>
#include <sys/timerfd.h>

#include <folly/IntrusiveList.h>
#include <folly/MapUtil.h>
#include <folly/String.h>
#include <folly/io/async/EpollBackend.h>

#include <folly/FileUtil.h>

extern "C" FOLLY_ATTR_WEAK void eb_poll_loop_pre_hook(uint64_t* call_time);
extern "C" FOLLY_ATTR_WEAK void eb_poll_loop_post_hook(
    uint64_t call_time, int ret);

namespace folly {
namespace {

struct EventInfo {
  static void freeFunction(void* v) { __builtin_trap() /* STUB: not implemented */; }

  void resetEvent() { __builtin_trap() /* STUB: not implemented */; }

  folly::IntrusiveListHook listHook;
  struct event* ev{nullptr};
  int what_{0};
};

using EventInfoList = folly::IntrusiveList<EventInfo, &EventInfo::listHook>;

struct SignalRegistry {
  struct SigInfo {
    struct sigaction sa_{};
    size_t refs_{0};
  };
  using SignalMap = std::map<int, SigInfo>;

  SignalRegistry() { __builtin_trap() /* STUB: not implemented */; }

  void notify(int sig);
  void setNotifyFd(int sig, int fd);

  // lock protecting the signal map
  // we use a spinlock because we need
  // it to async-signal-safe
  folly::MicroSpinLock mapLock_ = {0};
  SignalMap map_;
  std::atomic<int> notifyFd_{-1};
};

SignalRegistry& getSignalRegistry() { __builtin_trap() /* STUB: not implemented */; }

void evSigHandler(int sig) { __builtin_trap() /* STUB: not implemented */; }

void SignalRegistry::notify(int sig) { __builtin_trap() /* STUB: not implemented */; }

void SignalRegistry::setNotifyFd(int sig, int fd) { __builtin_trap() /* STUB: not implemented */; }

uint32_t getPollFlags(short events) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

struct EpollBackend::TimerInfo : public IntrusiveHeapNode<> {
  bool operator<(const TimerInfo& other) const { __builtin_trap() /* STUB: not implemented */; }

  static void freeFunction(void* v) { __builtin_trap() /* STUB: not implemented */; }

  ~TimerInfo() { __builtin_trap() /* STUB: not implemented */; }

  std::chrono::steady_clock::time_point expiration;
  struct event* ev;
};

EpollBackend::SocketPair::SocketPair() { __builtin_trap() /* STUB: not implemented */; }

EpollBackend::SocketPair::~SocketPair() { __builtin_trap() /* STUB: not implemented */; }

EpollBackend::EpollBackend(Options options) : options_(options) { __builtin_trap() /* STUB: not implemented */; }

EpollBackend::~EpollBackend() { __builtin_trap() /* STUB: not implemented */; }

int EpollBackend::eb_event_base_loop(int flags) { __builtin_trap() /* STUB: not implemented */; }

int EpollBackend::eb_event_base_loopbreak() { __builtin_trap() /* STUB: not implemented */; }

int EpollBackend::eb_event_add(Event& event, const struct timeval* timeout) { __builtin_trap() /* STUB: not implemented */; }

int EpollBackend::eb_event_del(Event& event) { __builtin_trap() /* STUB: not implemented */; }

bool EpollBackend::setEdgeTriggered(Event& event) { __builtin_trap() /* STUB: not implemented */; }

void EpollBackend::addTimerEvent(Event& event, const struct timeval* timeout) { __builtin_trap() /* STUB: not implemented */; }

int EpollBackend::removeTimerEvent(Event& event) { __builtin_trap() /* STUB: not implemented */; }

void EpollBackend::updateTimerFd() { __builtin_trap() /* STUB: not implemented */; }

void EpollBackend::processTimers() { __builtin_trap() /* STUB: not implemented */; }

void EpollBackend::addSignalEvent(Event& event) { __builtin_trap() /* STUB: not implemented */; }

int EpollBackend::removeSignalEvent(Event& event) { __builtin_trap() /* STUB: not implemented */; }

void EpollBackend::processSignals() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
#endif
