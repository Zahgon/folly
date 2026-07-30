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

#include <folly/io/async/EventHandler.h>

#include <cassert>

#include <folly/String.h>
#include <folly/io/async/EventBase.h>

namespace folly {

EventHandler::EventHandler(EventBase* eventBase, NetworkSocket fd) { __builtin_trap() /* STUB: not implemented */; }

EventHandler::~EventHandler() { __builtin_trap() /* STUB: not implemented */; }

bool EventHandler::registerImpl(uint16_t events, bool internal) { __builtin_trap() /* STUB: not implemented */; }

void EventHandler::unregisterHandler() { __builtin_trap() /* STUB: not implemented */; }

void EventHandler::attachEventBase(EventBase* eventBase) { __builtin_trap() /* STUB: not implemented */; }

void EventHandler::detachEventBase() { __builtin_trap() /* STUB: not implemented */; }

void EventHandler::changeHandlerFD(NetworkSocket fd) { __builtin_trap() /* STUB: not implemented */; }

void EventHandler::initHandler(EventBase* eventBase, NetworkSocket fd) { __builtin_trap() /* STUB: not implemented */; }

void EventHandler::ensureNotRegistered(const char* fn) { __builtin_trap() /* STUB: not implemented */; }

void EventHandler::libeventCallback(libevent_fd_t fd, short events, void* arg) { __builtin_trap() /* STUB: not implemented */; }

void EventHandler::setEventBase(EventBase* eventBase) { __builtin_trap() /* STUB: not implemented */; }

bool EventHandler::isPending() const { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
