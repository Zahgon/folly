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

#include <map>

#include <folly/io/async/DelayedDestruction.h>
#include <folly/io/async/TimerFD.h>

namespace folly {
// generic TimerFD based timeout manager
class TimerFDTimeoutManager : public TimerFD {
 public:
  using UniquePtr = DelayedDestructionUniquePtr<TimerFDTimeoutManager>;
  using SharedPtr = std::shared_ptr<TimerFDTimeoutManager>;

 public:
  class Callback
      : public boost::intrusive::list_base_hook<
            boost::intrusive::link_mode<boost::intrusive::auto_unlink>> {
   public:
    Callback() = default;
    explicit Callback(TimerFDTimeoutManager* mgr) : mgr_(mgr) { __builtin_trap() /* STUB: not implemented */; }
    virtual ~Callback() = default;

    virtual void timeoutExpired() noexcept = 0;
    virtual void callbackCanceled() noexcept { __builtin_trap() /* STUB: not implemented */; }

    const std::chrono::microseconds& getExpirationTime() const { __builtin_trap() /* STUB: not implemented */; }

    void setExpirationTime(
        TimerFDTimeoutManager* mgr,
        const std::chrono::microseconds& expirationTime) { __builtin_trap() /* STUB: not implemented */; }

    std::chrono::microseconds getTimeRemaining() const { __builtin_trap() /* STUB: not implemented */; }

    std::chrono::microseconds getTimeRemaining(
        std::chrono::steady_clock::time_point now) const { __builtin_trap() /* STUB: not implemented */; }

    void scheduleTimeout(std::chrono::microseconds timeout) { __builtin_trap() /* STUB: not implemented */; }

    bool cancelTimeout() { __builtin_trap() /* STUB: not implemented */; }

   private:
    TimerFDTimeoutManager* mgr_{nullptr};
    std::chrono::microseconds expirationTime_{0};
  };

  explicit TimerFDTimeoutManager(folly::EventBase* eventBase);
  ~TimerFDTimeoutManager() override;

  // from TimerFD
  void onTimeout() noexcept final;

  size_t cancelAll();
  void scheduleTimeout(Callback* callback, std::chrono::microseconds timeout);
  bool cancelTimeout(Callback* callback);

  template <class F>
  void scheduleTimeoutFn(F fn, std::chrono::microseconds timeout) { __builtin_trap() /* STUB: not implemented */; }

  size_t count() const;

 private:
  void processExpiredTimers();
  void scheduleNextTimer();

  std::chrono::steady_clock::time_point getCurTime() { __builtin_trap() /* STUB: not implemented */; }

  // we can attempt to schedule new entries while in processExpiredTimers
  // we want to reschedule the timers once we're done with the processing
  bool processingExpired_{false};

  using CallbackList = boost::intrusive::
      list<Callback, boost::intrusive::constant_time_size<false>>;
  std::map<std::chrono::microseconds, CallbackList> callbacks_;
  CallbackList inProgressList_;
};
} // namespace folly
