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

#include <signal.h>
#include <folly/portability/SysResource.h>

#include <cerrno>

#include <folly/Demangle.h>
#include <folly/FileUtil.h>
#include <folly/GLog.h>
#include <folly/Likely.h>
#include <folly/SpinLock.h>
#include <folly/String.h>
#include <folly/container/F14Map.h>
#include <folly/container/F14Set.h>
#include <folly/io/async/IoUringBackend.h>
#include <folly/io/async/IoUringProvidedBufferRing.h>
#include <folly/lang/Bits.h>
#include <folly/portability/GFlags.h>
#include <folly/portability/Sockets.h>
#include <folly/portability/SysMman.h>
#include <folly/portability/SysSyscall.h>
#include <folly/synchronization/CallOnce.h>
#include <folly/tracing/StaticTracepoint.h>

#if __has_include(<sys/timerfd.h>)
#include <sys/timerfd.h>
#endif

#if FOLLY_HAS_LIBURING

extern "C" FOLLY_ATTR_WEAK void eb_poll_loop_pre_hook(uint64_t* call_time);
extern "C" FOLLY_ATTR_WEAK void eb_poll_loop_post_hook(
    uint64_t call_time, int ret);

namespace folly {

namespace {

struct SignalRegistry {
  struct SigInfo {
    struct sigaction sa_{};
    size_t refs_{0};
  };
  using SignalMap = std::map<int, SigInfo>;

  constexpr SignalRegistry() { }

  void notify(int sig);
  void setNotifyFd(int sig, int fd);

  // lock protecting the signal map
  folly::MicroSpinLock mapLock_ = {0};
  std::unique_ptr<SignalMap> map_;
  std::atomic<int> notifyFd_{-1};
};

SignalRegistry& getSignalRegistry() { __builtin_trap() /* STUB: not implemented */; }

void evSigHandler(int sig) { __builtin_trap() /* STUB: not implemented */; }

void SignalRegistry::notify(int sig) { __builtin_trap() /* STUB: not implemented */; }

void SignalRegistry::setNotifyFd(int sig, int fd) { __builtin_trap() /* STUB: not implemented */; }

void checkLogOverflow([[maybe_unused]] io_uring* ring) { __builtin_trap() /* STUB: not implemented */; }

class SQGroupInfoRegistry {
 private:
  // a group is a collection of io_uring instances
  // that share up to numThreads SQ poll threads
  struct SQGroupInfo {
    struct SQSubGroupInfo {
      folly::F14FastSet<int> fds;
      size_t count{0};

      void add(int fd) { __builtin_trap() /* STUB: not implemented */; }

      size_t remove(int fd) { __builtin_trap() /* STUB: not implemented */; }
    };

    SQGroupInfo(size_t num, std::set<uint32_t> const& cpus)
        : subGroups(num), nextCpu(cpus.begin(), cpus.end()) { __builtin_trap() /* STUB: not implemented */; }

    // returns the least loaded subgroup
    SQSubGroupInfo* getNextSubgroup() { __builtin_trap() /* STUB: not implemented */; }

    size_t add(int fd, SQSubGroupInfo* sg) { __builtin_trap() /* STUB: not implemented */; }

    size_t remove(int fd) { __builtin_trap() /* STUB: not implemented */; }

    // file descriptor to sub group index map
    folly::F14FastMap<int, SQSubGroupInfo*> fdSgMap;
    // array of subgoups
    std::vector<SQSubGroupInfo> subGroups;
    // number of entries
    size_t count{0};
    // Set of CPUs we will bind threads to.
    std::vector<uint32_t> nextCpu;
    int nextCpuIndex{0};
  };

  using SQGroupInfoMap = folly::F14FastMap<std::string, SQGroupInfo>;
  SQGroupInfoMap map_;
  std::mutex mutex_;

 public:
  SQGroupInfoRegistry() = default;

  using FDCreateFunc = folly::Function<int(struct io_uring_params&)>;
  using FDCloseFunc = folly::Function<void()>;

  size_t addTo(
      const std::string& groupName,
      size_t groupNumThreads,
      FDCreateFunc& createFd,
      struct io_uring_params& params,
      std::set<uint32_t> const& cpus) { __builtin_trap() /* STUB: not implemented */; }

