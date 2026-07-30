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

#ifndef __STDC_LIMIT_MACROS
#define __STDC_LIMIT_MACROS
#endif

#include <folly/io/IOBuf.h>

#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <stdexcept>
#include <type_traits>

#include <folly/Conv.h>
#include <folly/Likely.h>
#include <folly/ScopeGuard.h>
#include <folly/hash/SpookyHashV2.h>
#include <folly/io/Cursor.h>
#include <folly/lang/Align.h>
#include <folly/lang/CheckedMath.h>
#include <folly/lang/Exception.h>
#include <folly/lang/Hint.h>
#include <folly/memory/Malloc.h>
#include <folly/memory/SanitizeAddress.h>

/*
 * Callbacks that will be invoked when IOBuf allocates or frees memory.
 * Note that io_buf_alloc_cb() will also be invoked when IOBuf takes ownership
 * of a malloc-allocated buffer, even if it was allocated earlier by another
 * part of the code.
 *
 * By default these are unimplemented, but programs can define these functions
 * to perform their own custom logic on memory allocation.  This is intended
 * primarily to help programs track memory usage and possibly take action
 * when thresholds are hit.  Callers should generally avoid performing any
 * expensive work in these callbacks, since they may be called from arbitrary
 * locations in the code that use IOBuf, possibly while holding locks.
 */

#if FOLLY_HAVE_WEAK_SYMBOLS
FOLLY_ATTR_WEAK void io_buf_alloc_cb(void* /*ptr*/, size_t /*size*/) noexcept;
FOLLY_ATTR_WEAK void io_buf_free_cb(void* /*ptr*/, size_t /*size*/) noexcept;
#else
static void (*io_buf_alloc_cb)(void* /*ptr*/, size_t /*size*/) noexcept =
    nullptr;
static void (*io_buf_free_cb)(void* /*ptr*/, size_t /*size*/) noexcept =
    nullptr;
#endif

using std::unique_ptr;

namespace {

// When create() is called for buffers less than kDefaultCombinedBufSize,
// we allocate a single combined memory segment for the IOBuf and the data
// together.  See the comments for createCombined()/createSeparate() for more
// details.
//
// (The size of 1k is largely just a guess here.  We could could probably do
// benchmarks of real applications to see if adjusting this number makes a
// difference.  Callers that know their exact use case can also explicitly
// call createCombined() or createSeparate().)
constexpr size_t kDefaultCombinedBufSize = 1024;
constexpr size_t kMaxIOBufSize = std::numeric_limits<size_t>::max() >> 1;

// Helper function for IOBuf::takeOwnership()
// The user's free function is not allowed to throw.
// (We are already in the middle of throwing an exception, so
// we cannot let this exception go unhandled.)
void takeOwnershipError(
    bool freeOnError,
    void* buf,
    folly::IOBuf::FreeFunction freeFn,
    void* userData) noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace

namespace folly {

// use free for size >= 4GB
// since we can store only 32 bits in the size var
struct IOBuf::HeapPrefix {
  HeapPrefix(uint8_t rc, uint32_t sz, bool hmr)
      : refcount(rc), hasMemoryResource(hmr), size(sz) { __builtin_trap() /* STUB: not implemented */; }
  ~HeapPrefix() { __builtin_trap() /* STUB: not implemented */; }

  constexpr static uint16_t kHeapMagic = 0xa5a5;

  uint16_t magic = kHeapMagic;
  std::atomic<uint8_t> refcount; // 1 for IOBuf and 1 for SharedInfo (+ data).
  bool hasMemoryResource;
  uint32_t size;
};

struct IOBuf::HeapStorage {
  HeapPrefix prefix;
  // The IOBuf is last in the HeapStorage object.
  // This way operator new will work even if allocating a subclass of IOBuf
  // that requires more space.
  folly::IOBuf buf;

