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

#include <folly/io/async/AsyncTimeout.h>

#include <cassert>

#include <glog/logging.h>

#include <folly/io/async/EventBase.h>
#include <folly/io/async/EventUtil.h>
#include <folly/net/NetworkSocket.h>

namespace folly {

AsyncTimeout::AsyncTimeout(
    TimeoutManager* timeoutManager, InternalEnum internal)
    : timeoutManager_(timeoutManager) { __builtin_trap() /* STUB: not implemented */; }

AsyncTimeout::AsyncTimeout(TimeoutManager* timeoutManager)
    : AsyncTimeout(timeoutManager, TimeoutManager::InternalEnum::NORMAL) { __builtin_trap() /* STUB: not implemented */; }

AsyncTimeout::AsyncTimeout(EventBase* eventBase)
    : AsyncTimeout(eventBase, TimeoutManager::InternalEnum::NORMAL) { __builtin_trap() /* STUB: not implemented */; }

AsyncTimeout::AsyncTimeout(EventBase* eventBase, InternalEnum internal)
    : AsyncTimeout(static_cast<TimeoutManager*>(eventBase), internal) { __builtin_trap() /* STUB: not implemented */; }

AsyncTimeout::AsyncTimeout()
    : AsyncTimeout(static_cast<TimeoutManager*>(nullptr)) { __builtin_trap() /* STUB: not implemented */; }

AsyncTimeout::~AsyncTimeout() { __builtin_trap() /* STUB: not implemented */; }

bool AsyncTimeout::scheduleTimeout(
    TimeoutManager::timeout_type timeout,
    std::shared_ptr<RequestContext>&& rctx) { __builtin_trap() /* STUB: not implemented */; }

bool AsyncTimeout::scheduleTimeoutHighRes(
    TimeoutManager::timeout_type_high_res timeout,
    std::shared_ptr<RequestContext>&& rctx) { __builtin_trap() /* STUB: not implemented */; }

bool AsyncTimeout::scheduleTimeout(
    uint32_t milliseconds, std::shared_ptr<RequestContext>&& rctx) { __builtin_trap() /* STUB: not implemented */; }

void AsyncTimeout::cancelTimeout() { __builtin_trap() /* STUB: not implemented */; }

bool AsyncTimeout::isScheduled() const { __builtin_trap() /* STUB: not implemented */; }

void AsyncTimeout::attachTimeoutManager(
    TimeoutManager* timeoutManager, InternalEnum internal) { __builtin_trap() /* STUB: not implemented */; }

void AsyncTimeout::attachEventBase(
    EventBase* eventBase, InternalEnum internal) { __builtin_trap() /* STUB: not implemented */; }

void AsyncTimeout::detachTimeoutManager() { __builtin_trap() /* STUB: not implemented */; }

void AsyncTimeout::detachEventBase() { __builtin_trap() /* STUB: not implemented */; }

void AsyncTimeout::libeventCallback(libevent_fd_t fd, short events, void* arg) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
