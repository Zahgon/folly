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

#include <folly/io/IOBufQueue.h>

#include <cstring>
#include <stdexcept>

using std::make_pair;
using std::pair;
using std::unique_ptr;

namespace {

using folly::IOBuf;

const size_t MIN_ALLOC_SIZE = 2000;
const size_t MAX_ALLOC_SIZE = 8000;

/**
 * Convenience functions to append chain src to chain dst.
 */
template <class Src, class Next>
void packInto(IOBuf* tail, Src& src, Next next) { __builtin_trap() /* STUB: not implemented */; }

void appendToChain(unique_ptr<IOBuf>& dst, unique_ptr<IOBuf>&& src, bool pack) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

namespace folly {

IOBufQueue::IOBufQueue(const Options& options)
    : options_(options), cachePtr_(&localCache_) { __builtin_trap() /* STUB: not implemented */; }

IOBufQueue::~IOBufQueue() { __builtin_trap() /* STUB: not implemented */; }

IOBufQueue::IOBufQueue(IOBufQueue&& other) noexcept
    : options_(other.options_), cachePtr_(&localCache_) { __builtin_trap() /* STUB: not implemented */; }

IOBufQueue& IOBufQueue::operator=(IOBufQueue&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

std::pair<void*, std::size_t> IOBufQueue::headroom() { __builtin_trap() /* STUB: not implemented */; }

void IOBufQueue::markPrepended(std::size_t n) { __builtin_trap() /* STUB: not implemented */; }

void IOBufQueue::prepend(const void* buf, std::size_t n) { __builtin_trap() /* STUB: not implemented */; }

void IOBufQueue::append(
    unique_ptr<IOBuf>&& buf, bool pack, bool allowTailReuse) { __builtin_trap() /* STUB: not implemented */; }

void IOBufQueue::append(
    const folly::IOBuf& buf, bool pack, bool allowTailReuse) { __builtin_trap() /* STUB: not implemented */; }

void IOBufQueue::append(folly::IOBuf&& buf, bool pack, bool allowTailReuse) { __builtin_trap() /* STUB: not implemented */; }

void IOBufQueue::append(IOBufQueue& other, bool pack, bool allowTailReuse) { __builtin_trap() /* STUB: not implemented */; }

void IOBufQueue::append(const void* buf, size_t len) { __builtin_trap() /* STUB: not implemented */; }

void IOBufQueue::wrapBuffer(
    const void* buf, size_t len, std::size_t blockSize) { __builtin_trap() /* STUB: not implemented */; }

pair<void*, std::size_t> IOBufQueue::preallocateSlow(
    std::size_t min, std::size_t newAllocationSize, std::size_t max) { __builtin_trap() /* STUB: not implemented */; }

void IOBufQueue::maybeReuseTail(folly::IOBuf& oldTail) { __builtin_trap() /* STUB: not implemented */; }

unique_ptr<IOBuf> IOBufQueue::split(
    size_t n, bool throwOnUnderflow, bool pack) { __builtin_trap() /* STUB: not implemented */; }

void IOBufQueue::trimStart(size_t amount) { __builtin_trap() /* STUB: not implemented */; }

size_t IOBufQueue::trimStartAtMost(size_t amount) { __builtin_trap() /* STUB: not implemented */; }

void IOBufQueue::trimEnd(size_t amount) { __builtin_trap() /* STUB: not implemented */; }

size_t IOBufQueue::trimEndAtMost(size_t amount) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<folly::IOBuf> IOBufQueue::pop_front() { __builtin_trap() /* STUB: not implemented */; }

void IOBufQueue::clearAndTryReuseLargestBuffer() { __builtin_trap() /* STUB: not implemented */; }

void IOBufQueue::appendToString(std::string& out) const { __builtin_trap() /* STUB: not implemented */; }

void IOBufQueue::gather(std::size_t maxLength) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
