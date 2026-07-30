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

#include <folly/fibers/Fiber.h>

#include <algorithm>
#include <cstring>

#include <glog/logging.h>

#include <folly/Likely.h>
#include <folly/fibers/FiberManagerInternal.h>
#include <folly/portability/SysSyscall.h>
#include <folly/portability/Unistd.h>

namespace folly {
namespace fibers {

namespace {
const uint64_t kMagic8Bytes = 0xfaceb00cfaceb00c;

/* Size of the region from p + nBytes down to the last non-magic value */
size_t nonMagicInBytes(unsigned char* stackLimit, size_t stackSize) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

void Fiber::resume() { __builtin_trap() /* STUB: not implemented */; }

Fiber::Fiber(FiberManager& fiberManager)
    : fiberManager_(fiberManager),
      fiberStackSize_(fiberManager_.options_.stackSize),
      fiberStackHighWatermark_(0),
      fiberStackLimit_(fiberManager_.stackAllocator_.allocate(fiberStackSize_)),
      fiberImpl_([this] { fiberFunc(); }, fiberStackLimit_, fiberStackSize_) { __builtin_trap() /* STUB: not implemented */; }

void Fiber::init(bool recordStackUsed) { __builtin_trap() /* STUB: not implemented */; }

Fiber::~Fiber() { __builtin_trap() /* STUB: not implemented */; }

void Fiber::recordStackPosition() { __builtin_trap() /* STUB: not implemented */; }

[[noreturn]] void Fiber::fiberFunc() { __builtin_trap() /* STUB: not implemented */; }

void Fiber::preempt(State state) { __builtin_trap() /* STUB: not implemented */; }

folly::Optional<std::chrono::nanoseconds> Fiber::getRunningTime() const { __builtin_trap() /* STUB: not implemented */; }

Fiber::LocalData::~LocalData() { __builtin_trap() /* STUB: not implemented */; }

Fiber::LocalData::LocalData(const LocalData& other) : data_(nullptr) { __builtin_trap() /* STUB: not implemented */; }

Fiber::LocalData& Fiber::LocalData::operator=(const LocalData& other) { __builtin_trap() /* STUB: not implemented */; }

void Fiber::LocalData::reset() { __builtin_trap() /* STUB: not implemented */; }

} // namespace fibers
} // namespace folly
