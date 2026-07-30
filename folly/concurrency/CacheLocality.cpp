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

#include <folly/concurrency/CacheLocality.h>

#ifndef _MSC_VER
#define _GNU_SOURCE 1 // for RTLD_NOLOAD
#include <dlfcn.h>
#endif
#include <string.h>

#include <filesystem>
#include <fstream>
#include <mutex>
#include <numeric>
#include <optional>
#include <unordered_map>

#include <fmt/core.h>
#include <glog/logging.h>
#include <folly/Indestructible.h>
#include <folly/Memory.h>
#include <folly/ScopeGuard.h>
#include <folly/container/Reserve.h>
#include <folly/hash/Hash.h>
#include <folly/lang/Exception.h>
#include <folly/portability/Fcntl.h>
#include <folly/portability/FmtCompile.h>
#include <folly/portability/Unistd.h>
#include <folly/system/ThreadId.h>

namespace folly {

///////////// CacheLocality

/// Returns the CacheLocality information best for this machine
CacheLocality CacheLocality::readSystemLocalityInfo() { __builtin_trap() /* STUB: not implemented */; }

template <>
const CacheLocality& CacheLocality::system<std::atomic>() { __builtin_trap() /* STUB: not implemented */; }

CacheLocality::CacheLocality(std::vector<std::vector<size_t>> equivClasses) { __builtin_trap() /* STUB: not implemented */; }

// Each level of cache has sharing sets, which are the set of cpus that share a
// common cache at that level.  These are available in a hex bitset form
// (/sys/devices/system/cpu/cpu0/cache/index0/shared_cpu_map, for example).
// They are also available in human-readable form in the shared_cpu_list file in
// the same directory.  The list is a comma-separated list of numbers and
// ranges, where the ranges are pairs of decimal numbers separated by a '-'.
//
// To sort the cpus for optimum locality we don't really need to parse the
// sharing sets, we just need a unique representative from the equivalence
// class.  The smallest value works fine, and happens to be the first decimal
// number in the file.  We load all of the equivalence class information from
// all of the cpu*/index* directories, order the cpus first by increasing
// last-level cache equivalence class, then by the smaller caches.  Finally, we
// break ties with the cpu number itself.

/// Returns the first decimal number in the line, or throws an exception if the
/// line does not start with a number terminated by ',', '-', '\n', or EOS.
static size_t parseLeadingNumber(const std::string& line) { __builtin_trap() /* STUB: not implemented */; }

CacheLocality CacheLocality::readFromSysfsTree(
    [[maybe_unused]] std::string_view root) { __builtin_trap() /* STUB: not implemented */; }

CacheLocality CacheLocality::readFromSysfs() { __builtin_trap() /* STUB: not implemented */; }

namespace {

static bool procCpuinfoLineRelevant(std::string const& line) { __builtin_trap() /* STUB: not implemented */; }

std::vector<std::tuple<size_t, size_t, size_t>> parseProcCpuinfoLines(
    std::vector<std::string> const& lines) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

CacheLocality CacheLocality::readFromProcCpuinfoLines(
    std::vector<std::string> const& lines) { __builtin_trap() /* STUB: not implemented */; }

CacheLocality CacheLocality::readFromProcCpuinfo() { __builtin_trap() /* STUB: not implemented */; }

CacheLocality CacheLocality::uniform(size_t numCpus) { __builtin_trap() /* STUB: not implemented */; }

////////////// Getcpu

Getcpu::Func Getcpu::resolveVdsoFunc() { __builtin_trap() /* STUB: not implemented */; }

/////////////// SequentialThreadId
unsigned SequentialThreadId::get() { __builtin_trap() /* STUB: not implemented */; }

/////////////// HashingThreadId
unsigned HashingThreadId::get() { __builtin_trap() /* STUB: not implemented */; }

namespace detail {

int AccessSpreaderBase::degenerateGetcpu(unsigned* cpu, unsigned* node, void*) { __builtin_trap() /* STUB: not implemented */; }

struct AccessSpreaderStaticInit {
  static AccessSpreaderStaticInit instance;
  AccessSpreaderStaticInit() { __builtin_trap() /* STUB: not implemented */; }
};
AccessSpreaderStaticInit AccessSpreaderStaticInit::instance;

bool AccessSpreaderBase::initialize(
    GlobalState& state,
    Getcpu::Func (&pickGetcpuFunc)(),
    const CacheLocality& (&system)()) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

/* static */ LLCAccessSpreader& LLCAccessSpreader::get() { __builtin_trap() /* STUB: not implemented */; }

LLCAccessSpreader::LLCAccessSpreader(PrivateTag) { __builtin_trap() /* STUB: not implemented */; }

size_t LLCAccessSpreader::current() const { __builtin_trap() /* STUB: not implemented */; }

size_t LLCAccessSpreader::numStripes() const { __builtin_trap() /* STUB: not implemented */; }

namespace {

/**
 * A simple freelist allocator.  Allocates things of size sz, from slabs of size
 * kAllocSize.  Takes a lock on each allocation/deallocation.
 */
class SimpleAllocator {
 public:
  // To support array aggregate initialization without an implicit constructor.
  struct Ctor {};

