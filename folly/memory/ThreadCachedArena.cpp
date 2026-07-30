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

#include <folly/memory/ThreadCachedArena.h>

#include <memory>

namespace folly {

ThreadCachedArena::ThreadCachedArena(size_t minBlockSize, size_t maxAlign)
    : minBlockSize_(minBlockSize),
      maxAlign_(maxAlign),
      zombies_(std::in_place, minBlockSize, SysArena::kNoSizeLimit, maxAlign) { __builtin_trap() /* STUB: not implemented */; }

SysArena* ThreadCachedArena::allocateThreadLocalArena() { __builtin_trap() /* STUB: not implemented */; }

void ThreadCachedArena::zombify(SysArena&& arena) { __builtin_trap() /* STUB: not implemented */; }

size_t ThreadCachedArena::totalSize() const { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
