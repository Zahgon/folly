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

#include <folly/debugging/symbolizer/Symbolizer.h>

#include <cstdlib>

#include <folly/FileUtil.h>
#include <folly/Memory.h>
#include <folly/ScopeGuard.h>
#include <folly/Synchronized.h>
#include <folly/container/EvictingCacheMap.h>
#include <folly/debugging/symbolizer/Dwarf.h>
#include <folly/debugging/symbolizer/Elf.h>
#include <folly/debugging/symbolizer/ElfCache.h>
#include <folly/debugging/symbolizer/detail/Debug.h>
#include <folly/lang/SafeAssert.h>
#include <folly/lang/ToAscii.h>
#include <folly/memory/SanitizeAddress.h>
#include <folly/portability/Config.h>
#include <folly/portability/SysMman.h>
#include <folly/portability/Unistd.h>
#include <folly/small_vector.h>
#include <folly/tracing/AsyncStack.h>

#if FOLLY_HAVE_SWAPCONTEXT
// folly/portability/Config.h (thus features.h) must be included
// first, and _XOPEN_SOURCE must be defined to unable the context
// functions on macOS.
#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE
#endif
#include <ucontext.h>
#endif

#if FOLLY_HAVE_BACKTRACE
#include <execinfo.h>
#endif

#ifdef __roar__
extern "C" char* __roar_api_symbolize(
    void* Address, unsigned* NumFrames, bool WithSrcLine, bool WithInline);
extern "C" int __roar_api_address_is_code(void* Address);
#endif