  // Only IOBuf is in use.
  constexpr static uint8_t kInitialRefcount = 1;

 private:
  // This function exists only to have a scope to do the static_asserts().
  static void checkInvariants() { __builtin_trap() /* STUB: not implemented */; }
};

struct alignas(folly::max_align_v) IOBuf::HeapFullStorage {
  HeapStorage hs;
  SharedInfo shared;

  // Both IOBuf and SharedInfo (possibly with attached data) are in use.
  constexpr static uint8_t kInitialRefcount = 2;

 private:
  static void checkInvariants() { __builtin_trap() /* STUB: not implemented */; }
};

IOBuf::SharedInfo::SharedInfo(FreeFunction fn, void* arg, StorageType st)
    : freeFn(fn), userData(arg), storageType(st) { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::SharedInfo::invokeAndDeleteEachObserver(
    SharedInfoObserverEntryBase* observerListHead, ObserverCb cb) noexcept { __builtin_trap() /* STUB: not implemented */; }

// storageType is stored in info, but info may be already deleted in the
// kExtBuffer case, so we need to pass it separately.
void IOBuf::SharedInfo::releaseStorage(
    IOBuf* parent, StorageType storageType, SharedInfo* info) noexcept { __builtin_trap() /* STUB: not implemented */; }

void* IOBuf::operator new(size_t size) { __builtin_trap() /* STUB: not implemented */; }

void* IOBuf::operator new(size_t /* size */, void* ptr) { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::operator delete(void* ptr) { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::operator delete(void* /* ptr */, void* /* placement */) { __builtin_trap() /* STUB: not implemented */; }

template <class StorageType>
/* static */ std::pair<StorageType*, size_t> IOBuf::allocateStorage(
    std::pmr::memory_resource* mr, size_t additionalBuffer) { __builtin_trap() /* STUB: not implemented */; }

/* static */ std::pmr::memory_resource* IOBuf::getMemoryResource(
    const HeapStorage* storage) { __builtin_trap() /* STUB: not implemented */; }

/* static */ void IOBuf::freeStorage(HeapStorage* storage) { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::decrementStorageRefcount(HeapStorage* storage) noexcept { __builtin_trap() /* STUB: not implemented */; }

IOBuf::IOBuf(CreateOp, std::size_t capacity)
    : length_(0), data_(nullptr), next_(this), prev_(this) { __builtin_trap() /* STUB: not implemented */; }

IOBuf::IOBuf(
    CopyBufferOp /* op */,
    const void* buf,
    std::size_t size,
    std::size_t headroom,
    std::size_t minTailroom)
    : length_(0), data_(nullptr), next_(this), prev_(this) { __builtin_trap() /* STUB: not implemented */; }

IOBuf::IOBuf(
    CopyBufferOp op,
    ByteRange br,
    std::size_t headroom,
    std::size_t minTailroom)
    : IOBuf(op, br.data(), br.size(), headroom, minTailroom) { __builtin_trap() /* STUB: not implemented */; }

unique_ptr<IOBuf> IOBuf::create(std::size_t capacity) { __builtin_trap() /* STUB: not implemented */; }

unique_ptr<IOBuf> IOBuf::createCombined(std::size_t capacity) { __builtin_trap() /* STUB: not implemented */; }

unique_ptr<IOBuf> IOBuf::createSeparate(std::size_t capacity) { __builtin_trap() /* STUB: not implemented */; }

unique_ptr<IOBuf> IOBuf::createChain(
    size_t totalCapacity, std::size_t maxBufCapacity) { __builtin_trap() /* STUB: not implemented */; }

size_t IOBuf::goodSize(size_t minCapacity, CombinedOption combined) { __builtin_trap() /* STUB: not implemented */; }

IOBuf::IOBuf(
    TakeOwnershipOp,
    void* buf,
    std::size_t capacity,
    std::size_t offset,
    std::size_t length,
    FreeFunction freeFn,
    void* userData,
    bool freeOnError)
    : length_(length),
      data_(static_cast<uint8_t*>(buf) + offset),
      capacity_(capacity),
      buf_(static_cast<uint8_t*>(buf)),
      next_(this),
      prev_(this) { __builtin_trap() /* STUB: not implemented */; }

IOBuf::IOBuf(
    TakeOwnershipOp,
    SizedFree,
    void* buf,
    std::size_t capacity,
    std::size_t offset,
    std::size_t length,
    bool freeOnError)
    : length_(length),
      data_(static_cast<uint8_t*>(buf) + offset),
      capacity_(capacity),
      buf_(static_cast<uint8_t*>(buf)),
      next_(this),
      prev_(this) { __builtin_trap() /* STUB: not implemented */; }

unique_ptr<IOBuf> IOBuf::takeOwnershipImpl(
    void* buf,
    std::size_t capacity,
    std::size_t offset,
    std::size_t length,
    FreeFunction freeFn,
    void* userData,
    bool freeOnError,
    TakeOwnershipOption option,
    std::pmr::memory_resource* mr) { __builtin_trap() /* STUB: not implemented */; }

IOBuf::IOBuf(WrapBufferOp, const void* buf, std::size_t capacity) noexcept
    : IOBuf(
          InternalConstructor(),
          nullptr,
          // We cast away the const-ness of the buffer here.
          // This is okay since IOBuf users must use unshare() to create a copy
          // of this buffer before writing to the buffer.
          static_cast<uint8_t*>(const_cast<void*>(buf)),
          capacity,
          static_cast<uint8_t*>(const_cast<void*>(buf)),
          capacity) { __builtin_trap() /* STUB: not implemented */; }

IOBuf::IOBuf(WrapBufferOp op, ByteRange br) noexcept
    : IOBuf(op, br.data(), br.size()) { __builtin_trap() /* STUB: not implemented */; }

unique_ptr<IOBuf> IOBuf::wrapBuffer(const void* buf, std::size_t capacity) { __builtin_trap() /* STUB: not implemented */; }

IOBuf IOBuf::wrapBufferAsValue(const void* buf, std::size_t capacity) noexcept { __builtin_trap() /* STUB: not implemented */; }

IOBuf::IOBuf() noexcept = default;

IOBuf::IOBuf(IOBuf&& other) noexcept
    : length_(other.length_),
      data_(other.data_),
      capacity_(other.capacity_),
      buf_(other.buf_),
      sharedInfo_(other.sharedInfo_) { __builtin_trap() /* STUB: not implemented */; }

IOBuf::IOBuf(const IOBuf& other) { __builtin_trap() /* STUB: not implemented */; }

IOBuf::IOBuf(
    InternalConstructor,
    SharedInfo* sharedInfo,
    uint8_t* buf,
    std::size_t capacity,
    uint8_t* data,
    std::size_t length) noexcept
    : length_(length),
      data_(data),
      capacity_(capacity),
      buf_(buf),
      next_(this),
      prev_(this),
      sharedInfo_(sharedInfo) { __builtin_trap() /* STUB: not implemented */; }

IOBuf::~IOBuf() { __builtin_trap() /* STUB: not implemented */; }

IOBuf& IOBuf::operator=(IOBuf&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

IOBuf& IOBuf::operator=(const IOBuf& other) { __builtin_trap() /* STUB: not implemented */; }

bool IOBuf::empty() const noexcept { __builtin_trap() /* STUB: not implemented */; }

size_t IOBuf::countChainElements() const noexcept { __builtin_trap() /* STUB: not implemented */; }

std::size_t IOBuf::computeChainDataLength() const noexcept { __builtin_trap() /* STUB: not implemented */; }

std::size_t IOBuf::computeChainCapacity() const noexcept { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::appendToChain(unique_ptr<IOBuf>&& iobuf) { __builtin_trap() /* STUB: not implemented */; }

unique_ptr<IOBuf> IOBuf::cloneImpl(std::pmr::memory_resource* mr) const { __builtin_trap() /* STUB: not implemented */; }

unique_ptr<IOBuf> IOBuf::cloneOneImpl(std::pmr::memory_resource* mr) const { __builtin_trap() /* STUB: not implemented */; }

unique_ptr<IOBuf> IOBuf::cloneCoalesced() const { __builtin_trap() /* STUB: not implemented */; }

unique_ptr<IOBuf> IOBuf::cloneCoalescedWithHeadroomTailroom(
    std::size_t newHeadroom, std::size_t newTailroom) const { __builtin_trap() /* STUB: not implemented */; }

IOBuf IOBuf::cloneAsValue() const { __builtin_trap() /* STUB: not implemented */; }

IOBuf IOBuf::cloneOneAsValue() const { __builtin_trap() /* STUB: not implemented */; }

IOBuf IOBuf::cloneCoalescedAsValue() const { __builtin_trap() /* STUB: not implemented */; }

IOBuf IOBuf::cloneCoalescedAsValueWithHeadroomTailroom(
    std::size_t newHeadroom, std::size_t newTailroom) const { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> IOBuf::maybeSplitTail() { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::unshareOneSlow() { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::unshareChained() { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::markExternallyShared() { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::makeManagedChained() { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::coalesceSlow() { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::coalesceSlow(size_t maxLength) { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::coalesceAndReallocate(
    size_t newHeadroom, size_t newLength, IOBuf* end, size_t newTailroom) { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::decrementRefcount() noexcept { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::reserveSlow(std::size_t minHeadroom, std::size_t minTailroom) { __builtin_trap() /* STUB: not implemented */; }

// The user's free function should never throw. Otherwise we might throw from
// the IOBuf destructor. Other code paths like coalesce() also assume that
// decrementRefcount() cannot throw.
void IOBuf::freeExtBuffer() noexcept { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::allocExtBuffer(
    std::size_t minCapacity,
    uint8_t** bufReturn,
    SharedInfo** infoReturn,
    std::size_t* capacityReturn) { __builtin_trap() /* STUB: not implemented */; }

size_t IOBuf::goodExtBufferSize(std::size_t minCapacity) { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::initExtBuffer(
    uint8_t* buf,
    size_t mallocSize,
    SharedInfo** infoReturn,
    std::size_t* capacityReturn) { __builtin_trap() /* STUB: not implemented */; }

fbstring IOBuf::moveToFbString() { __builtin_trap() /* STUB: not implemented */; }

IOBuf::Iterator IOBuf::cbegin() const { __builtin_trap() /* STUB: not implemented */; }

IOBuf::Iterator IOBuf::cend() const { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> IOBuf::fromString(std::unique_ptr<std::string> ptr) { __builtin_trap() /* STUB: not implemented */; }

folly::fbvector<struct iovec> IOBuf::getIov() const { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::appendToIov(folly::fbvector<struct iovec>* iov) const { __builtin_trap() /* STUB: not implemented */; }

unique_ptr<IOBuf> IOBuf::wrapIov(const iovec* vec, size_t count) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> IOBuf::takeOwnershipIov(
    const iovec* vec,
    size_t count,
    FreeFunction freeFn,
    void* userData,
    bool freeOnError) { __builtin_trap() /* STUB: not implemented */; }

IOBuf::FillIovResult IOBuf::fillIov(struct iovec* iov, size_t len) const { __builtin_trap() /* STUB: not implemented */; }

uint32_t IOBuf::approximateShareCountOne() const noexcept { __builtin_trap() /* STUB: not implemented */; }

size_t IOBufHash::operator()(const IOBuf& buf) const noexcept { __builtin_trap() /* STUB: not implemented */; }

ordering IOBufCompare::impl(const IOBuf& a, const IOBuf& b) const noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
