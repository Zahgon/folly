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

#include <folly/io/async/AsyncSignalHandler.h>

#include <folly/Conv.h>
#include <folly/io/async/EventBase.h>

using std::make_pair;
using std::pair;
using std::string;

namespace folly {

AsyncSignalHandler::AsyncSignalHandler(EventBase* eventBase)
    : eventBase_(eventBase) { __builtin_trap() /* STUB: not implemented */; }

AsyncSignalHandler::~AsyncSignalHandler() { __builtin_trap() /* STUB: not implemented */; }

void AsyncSignalHandler::attachEventBase(EventBase* eventBase) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSignalHandler::detachEventBase() { __builtin_trap() /* STUB: not implemented */; }

void AsyncSignalHandler::registerSignalHandler(int signum) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSignalHandler::unregisterSignalHandler(int signum) { __builtin_trap() /* STUB: not implemented */; }

void AsyncSignalHandler::libeventCallback(
    libevent_fd_t signum, short /* events */, void* arg) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
