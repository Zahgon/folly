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

#include <folly/io/async/EventBaseBackendBase.h>

#include <folly/io/async/EventBase.h>

namespace folly {
void EventBaseEvent::eb_ev_base(EventBase* evb) { __builtin_trap() /* STUB: not implemented */; }

int EventBaseEvent::eb_event_base_set(EventBase* evb) { __builtin_trap() /* STUB: not implemented */; }

int EventBaseEvent::eb_event_add(const struct timeval* timeout) { __builtin_trap() /* STUB: not implemented */; }

int EventBaseEvent::eb_event_del() { __builtin_trap() /* STUB: not implemented */; }

bool EventBaseEvent::eb_event_active(int res) { __builtin_trap() /* STUB: not implemented */; }

bool EventBaseEvent::setEdgeTriggered() { __builtin_trap() /* STUB: not implemented */; }

EventBaseBackendBase* EventBaseEvent::getBackend() const { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