namespace folly {
namespace symbolizer {

namespace {
template <typename PrintFunc>
void printAsyncStackInfo(PrintFunc print) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

#if FOLLY_HAVE_ELF && FOLLY_HAVE_DWARF

namespace {

template <size_t N>
void symbolizeAndPrint(
    const std::unique_ptr<SymbolizePrinter>& printer,
    Symbolizer& symbolizer,
    FrameArray<N>& addresses,
    bool symbolize) { __builtin_trap() /* STUB: not implemented */; }

ElfCache* defaultElfCache() { __builtin_trap() /* STUB: not implemented */; }

#ifdef __roar__
bool setROARSymbolizedFrame(
    SymbolizedFrame& frame,
    uintptr_t address,
    LocationInfoMode mode,
    folly::Range<SymbolizedFrame*> extraInlineFrames = {}) { __builtin_trap() /* STUB: not implemented */; }

#endif

void setSymbolizedFrame(
    ElfCacheBase* const elfCache,
    SymbolizedFrame& frame,
    const std::shared_ptr<ElfFile>& file,
    uintptr_t address,
    LocationInfoMode mode,
    folly::Range<SymbolizedFrame*> extraInlineFrames = {}) { __builtin_trap() /* STUB: not implemented */; }

// SymbolCache contains mapping between an address and its frames. The first
// frame is the normal function call, and the following are stacked inline
// function calls if any. Most addresses have no inlined frames, so optimize for
// the single-entry case using small_vector.
using CachedSymbolizedFrames = folly::small_vector<SymbolizedFrame, 1>;

using UnsyncSymbolCache = EvictingCacheMap<uintptr_t, CachedSymbolizedFrames>;

/**
 * @param instructionAddr The address of an instruction after it has been
 * adjusted by the linker's `l_addr`.
 * @return true if the given address is contained in an executable segment of
 * `elfFile`.
 */
bool containedInExecutableSegment(
    const ElfFile& elfFile, ElfAddr instructionAddr) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

struct Symbolizer::SymbolCache : public Synchronized<UnsyncSymbolCache> {
  using Super = Synchronized<UnsyncSymbolCache>;
  using Super::Super;
};

bool Symbolizer::isAvailable() { __builtin_trap() /* STUB: not implemented */; }

Symbolizer::Symbolizer(
    ElfCacheBase* cache,
    LocationInfoMode mode,
    size_t symbolCacheSize,
    std::string exePath)
    : cache_(cache ? cache : defaultElfCache()),
      mode_(mode),
      exePath_(std::move(exePath)) { __builtin_trap() /* STUB: not implemented */; }

// Needs complete type for SymbolCache
Symbolizer::~Symbolizer() { __builtin_trap() /* STUB: not implemented */; }

size_t Symbolizer::symbolize(
    folly::Range<const uintptr_t*> addrs,
    folly::Range<SymbolizedFrame*> frames) { __builtin_trap() /* STUB: not implemented */; }

FastStackTracePrinter::FastStackTracePrinter(
    std::unique_ptr<SymbolizePrinter> printer, size_t symbolCacheSize)
    : printer_(std::move(printer)),
      symbolizer_(defaultElfCache(), LocationInfoMode::FULL, symbolCacheSize) { __builtin_trap() /* STUB: not implemented */; }

FastStackTracePrinter::~FastStackTracePrinter() = default;

void FastStackTracePrinter::printStackTrace(bool symbolize) { __builtin_trap() /* STUB: not implemented */; }

void FastStackTracePrinter::flush() { __builtin_trap() /* STUB: not implemented */; }

TwoStepFastStackTracePrinter::TwoStepFastStackTracePrinter(
    std::unique_ptr<SymbolizePrinter> printer, size_t symbolCacheSize)
    : printer_(std::move(printer)),
      symbolizer_(defaultElfCache(), LocationInfoMode::FULL, symbolCacheSize) { __builtin_trap() /* STUB: not implemented */; }

void TwoStepFastStackTracePrinter::printStackTrace(bool symbolize) { __builtin_trap() /* STUB: not implemented */; }
#endif // FOLLY_HAVE_ELF && FOLLY_HAVE_DWARF

SafeStackTracePrinter::SafeStackTracePrinter(int fd)
    : fd_(fd),
      printer_(
          fd,
          SymbolizePrinter::COLOR_IF_TTY,
          size_t(64) << 10), // 64KiB
      addresses_(std::make_unique<FrameArray<kMaxStackTraceDepth>>()) { __builtin_trap() /* STUB: not implemented */; }

void SafeStackTracePrinter::flush() { __builtin_trap() /* STUB: not implemented */; }

void SafeStackTracePrinter::printSymbolizedStackTrace() { __builtin_trap() /* STUB: not implemented */; }

void SafeStackTracePrinter::printUnsymbolizedStackTrace() { __builtin_trap() /* STUB: not implemented */; }

void SafeStackTracePrinter::printStackTrace(bool symbolize) { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_HAVE_ELF && FOLLY_HAVE_DWARF
namespace {
constexpr size_t kMaxStackTraceDepth = 100;

template <size_t N, typename StackTraceFunc>
std::string getStackTraceStrImpl(
    StackTraceFunc func, bool showFullInfo = false, size_t skip = 0) { __builtin_trap() /* STUB: not implemented */; }
} // namespace

namespace detail {
std::string getStackTraceStr(
    const uintptr_t* addresses,
    SymbolizedFrame* frames,
    size_t frameCount,
    bool showFullInfo,
    size_t skip) { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail

std::string getStackTraceStr(bool showFullInfo, size_t skip) { __builtin_trap() /* STUB: not implemented */; }

std::string getAsyncStackTraceStr(size_t skip) { __builtin_trap() /* STUB: not implemented */; }

std::vector<std::string> getSuspendedStackTraces() { __builtin_trap() /* STUB: not implemented */; }
#endif // FOLLY_HAVE_ELF && FOLLY_HAVE_DWARF

#if FOLLY_HAVE_SWAPCONTEXT

// Stack utilities used by UnsafeSelfAllocateStackTracePrinter
namespace {
// Size of mmap-allocated stack. Not to confuse with sigaltstack.
const size_t kMmapStackSize = 1 * 1024 * 1024;

using MmapPtr = std::unique_ptr<char, void (*)(char*)>;

MmapPtr getNull() { __builtin_trap() /* STUB: not implemented */; }

// Assign a mmap-allocated stack to oucp.
// Return a non-empty smart pointer on success.
MmapPtr allocateStack(ucontext_t* oucp, size_t pageSize) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

FOLLY_PUSH_WARNING

// On Apple platforms, some ucontext methods that are used here are deprecated.
#ifdef __APPLE__
FOLLY_GNU_DISABLE_WARNING("-Wdeprecated-declarations")
#endif

void UnsafeSelfAllocateStackTracePrinter::printSymbolizedStackTrace() { __builtin_trap() /* STUB: not implemented */; }

FOLLY_POP_WARNING

#endif // FOLLY_HAVE_SWAPCONTEXT

} // namespace symbolizer
} // namespace folly
