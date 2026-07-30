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

#include <folly/io/async/VirtualEventBase.h>

namespace folly {

VirtualEventBase::VirtualEventBase(EventBase& evb)
    : evb_(getKeepAliveToken(evb)) { __builtin_trap() /* STUB: not implemented */; }

std::future<void> VirtualEventBase::destroy() { __builtin_trap() /* STUB: not implemented */; }

void VirtualEventBase::destroyImpl() noexcept { __builtin_trap() /* STUB: not implemented */; }

VirtualEventBase::~VirtualEventBase() { __builtin_trap() /* STUB: not implemented */; }

void VirtualEventBase::runOnDestruction(
    EventBase::OnDestructionCallback& callback) { __builtin_trap() /* STUB: not implemented */; }

void VirtualEventBase::runOnDestruction(Func f) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
