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

#ifndef __STDC_FORMAT_MACROS
#define __STDC_FORMAT_MACROS
#endif

#include <folly/io/async/EventBase.h>

#include <fcntl.h>

#include <memory>
#include <mutex>
#include <thread>

#include <folly/Chrono.h>
#include <folly/ExceptionString.h>
#include <folly/Memory.h>
#include <folly/String.h>
#include <folly/io/async/EventBaseAtomicNotificationQueue.h>
#include <folly/io/async/EventBaseBackendBase.h>
#include <folly/io/async/EventBaseLocal.h>
#include <folly/io/async/VirtualEventBase.h>
#include <folly/lang/Assume.h>
#include <folly/portability/Unistd.h>
#include <folly/synchronization/Baton.h>
#include <folly/synchronization/EventCount.h>
#include <folly/system/ThreadId.h>
#include <folly/system/ThreadName.h>

#if defined(__linux__) && !FOLLY_MOBILE
#define FOLLY_USE_EPOLLET

#include <sys/epoll.h>

struct event_base {
  void* evsel;
  void* evbase;
};

struct epollop {
  void* fds;
  int nfds;
  void* events;
  int nevents;
  int epfd;
};
#endif

namespace {

class EventBaseBackend : public folly::EventBaseBackendBase {
 public:
  EventBaseBackend();
  explicit EventBaseBackend(event_base* evb);
  ~EventBaseBackend() override;

  event_base* getEventBase() override { __builtin_trap() /* STUB: not implemented */; }

  int eb_event_base_loop(int flags) override;
  int eb_event_base_loopbreak() override;

  int eb_event_add(Event& event, const struct timeval* timeout) override;
  int eb_event_del(EventBaseBackendBase::Event& event) override;

  bool eb_event_active(Event& event, int res) override;

  bool setEdgeTriggered(Event& event) override;

 private:
  event_base* evb_;
};

EventBaseBackend::EventBaseBackend() { __builtin_trap() /* STUB: not implemented */; }

EventBaseBackend::EventBaseBackend(event_base* evb) : evb_(evb) { __builtin_trap() /* STUB: not implemented */; }

int EventBaseBackend::eb_event_base_loop(int flags) { __builtin_trap() /* STUB: not implemented */; }

int EventBaseBackend::eb_event_base_loopbreak() { __builtin_trap() /* STUB: not implemented */; }

int EventBaseBackend::eb_event_add(
    Event& event, const struct timeval* timeout) { __builtin_trap() /* STUB: not implemented */; }

int EventBaseBackend::eb_event_del(EventBaseBackendBase::Event& event) { __builtin_trap() /* STUB: not implemented */; }

bool EventBaseBackend::eb_event_active(Event& event, int res) { __builtin_trap() /* STUB: not implemented */; }

bool EventBaseBackend::setEdgeTriggered(Event& event) { __builtin_trap() /* STUB: not implemented */; }

EventBaseBackend::~EventBaseBackend() { __builtin_trap() /* STUB: not implemented */; }

class TestEventBaseBackend : public EventBaseBackend {
 public:
  explicit TestEventBaseBackend(int napiId) : napiId_(napiId) { __builtin_trap() /* STUB: not implemented */; }

  int getNapiId() const override { __builtin_trap() /* STUB: not implemented */; }

 private:
  int napiId_;
};

} // namespace

namespace folly {

class EventBase::LoopCallbacksDeadline {
 public:
  void reset(EventBase& evb) { __builtin_trap() /* STUB: not implemented */; }

  // Should be checked only after at least one callback has been processed, to
  // guarantee forward progress.
  bool expired() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  // Use the fastest clock, here millisecond granularity is enough.
  using Clock = folly::chrono::coarse_steady_clock;
  Clock::time_point deadline_;
};

class EventBase::FuncRunner {
 public:
  explicit FuncRunner(EventBase& eventBase)
      : eventBase_(eventBase), curLoopCnt_(eventBase_.nextLoopCnt_) { __builtin_trap() /* STUB: not implemented */; }

