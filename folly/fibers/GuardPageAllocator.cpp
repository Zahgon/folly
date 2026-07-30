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

#include <folly/fibers/GuardPageAllocator.h>

#ifndef _WIN32
#include <dlfcn.h>
#endif

#include <csignal>
#include <iostream>
#include <mutex>

#include <glog/logging.h>

#include <folly/Singleton.h>
#include <folly/SpinLock.h>
#include <folly/Synchronized.h>
#include <folly/portability/SysMman.h>
#include <folly/portability/Unistd.h>

namespace folly {
namespace fibers {

/**
 * Each stack with a guard page creates two memory mappings.
 * Since this is a limited resource, we don't want to create too many of these.
 *
 * The upper bound on total number of mappings created
 * is kNumGuarded * kMaxInUse.
 */

/**
 * Number of guarded stacks per allocator instance
 */
constexpr size_t kNumGuarded = 100;

/**
 * Maximum number of allocator instances with guarded stacks enabled
 */
constexpr size_t kMaxInUse = 100;

/**
 * A cache for kNumGuarded stacks of a given size
 *
 * Thread safe.
 */
class StackCache {
 public:
  explicit StackCache(size_t stackSize, size_t guardPagesPerStack)
      : allocSize_(allocSize(stackSize, guardPagesPerStack)),
        guardPagesPerStack_(guardPagesPerStack) { __builtin_trap() /* STUB: not implemented */; }

  unsigned char* borrow(size_t size) { __builtin_trap() /* STUB: not implemented */; }

  bool giveBack(unsigned char* limit, size_t size) { __builtin_trap() /* STUB: not implemented */; }

  ~StackCache() { __builtin_trap() /* STUB: not implemented */; }

  static bool isProtected(intptr_t addr) { __builtin_trap() /* STUB: not implemented */; }

 private:
  folly::SpinLock lock_;
  unsigned char* storage_{nullptr};
  const size_t allocSize_{0};
  const size_t guardPagesPerStack_{0};

  /**
   * LIFO free list. Each pair contains stack pointer and protected flag.
   */
  std::vector<std::pair<unsigned char*, bool>> freeList_;

  static size_t pagesize() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Returns a multiple of pagesize() enough to store size + a few guard pages
   */
  static size_t allocSize(size_t size, size_t guardPages) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * For each [b, e) range in this set, the bytes in the range were mprotected.
   */
  static folly::Synchronized<std::unordered_set<std::pair<intptr_t, intptr_t>>>&
  protectedRanges() { __builtin_trap() /* STUB: not implemented */; }
};

#ifndef _WIN32

namespace {

struct sigaction oldSigsegvAction;

FOLLY_NOINLINE void FOLLY_FIBERS_STACK_OVERFLOW_DETECTED(
    int signum, siginfo_t* info, void* ucontext) {
  std::cerr << "folly::fibers Fiber stack overflow detected." << std::endl;
  // Let the old signal handler handle the signal, but make this function name
  // present in the stack trace.
  if (oldSigsegvAction.sa_flags & SA_SIGINFO) {
    oldSigsegvAction.sa_sigaction(signum, info, ucontext);
  } else {
    oldSigsegvAction.sa_handler(signum);
  }
  // Prevent tail call optimization.
  std::cerr << "";
}

void sigsegvSignalHandler(int signum, siginfo_t* info, void* ucontext) { __builtin_trap() /* STUB: not implemented */; }

bool isInJVM() { __builtin_trap() /* STUB: not implemented */; }

void maybeInstallGuardPageSignalHandler() { __builtin_trap() /* STUB: not implemented */; }
} // namespace

void installGuardPageSignalHandler() { __builtin_trap() /* STUB: not implemented */; }

#endif // _WIN32

/*
 * RAII Wrapper around a StackCache that calls
 * CacheManager::giveBack() on destruction.
 */
class StackCacheEntry {
 public:
  explicit StackCacheEntry(size_t stackSize, size_t guardPagesPerStack)
      : stackCache_(
            std::make_unique<StackCache>(stackSize, guardPagesPerStack)) { __builtin_trap() /* STUB: not implemented */; }

  StackCache& cache() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  ~StackCacheEntry();

 private:
  std::unique_ptr<StackCache> stackCache_;
};

class CacheManager {
 public:
  static CacheManager& instance() { __builtin_trap() /* STUB: not implemented */; }

  std::unique_ptr<StackCacheEntry> getStackCache(
      size_t stackSize, size_t guardPagesPerStack) { __builtin_trap() /* STUB: not implemented */; }

 private:
  std::atomic<size_t> inUse_{0};

  friend class StackCacheEntry;

  void giveBack(std::unique_ptr<StackCache> /* stackCache_ */) { __builtin_trap() /* STUB: not implemented */; }
};

StackCacheEntry::~StackCacheEntry() { __builtin_trap() /* STUB: not implemented */; }

GuardPageAllocator::GuardPageAllocator(size_t guardPagesPerStack)
    : guardPagesPerStack_(guardPagesPerStack) { __builtin_trap() /* STUB: not implemented */; }

GuardPageAllocator::~GuardPageAllocator() = default;

unsigned char* GuardPageAllocator::allocate(size_t size) { __builtin_trap() /* STUB: not implemented */; }

void GuardPageAllocator::deallocate(unsigned char* limit, size_t size) { __builtin_trap() /* STUB: not implemented */; }
} // namespace fibers
} // namespace folly
