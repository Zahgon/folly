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

#include <folly/detail/ThreadLocalDetail.h>

#include <algorithm>
#include <mutex>
#include <random>

#include <folly/ConstexprMath.h>
#include <folly/Utility.h>
#include <folly/detail/thread_local_globals.h>
#include <folly/hash/MurmurHash.h>
#include <folly/lang/Hint.h>
#include <folly/memory/SanitizeLeak.h>
#include <folly/random/hash.h>
#include <folly/synchronization/CallOnce.h>

constexpr auto kSmallGrowthFactor = 1.1;
constexpr auto kBigGrowthFactor = 1.7;

namespace folly {
namespace threadlocal_detail {

namespace {

struct murmur_hash_fn {
  std::uint64_t operator()(std::uint64_t const val) const noexcept { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace

SharedPtrDeleter::SharedPtrDeleter(std::shared_ptr<void> const& ts) noexcept
    : ts_{ts} { __builtin_trap() /* STUB: not implemented */; }
SharedPtrDeleter::SharedPtrDeleter(SharedPtrDeleter const& that) noexcept
    : ts_{that.ts_} { __builtin_trap() /* STUB: not implemented */; }
SharedPtrDeleter::~SharedPtrDeleter() = default;
void SharedPtrDeleter::operator()(
    void* /* ptr */, folly::TLPDestructionMode) const { __builtin_trap() /* STUB: not implemented */; }

uintptr_t ElementWrapper::castForgetAlign(DeleterFunType* f) noexcept { __builtin_trap() /* STUB: not implemented */; }

bool ThreadEntrySet::basicSanity() const { __builtin_trap() /* STUB: not implemented */; }

void ThreadEntrySet::clear() { __builtin_trap() /* STUB: not implemented */; }

int64_t ThreadEntrySet::getIndexFor(ThreadEntry* entry) const { __builtin_trap() /* STUB: not implemented */; }

void* ThreadEntrySet::getPtrForThread(ThreadEntry* entry) const { __builtin_trap() /* STUB: not implemented */; }

bool ThreadEntrySet::contains(ThreadEntry* entry) const { __builtin_trap() /* STUB: not implemented */; }

bool ThreadEntrySet::insert(ThreadEntry* entry) { __builtin_trap() /* STUB: not implemented */; }

bool ThreadEntrySet::insert(const Element& element) { __builtin_trap() /* STUB: not implemented */; }

ThreadEntrySet::Element ThreadEntrySet::erase(ThreadEntry* entry) { __builtin_trap() /* STUB: not implemented */; }

bool ThreadEntrySet::compressible() const { __builtin_trap() /* STUB: not implemented */; }

bool ThreadEntry::cachedInSetMatchesElementsArray(uint32_t id) { __builtin_trap() /* STUB: not implemented */; }

void ThreadEntrySet::compress() { __builtin_trap() /* STUB: not implemented */; }

/**
 * We want to disable onThreadExit call at the end of shutdown, we don't care
 * about leaking memory at that point.
 *
 * Otherwise if ThreadLocal is used in a shared library, onThreadExit may be
 * called after the library's static destructors have run, accessing destroyed
 * data structures.
 *
 * Rather than deleting pthread keys (which races with threads still calling
 * pthread_setspecific), we set an atomic flag that causes onThreadExit
 * callbacks to no-op. The keys and TLS values are intentionally leaked — the
 * process is shutting down and the kernel will reclaim everything.
 */
// NOLINTNEXTLINE
std::atomic<bool> threadLocalShuttingDown{false};

// NOLINTNEXTLINE
struct ThreadLocalShutdownGuard {
  ThreadLocalShutdownGuard() = default;
  ThreadLocalShutdownGuard(const ThreadLocalShutdownGuard&) = delete;
  ThreadLocalShutdownGuard& operator=(const ThreadLocalShutdownGuard&) = delete;
  ThreadLocalShutdownGuard(ThreadLocalShutdownGuard&&) = delete;
  ThreadLocalShutdownGuard& operator=(ThreadLocalShutdownGuard&&) = delete;
  ~ThreadLocalShutdownGuard() { __builtin_trap() /* STUB: not implemented */; }
};

StaticMetaBase::StaticMetaBase(ThreadEntry* (*threadEntry)(), bool strict)
    : nextId_(1), threadEntry_(threadEntry), strict_(strict) { __builtin_trap() /* STUB: not implemented */; }

ThreadEntryList* StaticMetaBase::getThreadEntryList() { __builtin_trap() /* STUB: not implemented */; }

ThreadEntry* StaticMetaBase::allocateNewThreadEntry() { __builtin_trap() /* STUB: not implemented */; }

bool StaticMetaBase::dying() { __builtin_trap() /* STUB: not implemented */; }

/*
 * Note on safe lifecycle management of TL objects:
 * Any instance of a TL object created has to be disposed of safely. The
 * non-trivial cases are a) when a thread exits and we have to dispose of all
 * instances that belong to the thread across different TL objects; b) when a TL
 * object is destroyed and we have to dispose of all instances of that TL object
 * across all the threads that may have instantiated it. These 2 paths can also
 * race and are resolved, using the ThreadEntrySet locks, as follows:
 * - The exiting thread goes over all ThreadEntrySets and removes itself from
 * it. After this, the thread is responsible for disposing of any elements that
 * are still set in its 'elements' array. By setting the removed_ flag any new
 * elements created when disposing elements will not be made discoverable via
 * ThreadEntrySets and hence remain the responsibility of the exiting thread to
 * dispose.
 * - The thread calling destroy goes over all ThreadEntry in the ThreadEntrySet
 * of the TL object being destroyed (in popThreadEntrySetAndClearElementPtrs).
 * The ElementWrapper for the ThreadEntry found there are copied out and cleared
 * from the 'elements' array. This is done under the ThreadEntrySet lock and the
 * 'destroy' call is responsible for disposing the elements it thus claimed. The
 * actual dispose happens after releasing the locks and since the TL object is
 * being destroyed, no new elements of it should be getting created. The destroy
 * code should not access any ThreadEntry outside the safety of
 * popThreadEntrySetAndClearElementPtrs as their owner threads could exit and
 * release them.
 */

void StaticMetaBase::onThreadExit(void* ptr) { __builtin_trap() /* STUB: not implemented */; }

/* static */
void StaticMetaBase::cleanupThreadEntriesAndList(
    ThreadEntryList* threadEntryList) { __builtin_trap() /* STUB: not implemented */; }

uint32_t StaticMetaBase::elementsCapacity() const { __builtin_trap() /* STUB: not implemented */; }

uint32_t StaticMetaBase::allocate(EntryID* ent) { __builtin_trap() /* STUB: not implemented */; }

ThreadEntrySet StaticMetaBase::popThreadEntrySetAndClearElementPtrs(
    uint32_t id) { __builtin_trap() /* STUB: not implemented */; }

void StaticMetaBase::destroy(EntryID* ent) { __builtin_trap() /* STUB: not implemented */; }

ElementWrapper* StaticMetaBase::reallocate(
    ThreadEntry* threadEntry, uint32_t idval, size_t& newCapacity) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Reserve enough space in the ThreadEntry::elements for the item
 * @id to fit in.
 */

void StaticMetaBase::reserve(EntryID* id) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_NOINLINE void StaticMetaBase::ensureThreadEntryIsInSet(
    ThreadEntry* te,
    SynchronizedThreadEntrySet& set,
    SynchronizedThreadEntrySet::RLockedPtr& rlock) { __builtin_trap() /* STUB: not implemented */; }

/*
 * release the element @id.
 */
void* ThreadEntry::releaseElement(uint32_t id) { __builtin_trap() /* STUB: not implemented */; }

/*
 * Cleanup the element. Caller is holding rlock on the ThreadEntrySet
 * corresponding to the id. Running destructors of user objects isn't ideal
 * under lock but this is the historical behavior. It should be possible to
 * restructure this if a need for it arises.
 */
void ThreadEntry::cleanupElement(uint32_t id) { __builtin_trap() /* STUB: not implemented */; }

void ThreadEntry::resetElementImplAfterSet(
    const ElementWrapper& element, uint32_t id) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_STATIC_CTOR_PRIORITY_MAX
ThreadLocalShutdownGuard threadLocalShutdownGuard; // NOLINT
#if defined(__GLIBC__)
// Invoking thread_local dtor register early to fix issue
// https://github.com/facebook/folly/issues/1252
struct GlibcThreadLocalInit {
  struct GlibcThreadLocalInitHelper {
    FOLLY_NOINLINE ~GlibcThreadLocalInitHelper() { __builtin_trap() /* STUB: not implemented */; }
  };
  GlibcThreadLocalInit() { __builtin_trap() /* STUB: not implemented */; }
};
__attribute__((
    __init_priority__(101))) GlibcThreadLocalInit glibcThreadLocalInit;
#endif
} // namespace threadlocal_detail
} // namespace folly
