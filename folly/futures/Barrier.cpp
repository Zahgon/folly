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

#include <folly/futures/Barrier.h>

#include <glog/logging.h>

#include <folly/ScopeGuard.h>
#include <folly/lang/New.h>

namespace folly {
namespace futures {

Barrier::Barrier(uint32_t n)
    : size_(n), controlBlock_(allocateControlBlock()) { __builtin_trap() /* STUB: not implemented */; }

Barrier::~Barrier() { __builtin_trap() /* STUB: not implemented */; }

auto Barrier::allocateControlBlock() -> ControlBlock* { __builtin_trap() /* STUB: not implemented */; }

void Barrier::freeControlBlock(ControlBlock* block) { __builtin_trap() /* STUB: not implemented */; }

folly::Future<bool> Barrier::wait() { __builtin_trap() /* STUB: not implemented */; }

} // namespace futures
} // namespace folly