  size_t removeFrom(const std::string& groupName, int fd, FDCloseFunc& func) { __builtin_trap() /* STUB: not implemented */; }
};

static folly::Indestructible<SQGroupInfoRegistry> sSQGroupInfoRegistry;

bool validateZeroCopyRxOptions(IoUringOptions& options) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

IoUringBackend::SocketPair::SocketPair() { __builtin_trap() /* STUB: not implemented */; }

IoUringBackend::SocketPair::~SocketPair() { __builtin_trap() /* STUB: not implemented */; }

IoUringBackend::FdRegistry::FdRegistry(io_uring& ioRing, uint32_t n)
    : ioRing_(ioRing), files_(n, -1), inUse_(n), records_(n) { __builtin_trap() /* STUB: not implemented */; }

int IoUringBackend::FdRegistry::init() { __builtin_trap() /* STUB: not implemented */; }

IoUringFdRegistrationRecord* IoUringBackend::FdRegistry::alloc(
    int fd) noexcept { __builtin_trap() /* STUB: not implemented */; }

bool IoUringBackend::FdRegistry::free(IoUringFdRegistrationRecord* record) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE io_uring_sqe* IoUringBackend::getUntrackedSqe() { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE io_uring_sqe* IoUringBackend::getSqe() { __builtin_trap() /* STUB: not implemented */; }

void IoSqeBase::internalSubmit(io_uring_sqe* sqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoSqeBase::internalCallback(const io_uring_cqe* cqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE void IoUringBackend::setProcessTimers() { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE void IoUringBackend::setProcessSignals() { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::processPollIoSqe(
    IoUringBackend* backend, IoSqe* ioSqe, const io_uring_cqe* cqe) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::processTimerIoSqe(
    IoUringBackend* backend, IoSqe* /*sqe*/, const io_uring_cqe* /*cqe*/) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::processSignalReadIoSqe(
    IoUringBackend* backend, IoSqe* /*sqe*/, const io_uring_cqe* /*cqe*/) { __builtin_trap() /* STUB: not implemented */; }

IoUringBackend::IoUringBackend(Options options)
    : options_(std::move(options)),
      numEntries_(options_.capacity),
      fdRegistry_(ioRing_, options_.registeredFds) { __builtin_trap() /* STUB: not implemented */; }

IoUringBackend::~IoUringBackend() { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::cleanup() { __builtin_trap() /* STUB: not implemented */; }

bool IoUringBackend::isAvailable() { __builtin_trap() /* STUB: not implemented */; }

bool IoUringBackend::addTimerFd() { __builtin_trap() /* STUB: not implemented */; }

bool IoUringBackend::addSignalFds() { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::scheduleTimeout() { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::scheduleTimeout(const std::chrono::microseconds& us) { __builtin_trap() /* STUB: not implemented */; }

namespace {

struct TimerUserData {
  std::multimap<std::chrono::steady_clock::time_point, IoUringBackend::Event*>::
      const_iterator iter;
};

void timerUserDataFreeFunction(void* v) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

void IoUringBackend::addTimerEvent(Event& event, const timeval* timeout) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::removeTimerEvent(Event& event) { __builtin_trap() /* STUB: not implemented */; }

size_t IoUringBackend::processTimers() { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::addSignalEvent(Event& event) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::removeSignalEvent(Event& event) { __builtin_trap() /* STUB: not implemented */; }

size_t IoUringBackend::processSignals() { __builtin_trap() /* STUB: not implemented */; }

IoUringBackend::IoSqe* IoUringBackend::allocIoSqe() { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::releaseIoSqe(IoUringBackend::IoSqe* aioIoSqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::IoSqe::release() noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::processPollIo(
    IoSqe* ioSqe, int res, uint32_t flags) noexcept { __builtin_trap() /* STUB: not implemented */; }

size_t IoUringBackend::processActiveEvents() { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::submitOutstanding() { __builtin_trap() /* STUB: not implemented */; }

unsigned int IoUringBackend::processCompleted() { __builtin_trap() /* STUB: not implemented */; }

size_t IoUringBackend::loopPoll() { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::dCheckSubmitTid() { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::initSubmissionLinked() { __builtin_trap() /* STUB: not implemented */; }

bool IoUringBackend::createZcBufferPool() { __builtin_trap() /* STUB: not implemented */; }

bool IoUringBackend::importZcBufferPool(
    IoUringZeroCopyBufferPool::ExportHandle handle) { __builtin_trap() /* STUB: not implemented */; }

IoUringZeroCopyBufferPool::ExportHandle IoUringBackend::exportZcBufferPool() { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::delayedInit() { __builtin_trap() /* STUB: not implemented */; }

int IoUringBackend::eb_event_base_loop(int flags) { __builtin_trap() /* STUB: not implemented */; }

int IoUringBackend::eb_event_base_loopbreak() { __builtin_trap() /* STUB: not implemented */; }

int IoUringBackend::eb_event_add(Event& event, const timeval* timeout) { __builtin_trap() /* STUB: not implemented */; }

int IoUringBackend::eb_event_del(Event& event) { __builtin_trap() /* STUB: not implemented */; }

int IoUringBackend::eb_event_modify_inserted(Event& event, IoSqe* ioSqe) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::submitNextLoop(IoSqeBase& ioSqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::submitImmediateIoSqe(IoSqeBase& ioSqe) { __builtin_trap() /* STUB: not implemented */; }

int IoUringBackend::submitOne() { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::submitNow(IoSqeBase& ioSqe) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::internalSubmit(IoSqeBase& ioSqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::submitSoon(IoSqeBase& ioSqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::cancel(IoSqeBase* ioSqe) { __builtin_trap() /* STUB: not implemented */; }

int IoUringBackend::cancelOne(IoSqe* ioSqe) { __builtin_trap() /* STUB: not implemented */; }

int IoUringBackend::doInnerWait(io_uring_cqe*& cqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

int IoUringBackend::doWait(io_uring_cqe*& cqe) { __builtin_trap() /* STUB: not implemented */; }

int IoUringBackend::doPeek(io_uring_cqe*& cqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

size_t IoUringBackend::getActiveEvents(WaitForEventsMode waitForEvents) { __builtin_trap() /* STUB: not implemented */; }

unsigned int IoUringBackend::internalProcessCqe(
    unsigned int maxGet, InternalProcessCqeMode mode) noexcept { __builtin_trap() /* STUB: not implemented */; }

int IoUringBackend::submitEager() { __builtin_trap() /* STUB: not implemented */; }

int IoUringBackend::submitBusyCheck(
    uint32_t num, WaitForEventsMode waitForEvents) noexcept { __builtin_trap() /* STUB: not implemented */; }

size_t IoUringBackend::prepList(IoSqeBaseList& ioSqes) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::queueRead(
    int fd, void* buf, size_t nbytes, off_t offset, FileOpCallback&& cb) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::queueWrite(
    int fd, const void* buf, size_t nbytes, off_t offset, FileOpCallback&& cb) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::queueReadv(
    int fd, Range<const iovec*> iovecs, off_t offset, FileOpCallback&& cb) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::queueWritev(
    int fd, Range<const iovec*> iovecs, off_t offset, FileOpCallback&& cb) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::queueFsync(int fd, FileOpCallback&& cb) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::queueFdatasync(int fd, FileOpCallback&& cb) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::queueFsync(int fd, FSyncFlags flags, FileOpCallback&& cb) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::queueOpenat(
    int dfd, const char* path, int flags, mode_t mode, FileOpCallback&& cb) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::queueOpenat2(
    int dfd, const char* path, open_how* how, FileOpCallback&& cb) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::queueClose(int fd, FileOpCallback&& cb) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::queueStatx(
    int dirfd,
    const char* pathname,
    int flags,
    unsigned int mask,
    struct statx* statxbuf,
    FileOpCallback&& cb) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::queueRename(
    const char* oldPath, const char* newPath, FileOpCallback&& cb) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::queueUnlinkat(
    int dirfd, const char* path, int flags, FileOpCallback&& cb) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::queueUnlink(const char* path, FileOpCallback&& cb) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::queueFallocate(
    int fd, int mode, off_t offset, off_t len, FileOpCallback&& cb) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::queueSendmsg(
    int fd, const msghdr* msg, unsigned int flags, FileOpCallback&& cb) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::queueRecvmsg(
    int fd, msghdr* msg, unsigned int flags, FileOpCallback&& cb) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::queueRecvZc(
    int fd, void* buf, unsigned long nbytes, RecvZcCallback&& cb) { __builtin_trap() /* STUB: not implemented */; }

int IoUringBackend::computeSrcPortForQueueId(
    const folly::IPAddress& destAddr,
    uint16_t destPort,
    uint16_t startPort,
    uint16_t minPort,
    uint16_t maxPort) { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::processFileOp(IoSqe* sqe, int res) noexcept { __builtin_trap() /* STUB: not implemented */; }

void IoUringBackend::processRecvZc(
    IoSqe* sqe, const io_uring_cqe* cqe) noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly

#endif
