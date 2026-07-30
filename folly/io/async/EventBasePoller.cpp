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

#include <folly/io/async/EventBasePoller.h>

#include <atomic>
#include <stdexcept>

#include <boost/polymorphic_cast.hpp>
#include <fmt/format.h>
#include <glog/logging.h>
#include <folly/FileUtil.h>
#include <folly/String.h>
#include <folly/io/async/Epoll.h>
#include <folly/io/async/Liburing.h>
#include <folly/lang/Align.h>
#include <folly/portability/GFlags.h>
#include <folly/synchronization/Baton.h>
#include <folly/system/ThreadName.h>

#if FOLLY_HAS_EPOLL
// @lint-ignore CLANGTIDY facebook-hte-PortabilityInclude-poll.h
#include <poll.h>
#include <sys/epoll.h>
#include <sys/eventfd.h>
#endif

#if FOLLY_HAS_LIBURING
#include <liburing.h> // @manual
#endif

FOLLY_GFLAGS_DEFINE_string(
    folly_event_base_poller_backend,
    "epoll",
    "Available EventBasePoller backends: \"epoll\", \"io_uring\"");
FOLLY_GFLAGS_DEFINE_uint64(
    folly_event_base_poller_spin_us,
    10,
    "Spin-wait for events up to this amount before blocking wait");
FOLLY_GFLAGS_DEFINE_uint64(
    folly_event_base_poller_sleep_us,
    0,
    "Sleep for this amount before doing a blocking wait for events");

// Epoll backend.
FOLLY_GFLAGS_DEFINE_uint64(
    folly_event_base_poller_epoll_max_events,
    64,
    "Maximum number of events to process in one iteration when "
    "using the epoll EventBasePoller backend");
FOLLY_GFLAGS_DEFINE_bool(
    folly_event_base_poller_epoll_rearm_inline,
    true,
    "When using epoll backend, re-arm events inline in handoff() instead of "
    "returning them to the poller thread");

// io_uring backend.
FOLLY_GFLAGS_DEFINE_uint64(
    folly_event_base_poller_io_uring_sq_entries,
    128,
    "Minimum number of entries to allocate for the submission queue when "
    "using the io_uring EventBasePoller backend");

namespace folly::detail {

namespace {

template <class T>
class Queue {
 public:
  bool insert(T* t) { __builtin_trap() /* STUB: not implemented */; }

  T* arm() { __builtin_trap() /* STUB: not implemented */; }

 private:
  static T* kQueueArmedTag() { __builtin_trap() /* STUB: not implemented */; }

  std::atomic<T*> head_{kQueueArmedTag()};
};

#if FOLLY_HAS_EPOLL

class EventBasePollerImpl : public EventBasePoller {
  class FdGroupImpl;

 public:
  explicit EventBasePollerImpl(bool rearmInline)
      : rearmInline_(rearmInline),
        notificationEv_(
            Event::NotificationFd{}, ::eventfd(0, EFD_CLOEXEC | EFD_NONBLOCK)) { __builtin_trap() /* STUB: not implemented */; }

  ~EventBasePollerImpl() override { __builtin_trap() /* STUB: not implemented */; }

  std::unique_ptr<FdGroup> makeFdGroup(ReadyCallback readyCallback) override;

 protected:
  void startLoop() { __builtin_trap() /* STUB: not implemented */; }

  void stopLoop() { __builtin_trap() /* STUB: not implemented */; }

  struct Event final : public Handle {
    struct NotificationFd {};

    Event(FdGroupImpl& group_, int fd_, void* userData)
        : Handle(userData), group(&group_), fd(fd_) { __builtin_trap() /* STUB: not implemented */; }
    // Special internal event to poll the notification eventfd.
    Event(NotificationFd, int fd_) : Handle(nullptr), group(nullptr), fd(fd_) { __builtin_trap() /* STUB: not implemented */; }

    ~Event() override { __builtin_trap() /* STUB: not implemented */; }

    bool isNotificationFd() const { __builtin_trap() /* STUB: not implemented */; }

    // TSAN is not able to recognize the happens-before relationship between
    // rearming (epoll_ctl) and handling ready events, so use a fake mutex to
    // introduce the expected relationships and at the same time check them.
    FOLLY_ALWAYS_INLINE void markReady() { __builtin_trap() /* STUB: not implemented */; }
    FOLLY_ALWAYS_INLINE void markProcessed() { __builtin_trap() /* STUB: not implemented */; }

    void handoff(bool done) override;

    void handleHandoff();
    void join();

    FdGroupImpl* group;
    const int fd;
    bool registered = false; // Managed by addEvent()/delEvent().
    Event* next{nullptr}; // Managed by Queue.

   private:
    bool joining_ = false;
    Baton<> joined_;
#ifdef FOLLY_SANITIZE_THREAD
    std::atomic<bool> ready_{true};
#endif
  };

 private:
  virtual void setup() = 0;
  virtual void teardown() = 0;
  virtual void addEvent(Event* event) = 0;
  virtual void delEvent(Event* event) = 0;
  virtual bool waitForEvents(
      std::chrono::steady_clock::time_point loopStart) = 0;

  void notifyEvfd();
  void returnEvent(Event* event);

  void handleNotification();
  void handleReadyEvents();
  void loop(folly::Baton<>& started);

