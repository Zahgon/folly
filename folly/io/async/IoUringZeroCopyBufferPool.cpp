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

#include <folly/io/async/IoUringZeroCopyBufferPool.h>

#include <mutex>

#include <folly/Conv.h>
#include <folly/String.h>
#include <folly/container/DynamicRingQueue.h>
#include <folly/lang/Align.h>
#include <folly/portability/SysMman.h>
#include <folly/synchronization/DistributedMutex.h>

#if FOLLY_HAS_LIBURING

// TODO: T264228475: remove this once liburing/uapi headers are updated.
#define ZCRX_NOTIF_NO_BUFFER 0
#define ZCRX_NOTIF_NO_BUFFER_MASK (1 << ZCRX_NOTIF_NO_BUFFER)
#define ZCRX_FEATURE_NOTIFICATION (1 << 1)
#define ZCRX_CTRL_ARM_NOTIFICATION 2
#define IO_URING_QUERY_ZCRX_NOTIF 3
#define ZCRX_NOTIF_DESC_FLAG_STATS (1U << 0)

struct io_uring_query_zcrx_notif {
  uint32_t notif_flags;
  uint32_t notif_stats_size;
  uint32_t notif_stats_off_alignment;
  uint32_t __resv1;
  uint64_t __resv2[4];
};

struct zcrx_notification_desc {
  uint64_t user_data;
  uint32_t type_mask;
  uint32_t flags;
  uint64_t stats_offset;
  uint64_t __resv2[9];
};

struct zcrx_ctrl_arm_notif {
  uint32_t notif_type;
  uint32_t __resv[11];
};

struct t_zcrx_ctrl {
  uint32_t zcrx_id;
  uint32_t op; /* see enum zcrx_ctrl_op */
  uint64_t __resv[2];

  union {
    struct zcrx_ctrl_export zc_export;
    struct zcrx_ctrl_flush_rq zc_flush;
    struct zcrx_ctrl_arm_notif zc_arm;
  };
};

struct io_uring_zcrx_notif_stats {
  uint64_t copy_count;
  uint64_t copy_bytes;
};

namespace folly {

class IoUringZeroCopyBufferPoolImpl {
 public:
  friend class IoUringZeroCopyBufferPool;

  struct Buffer {
    uint64_t off;
    uint32_t len;
    IoUringZeroCopyBufferPoolImpl* pool;
  };

  struct SupportedFeatures {
    bool importRing{false};
    bool exportRing{false};
    bool pageSize{false};
    bool flushRq{false};
    bool notification{false};
    uint32_t notifFlags{0};
    uint32_t notifStatsSize{0};
    uint32_t notifStatsOffAlignment{0};
  };

  explicit IoUringZeroCopyBufferPoolImpl(
      IoUringZeroCopyBufferPool::Params params, bool test);

  ~IoUringZeroCopyBufferPoolImpl();

  IoUringZeroCopyBufferPoolImpl(IoUringZeroCopyBufferPoolImpl&&) = delete;
  IoUringZeroCopyBufferPoolImpl(IoUringZeroCopyBufferPoolImpl const&) = delete;
  IoUringZeroCopyBufferPoolImpl& operator=(IoUringZeroCopyBufferPoolImpl&&) =
      delete;
  IoUringZeroCopyBufferPoolImpl& operator=(
      IoUringZeroCopyBufferPoolImpl const&) = delete;

  void destroy() noexcept;

  std::unique_ptr<IOBuf> getIoBuf(
      const struct io_uring_cqe* cqe,
      const struct io_uring_zcrx_cqe* rcqe) noexcept;
  void returnBuffer(Buffer* buf) noexcept;

  // For testing
  uint32_t* getHead() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  uint32_t getRingUsedCount() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  uint32_t getRingFreeCount() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  size_t getPendingBuffersSize() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  size_t getBufferSize() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  uint64_t getAndResetCopyFallbackCount() noexcept { __builtin_trap() /* STUB: not implemented */; }
  uint64_t getAndResetCopyFallbackBytes() noexcept { __builtin_trap() /* STUB: not implemented */; }
  uint32_t getAndResetNoBufferCount() noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  void mapMemory();
  void checkZcRxFeatures();
  uint32_t getNotifStatSize();
  void initialRegister(
      const IoUringZeroCopyBufferPool::Params& params, uint32_t pageSize);
  void delayedDestroy(uint32_t refs) noexcept;
  void refillBuffer(Buffer* buffer) noexcept;
  void flushRefillQueue() noexcept;

  void incNoBufferCount() noexcept { __builtin_trap() /* STUB: not implemented */; }
  uint64_t getAndResetNotifStat(uint64_t& stat, uint64_t& prev) noexcept { __builtin_trap() /* STUB: not implemented */; }

  struct io_uring* ring_{nullptr};
  uint32_t bufferSize_{0};
  uint32_t rqEntries_{0};

  void* bufArea_{nullptr};
  size_t bufAreaSize_{0};
  std::vector<Buffer> buffers_;
  void* rqRingArea_{nullptr};
  size_t rqRingAreaSize_{0};
  size_t mmapSize_{0};
  struct io_uring_zcrx_rq rqRing_{};
  uint64_t rqAreaToken_{0};
  uint32_t rqTail_{0};
  unsigned rqMask_{0};
  uint32_t id_{0};
  std::atomic<uint32_t> bufDispensed_{0};

