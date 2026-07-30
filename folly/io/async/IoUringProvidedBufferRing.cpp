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

#include <folly/io/async/IoUringProvidedBufferRing.h>

#include <folly/Conv.h>
#include <folly/String.h>
#include <folly/lang/Align.h>
#include <folly/portability/SysMman.h>

#if FOLLY_HAS_LIBURING

namespace {
constexpr uint32_t kMinBufferSize = 32;
constexpr uint32_t kHugePageSizeBytes = 1024 * 1024 * 2;
constexpr uint32_t kBufferAlignBytes = 32;
constexpr uint32_t kMaxRingRefillEntries = 32768;
} // namespace

namespace folly {

void IoUringProvidedBufferRing::checkInvariants() { __builtin_trap() /* STUB: not implemented */; }

IoUringProvidedBufferRing::UniquePtr IoUringProvidedBufferRing::create(
    io_uring* ioRingPtr, Options options) { __builtin_trap() /* STUB: not implemented */; }

void IoUringProvidedBufferRing::mapMemory() { __builtin_trap() /* STUB: not implemented */; }

IoUringProvidedBufferRing::IoUringProvidedBufferRing(
    io_uring* ioRingPtr, Options options)
    : bufferStates_(),
      sizePerBuffer_(std::max(options.bufferSize, kMinBufferSize)),
      ringBufferCount_(options.bufferCount),
      useIncremental_(options.useIncrementalBuffers),
      ringIoPtr(ioRingPtr),
      gid_(options.gid) { __builtin_trap() /* STUB: not implemented */; }

void IoUringProvidedBufferRing::enobuf() noexcept { __builtin_trap() /* STUB: not implemented */; }

uint32_t IoUringProvidedBufferRing::getAndResetEnobufCount() noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringProvidedBufferRing::destroy() noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringProvidedBufferRing::returnBuffer(uint16_t i) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringProvidedBufferRing::bufFreeFn(
    void* /* buf */, void* userData) noexcept { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> IoUringProvidedBufferRing::getIoBufSingle(
    uint16_t i, size_t length, bool hasMore) noexcept { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> IoUringProvidedBufferRing::getIoBuf(
    uint16_t startBufId, size_t totalLength, bool hasMore) noexcept { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> IoUringProvidedBufferRing::getIoBuf(
    const struct io_uring_cqe* cqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringProvidedBufferRing::initialRegister() { __builtin_trap() /* STUB: not implemented */; }

void IoUringProvidedBufferRing::delayedDestroy(uint32_t refs) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringProvidedBufferRing::incBufferState(
    uint16_t bufId, bool hasMore, size_t bytesConsumed) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringProvidedBufferRing::decBufferState(uint16_t bufId) noexcept { __builtin_trap() /* STUB: not implemented */; }

int IoUringProvidedBufferRing::getUtilPct() const noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly

#endif