  AtomicNotificationQueueTaskStatus operator()(Func&& func) noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  EventBase& eventBase_;
  LoopCallbacksDeadline deadline_;
  size_t curLoopCnt_;
};

class EventBase::ThreadIdCollector : public WorkerProvider {
 public:
  explicit ThreadIdCollector(EventBase& parent) : parent_(parent) { __builtin_trap() /* STUB: not implemented */; }

  IdsWithKeepAlive collectThreadIds() override { __builtin_trap() /* STUB: not implemented */; }

  void awaitOutstandingKeepAlives() { __builtin_trap() /* STUB: not implemented */; }

 private:
  class Guard : public KeepAlive {
   public:
    Guard(ThreadIdCollector& parent) : parent_(parent) { __builtin_trap() /* STUB: not implemented */; }

    ~Guard() override { __builtin_trap() /* STUB: not implemented */; }

   private:
    ThreadIdCollector& parent_;
  };

  EventBase& parent_;
  std::atomic<size_t> keepAlives_ = 0;
  EventCount wakeUp_;
};

/*
 * EventBase methods
 */

EventBase::EventBase(std::chrono::milliseconds tickInterval)
    : EventBase(Options().setTimerTickInterval(tickInterval)) { __builtin_trap() /* STUB: not implemented */; }

EventBase::EventBase(bool enableTimeMeasurement)
    : EventBase(Options().setSkipTimeMeasurement(!enableTimeMeasurement)) { __builtin_trap() /* STUB: not implemented */; }

// takes ownership of the event_base
EventBase::EventBase(event_base* evb, bool enableTimeMeasurement)
    : EventBase(
          Options()
              .setBackendFactory([evb] {
                return std::make_unique<EventBaseBackend>(evb);
              })
              .setSkipTimeMeasurement(!enableTimeMeasurement)) { __builtin_trap() /* STUB: not implemented */; }

EventBase::EventBase(Options options)
    : intervalDuration_(options.timerTickInterval),
      enableTimeMeasurement_(!options.skipTimeMeasurement),
      loopCallbacksTimeslice_(options.loopCallbacksTimeslice),
      runOnceCallbacks_(nullptr),
      stop_(false),
      queue_(nullptr),
      maxLatency_(0),
      avgLoopTime_(std::chrono::seconds(2)),
      maxLatencyLoopTime_(avgLoopTime_),
      nextLoopCnt_(
          std::size_t(-40)) // Early wrap-around so bugs will manifest soon
      ,
      latestLoopCnt_(nextLoopCnt_),
      startWork_(),
      observer_(nullptr),
      observerSampleCount_(0),
      evb_(
          options.backendFactory
              ? options.backendFactory()
              : getDefaultBackend()),
      threadIdCollector_(std::make_unique<ThreadIdCollector>(*this)) { __builtin_trap() /* STUB: not implemented */; }

EventBase::~EventBase() { __builtin_trap() /* STUB: not implemented */; }

void EventBase::setStrictLoopThread() { __builtin_trap() /* STUB: not implemented */; }

bool EventBase::tryDeregister(detail::EventBaseLocalBase& evbl) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<EventBaseBackendBase> EventBase::getDefaultBackend() { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<EventBaseBackendBase> EventBase::getTestBackend(int napiId) { __builtin_trap() /* STUB: not implemented */; }

size_t EventBase::getNotificationQueueSize() const { __builtin_trap() /* STUB: not implemented */; }

size_t EventBase::getNumLoopCallbacks() const { __builtin_trap() /* STUB: not implemented */; }

uint32_t EventBase::getMaxReadAtOnce() const { __builtin_trap() /* STUB: not implemented */; }

void EventBase::setMaxReadAtOnce(uint32_t maxAtOnce) { __builtin_trap() /* STUB: not implemented */; }

bool EventBase::isInEventBaseThread() const { __builtin_trap() /* STUB: not implemented */; }

bool EventBase::inRunningEventBaseThread() const { __builtin_trap() /* STUB: not implemented */; }

void EventBase::checkIsInEventBaseThread() const { __builtin_trap() /* STUB: not implemented */; }

// Set smoothing coefficient for loop load average; input is # of milliseconds
// for exp(-1) decay.
void EventBase::setLoadAvgMsec(std::chrono::milliseconds ms) { __builtin_trap() /* STUB: not implemented */; }

void EventBase::resetLoadAvg(double value) { __builtin_trap() /* STUB: not implemented */; }

static std::chrono::milliseconds getTimeDelta(
    std::chrono::steady_clock::time_point* prev) { __builtin_trap() /* STUB: not implemented */; }

void EventBase::waitUntilRunning() { __builtin_trap() /* STUB: not implemented */; }

// enters the event_base loop -- will only exit when forced to
bool EventBase::loop() { __builtin_trap() /* STUB: not implemented */; }

bool EventBase::loopIgnoreKeepAlive() { __builtin_trap() /* STUB: not implemented */; }

bool EventBase::loopOnce(int flags) { __builtin_trap() /* STUB: not implemented */; }

bool EventBase::isSuccess(LoopStatus status) { __builtin_trap() /* STUB: not implemented */; }

bool EventBase::loopBody(int flags, LoopOptions options) { __builtin_trap() /* STUB: not implemented */; }

void EventBase::loopPollSetup() { __builtin_trap() /* STUB: not implemented */; }

bool EventBase::loopPoll(LoopPollOptions options) { __builtin_trap() /* STUB: not implemented */; }

void EventBase::loopPollCleanup() { __builtin_trap() /* STUB: not implemented */; }

EventBase::LoopStatus EventBase::loopWithSuspension() { __builtin_trap() /* STUB: not implemented */; }

void EventBase::loopMainSetup() { __builtin_trap() /* STUB: not implemented */; }

EventBase::LoopStatus EventBase::loopMain(int flags, LoopOptions options) { __builtin_trap() /* STUB: not implemented */; }

void EventBase::loopMainCleanup() { __builtin_trap() /* STUB: not implemented */; }

bool EventBase::keepAliveAcquire() noexcept { __builtin_trap() /* STUB: not implemented */; }

void EventBase::keepAliveRelease() noexcept { __builtin_trap() /* STUB: not implemented */; }

size_t EventBase::loopKeepAliveCount() { __builtin_trap() /* STUB: not implemented */; }

void EventBase::applyLoopKeepAlive() { __builtin_trap() /* STUB: not implemented */; }

void EventBase::loopForever() { __builtin_trap() /* STUB: not implemented */; }

void EventBase::bumpHandlingTime() { __builtin_trap() /* STUB: not implemented */; }

void EventBase::terminateLoopSoon() { __builtin_trap() /* STUB: not implemented */; }

void EventBase::runInLoop(
    LoopCallback* callback,
    bool thisIteration,
    std::shared_ptr<RequestContext> rctx) { __builtin_trap() /* STUB: not implemented */; }

void EventBase::runInLoop(Func cob, bool thisIteration) { __builtin_trap() /* STUB: not implemented */; }

void EventBase::runOnDestruction(OnDestructionCallback& callback) { __builtin_trap() /* STUB: not implemented */; }

void EventBase::runOnDestruction(Func f) { __builtin_trap() /* STUB: not implemented */; }

void EventBase::runOnDestructionStart(OnDestructionCallback& callback) { __builtin_trap() /* STUB: not implemented */; }

void EventBase::runOnDestructionStart(Func f) { __builtin_trap() /* STUB: not implemented */; }

void EventBase::runBeforeLoop(LoopCallback* callback) { __builtin_trap() /* STUB: not implemented */; }

void EventBase::runAfterLoop(LoopCallback* callback) { __builtin_trap() /* STUB: not implemented */; }

void EventBase::runInEventBaseThread(Func fn) noexcept { __builtin_trap() /* STUB: not implemented */; }

void EventBase::runInEventBaseThreadAlwaysEnqueue(Func fn) noexcept { __builtin_trap() /* STUB: not implemented */; }

void EventBase::runInEventBaseThreadAlwaysEnqueue(
    std::shared_ptr<RequestContext>&& ctx, Func fn) noexcept { __builtin_trap() /* STUB: not implemented */; }

void EventBase::runInEventBaseThreadAndWait(Func fn) noexcept { __builtin_trap() /* STUB: not implemented */; }

void EventBase::runImmediatelyOrRunInEventBaseThreadAndWait(Func fn) noexcept { __builtin_trap() /* STUB: not implemented */; }

void EventBase::runImmediatelyOrRunInEventBaseThread(Func fn) noexcept { __builtin_trap() /* STUB: not implemented */; }

// Swap callbacks with currentCallbacks and execute currentCallbacks, so that if
// any of these callbacks in turn schedule more callbacks, those new callbacks
// won't be run until the next iteration around the event loop.  This prevents
// runInLoop() callbacks from being able to start file descriptor and timeout
// based events.
bool EventBase::swapAndRunLoopCallbackList(
    LoopCallbackList& callbacks,
    LoopCallbackList& currentCallbacks,
    bool enforceDeadline) { __builtin_trap() /* STUB: not implemented */; }

bool EventBase::runLoopCallbacks() { __builtin_trap() /* STUB: not implemented */; }

void EventBase::initNotificationQueue() { __builtin_trap() /* STUB: not implemented */; }

void EventBase::SmoothLoopTime::setTimeInterval(
    std::chrono::microseconds timeInterval) { __builtin_trap() /* STUB: not implemented */; }

void EventBase::SmoothLoopTime::reset(double value) { __builtin_trap() /* STUB: not implemented */; }

void EventBase::SmoothLoopTime::addSample(
    std::chrono::microseconds total, std::chrono::microseconds busy) { __builtin_trap() /* STUB: not implemented */; }

bool EventBase::nothingHandledYet() const noexcept { __builtin_trap() /* STUB: not implemented */; }

void EventBase::attachTimeoutManager(AsyncTimeout* obj, InternalEnum internal) { __builtin_trap() /* STUB: not implemented */; }

void EventBase::detachTimeoutManager(AsyncTimeout* obj) { __builtin_trap() /* STUB: not implemented */; }

bool EventBase::scheduleTimeout(
    AsyncTimeout* obj, TimeoutManager::timeout_type timeout) { __builtin_trap() /* STUB: not implemented */; }

void EventBase::cancelTimeout(AsyncTimeout* obj) { __builtin_trap() /* STUB: not implemented */; }

void EventBase::setName(const std::string& name) { __builtin_trap() /* STUB: not implemented */; }

const std::string& EventBase::getName() { __builtin_trap() /* STUB: not implemented */; }

std::thread::id EventBase::getLoopThreadId() { __builtin_trap() /* STUB: not implemented */; }

void EventBase::scheduleAt(Func&& fn, TimePoint const& timeout) { __builtin_trap() /* STUB: not implemented */; }

event_base* EventBase::getLibeventBase() const { __builtin_trap() /* STUB: not implemented */; }

const char* EventBase::getLibeventVersion() { __builtin_trap() /* STUB: not implemented */; }
const char* EventBase::getLibeventMethod() { __builtin_trap() /* STUB: not implemented */; }

VirtualEventBase& EventBase::getVirtualEventBase() { __builtin_trap() /* STUB: not implemented */; }

VirtualEventBase* EventBase::tryGetVirtualEventBase() { __builtin_trap() /* STUB: not implemented */; }

EventBase* EventBase::getEventBase() { __builtin_trap() /* STUB: not implemented */; }

WorkerProvider* EventBase::getThreadIdCollector() { __builtin_trap() /* STUB: not implemented */; }

EventBase::OnDestructionCallback::~OnDestructionCallback() { __builtin_trap() /* STUB: not implemented */; }

void EventBase::OnDestructionCallback::runCallback() noexcept { __builtin_trap() /* STUB: not implemented */; }

void EventBase::OnDestructionCallback::schedule(
    Function<void(OnDestructionCallback&)> linker,
    Function<void(OnDestructionCallback&)> eraser) { __builtin_trap() /* STUB: not implemented */; }

bool EventBase::OnDestructionCallback::cancel() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