  folly::DistributedMutex mutex_;
  std::atomic<bool> wantsShutdown_{false};
  uint32_t shutdownReferences_{0};
  DynamicRingQueue<Buffer*> pendingBuffers_;
  SupportedFeatures supportedFeatures_{};
  io_uring_zcrx_notif_stats* notifStats_{nullptr};
  uint32_t noBufferCount_{0};
  uint64_t copyCount_{0};
  uint64_t copyBytes_{0};
};

struct ImplDeleter {
  void operator()(IoUringZeroCopyBufferPoolImpl* impl) const noexcept { __builtin_trap() /* STUB: not implemented */; }
};

namespace {
struct RefillRingHeader {
  uint32_t head;
  uint32_t tail;
};

size_t getRefillRingSize(size_t rqEntries) { __builtin_trap() /* STUB: not implemented */; }

template <typename QueryType>
bool ioUringQuery(uint32_t queryOp, QueryType& out) { __builtin_trap() /* STUB: not implemented */; }

constexpr uint64_t kBufferMask = (1ULL << IORING_ZCRX_AREA_SHIFT) - 1;
constexpr uint32_t kMTU = 4096;

} // namespace

uint32_t IoUringZeroCopyBufferPoolImpl::getNotifStatSize() { __builtin_trap() /* STUB: not implemented */; }

void IoUringZeroCopyBufferPoolImpl::checkZcRxFeatures() { __builtin_trap() /* STUB: not implemented */; }

IoUringZeroCopyBufferPoolImpl::IoUringZeroCopyBufferPoolImpl(
    IoUringZeroCopyBufferPool::Params params, bool test)
    : ring_(params.ring),
      bufferSize_(params.bufferSizeHint),
      rqEntries_(params.rqEntries),
      buffers_(params.numBuffers) { __builtin_trap() /* STUB: not implemented */; }

IoUringZeroCopyBufferPoolImpl::~IoUringZeroCopyBufferPoolImpl() { __builtin_trap() /* STUB: not implemented */; }

void IoUringZeroCopyBufferPoolImpl::destroy() noexcept { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> IoUringZeroCopyBufferPoolImpl::getIoBuf(
    const struct io_uring_cqe* cqe,
    const struct io_uring_zcrx_cqe* rcqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringZeroCopyBufferPoolImpl::mapMemory() { __builtin_trap() /* STUB: not implemented */; }

void IoUringZeroCopyBufferPoolImpl::initialRegister(
    const IoUringZeroCopyBufferPool::Params& params, uint32_t pageSize) { __builtin_trap() /* STUB: not implemented */; }

void IoUringZeroCopyBufferPoolImpl::refillBuffer(Buffer* buffer) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringZeroCopyBufferPoolImpl::returnBuffer(Buffer* buffer) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringZeroCopyBufferPoolImpl::flushRefillQueue() noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringZeroCopyBufferPoolImpl::delayedDestroy(uint32_t refs) noexcept { __builtin_trap() /* STUB: not implemented */; }

/*static*/ IoUringZeroCopyBufferPool::UniquePtr
IoUringZeroCopyBufferPool::create(Params params) { __builtin_trap() /* STUB: not implemented */; }

/*static*/ IoUringZeroCopyBufferPool::UniquePtr
IoUringZeroCopyBufferPool::importHandle(
    ExportHandle handle, struct io_uring* ring) { __builtin_trap() /* STUB: not implemented */; }

IoUringZeroCopyBufferPool::IoUringZeroCopyBufferPool(Params params)
    : ring_(params.ring),
      impl_(new IoUringZeroCopyBufferPoolImpl(params, false), ImplDeleter{}) { __builtin_trap() /* STUB: not implemented */; }

IoUringZeroCopyBufferPool::IoUringZeroCopyBufferPool(Params params, TestTag)
    : ring_(params.ring),
      impl_(new IoUringZeroCopyBufferPoolImpl(params, true), ImplDeleter{}) { __builtin_trap() /* STUB: not implemented */; }

IoUringZeroCopyBufferPool::IoUringZeroCopyBufferPool(
    ExportHandle handle, struct io_uring* ring)
    : ring_(ring) { __builtin_trap() /* STUB: not implemented */; }

IoUringZeroCopyBufferPool::~IoUringZeroCopyBufferPool() { __builtin_trap() /* STUB: not implemented */; }

IoUringZeroCopyBufferPool::ExportHandle
IoUringZeroCopyBufferPool::exportHandle() const { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> IoUringZeroCopyBufferPool::getIoBuf(
    const struct io_uring_cqe* cqe,
    const struct io_uring_zcrx_cqe* rcqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

uint32_t* IoUringZeroCopyBufferPool::getHead() const noexcept { __builtin_trap() /* STUB: not implemented */; }

uint32_t IoUringZeroCopyBufferPool::getRingUsedCount() const noexcept { __builtin_trap() /* STUB: not implemented */; }

uint32_t IoUringZeroCopyBufferPool::getRingFreeCount() const noexcept { __builtin_trap() /* STUB: not implemented */; }

size_t IoUringZeroCopyBufferPool::getPendingBuffersSize() const noexcept { __builtin_trap() /* STUB: not implemented */; }

size_t IoUringZeroCopyBufferPool::getBufferSize() const noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringZeroCopyBufferPool::processNotificationCqe(
    const struct io_uring_cqe* cqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

uint64_t IoUringZeroCopyBufferPool::getAndResetCopyFallbackCount() noexcept { __builtin_trap() /* STUB: not implemented */; }

uint64_t IoUringZeroCopyBufferPool::getAndResetCopyFallbackBytes() noexcept { __builtin_trap() /* STUB: not implemented */; }

uint32_t IoUringZeroCopyBufferPool::getAndResetNoBufferCount() noexcept { __builtin_trap() /* STUB: not implemented */; }

void* IoUringZeroCopyBufferPool::getNotifStatsPtr() const noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringZeroCopyBufferPool::incNoBufferCount() noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly

#endif