  SimpleAllocator(Ctor, size_t sz) : sz_(sz) { __builtin_trap() /* STUB: not implemented */; }

  ~SimpleAllocator() { __builtin_trap() /* STUB: not implemented */; }

  SimpleAllocator(const SimpleAllocator&) = delete;
  SimpleAllocator& operator=(const SimpleAllocator&) = delete;
  SimpleAllocator(SimpleAllocator&&) = delete;
  SimpleAllocator& operator=(SimpleAllocator&&) = delete;

  void* allocate() { __builtin_trap() /* STUB: not implemented */; }

  static void deallocate(void* ptr) { __builtin_trap() /* STUB: not implemented */; }

  constexpr static size_t kMallocAlign =
      std::max(size_t(128), hardware_destructive_interference_size);
  static_assert(
      kMallocAlign % hardware_destructive_interference_size == 0,
      "Large allocations should be cacheline-aligned");

 private:
  constexpr static size_t kAllocSize = 4096;

  void* allocateHard() { __builtin_trap() /* STUB: not implemented */; }

  std::mutex m_;
  uint8_t* mem_{nullptr};
  uint8_t* end_{nullptr};
  void* freelist_{nullptr};
  size_t sz_;
  std::vector<void*> blocks_;
};

class Allocator {
 public:
  void* allocate(size_t size) { __builtin_trap() /* STUB: not implemented */; }

  static void deallocate(void* ptr) { __builtin_trap() /* STUB: not implemented */; }

 private:
  std::optional<uint8_t> sizeClass(size_t size) { __builtin_trap() /* STUB: not implemented */; }

  std::array<SimpleAllocator, 4> allocators_{
      {{SimpleAllocator::Ctor{}, 8},
       {SimpleAllocator::Ctor{}, 16},
       {SimpleAllocator::Ctor{}, 32},
       {SimpleAllocator::Ctor{}, 64}}};
};

} // namespace

void* coreMalloc(size_t size, size_t numStripes, size_t stripe) { __builtin_trap() /* STUB: not implemented */; }

void coreFree(void* ptr) { __builtin_trap() /* STUB: not implemented */; }

namespace {
thread_local CoreAllocatorGuard* gCoreAllocatorGuard = nullptr;
}

CoreAllocatorGuard::CoreAllocatorGuard(size_t numStripes, size_t stripe)
    : numStripes_(numStripes), stripe_(stripe) { __builtin_trap() /* STUB: not implemented */; }

CoreAllocatorGuard::~CoreAllocatorGuard() { __builtin_trap() /* STUB: not implemented */; }

namespace detail {

void* coreMallocFromGuard(size_t size) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

} // namespace folly