 protected:
  const bool rearmInline_;
  std::vector<Event*> readyEvents_;

 private:
  std::atomic<size_t> numGroups_{0};
  Event notificationEv_;
  std::vector<std::unique_ptr<Event>> events_;
  std::unique_ptr<std::thread> loopThread_;
  std::vector<Handle*> readyHandles_; // Cache allocation.
  std::atomic<bool> stop_{false};
  Queue<Event> returnQueue_;
};

class EventBasePollerImpl::FdGroupImpl final : public FdGroup {
 public:
  FdGroupImpl(EventBasePollerImpl& parent_, ReadyCallback readyCallback_)
      : parent(parent_), readyCallback(std::move(readyCallback_)) { __builtin_trap() /* STUB: not implemented */; }

  ~FdGroupImpl() override { __builtin_trap() /* STUB: not implemented */; }

  std::unique_ptr<Handle> add(int fd, void* userData) override { __builtin_trap() /* STUB: not implemented */; }

  void reclaim(std::unique_ptr<Handle> handle) override { __builtin_trap() /* STUB: not implemented */; }

  EventBasePollerImpl& parent;
  const ReadyCallback readyCallback;

 private:
  size_t numHandles_ = 0;
};

void EventBasePollerImpl::Event::handoff(bool done) { __builtin_trap() /* STUB: not implemented */; }

void EventBasePollerImpl::Event::handleHandoff() { __builtin_trap() /* STUB: not implemented */; }

void EventBasePollerImpl::Event::join() { __builtin_trap() /* STUB: not implemented */; }

void EventBasePollerImpl::notifyEvfd() { __builtin_trap() /* STUB: not implemented */; }

void EventBasePollerImpl::returnEvent(Event* event) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<EventBasePoller::FdGroup> EventBasePollerImpl::makeFdGroup(
    ReadyCallback readyCallback) { __builtin_trap() /* STUB: not implemented */; }

void EventBasePollerImpl::handleNotification() { __builtin_trap() /* STUB: not implemented */; }

void EventBasePollerImpl::handleReadyEvents() { __builtin_trap() /* STUB: not implemented */; }

void EventBasePollerImpl::loop(folly::Baton<>& started) { __builtin_trap() /* STUB: not implemented */; }

class EventBasePollerEpoll final : public EventBasePollerImpl {
 public:
  EventBasePollerEpoll()
      : EventBasePollerImpl(FLAGS_folly_event_base_poller_epoll_rearm_inline) { __builtin_trap() /* STUB: not implemented */; }

  ~EventBasePollerEpoll() override { __builtin_trap() /* STUB: not implemented */; }

  void setup() override { __builtin_trap() /* STUB: not implemented */; }

  void teardown() override { __builtin_trap() /* STUB: not implemented */; }

  void addEvent(Event* event) override { __builtin_trap() /* STUB: not implemented */; }

  void delEvent(Event* event) override { __builtin_trap() /* STUB: not implemented */; }

  bool waitForEvents(std::chrono::steady_clock::time_point loopStart) override { __builtin_trap() /* STUB: not implemented */; }

 private:
  const size_t kMaxEvents = FLAGS_folly_event_base_poller_epoll_max_events;
  int epFd_{-1};
  std::vector<struct epoll_event> epollEvents_{kMaxEvents};
};

#if FOLLY_HAS_LIBURING

namespace {

void enableFlagsIfSupported(
    struct io_uring_params& params, uint32_t desiredFlags, const char* msg) { __builtin_trap() /* STUB: not implemented */; }

#define ENABLE_FLAGS_IF_SUPPORTED(params, desiredFlags) \
  enableFlagsIfSupported(params, desiredFlags, #desiredFlags)

} // namespace

class EventBasePollerIoUring final : public EventBasePollerImpl {
 public:
  EventBasePollerIoUring()
      // io_uring does not support concurrent submissions.
      : EventBasePollerImpl(/* rearmInline */ false) { __builtin_trap() /* STUB: not implemented */; }

  ~EventBasePollerIoUring() override { __builtin_trap() /* STUB: not implemented */; }

  void setup() override { __builtin_trap() /* STUB: not implemented */; }

  void teardown() override { __builtin_trap() /* STUB: not implemented */; }

  void addEvent(Event* event) override { __builtin_trap() /* STUB: not implemented */; }

  void delEvent(Event* /* event */) override { __builtin_trap() /* STUB: not implemented */; }

  bool waitForEvents(std::chrono::steady_clock::time_point loopStart) override { __builtin_trap() /* STUB: not implemented */; }

 private:
  void submitPendingSqes() { __builtin_trap() /* STUB: not implemented */; }

  struct io_uring ring_;
  size_t numPendingSqes_ = 0;
  alignas(cacheline_align_v) uint64_t eventFdBuf_;
};

#endif // FOLLY_HAS_LIBURING

#endif // FOLLY_HAS_EPOLL

} // namespace

void EventBasePoller::Stats::update(
    int numEvents, Duration wait, Duration busy) { __builtin_trap() /* STUB: not implemented */; }

EventBasePoller::Handle::~Handle() = default;

EventBasePoller::FdGroup::~FdGroup() = default;

EventBasePoller::~EventBasePoller() = default;

/* static */ EventBasePoller& EventBasePoller::get() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly::detail
