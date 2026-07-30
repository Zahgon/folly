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

#pragma once

#include <sys/types.h>

#include <chrono>
#include <map>
#include <set>
#include <vector>

#include <boost/intrusive/list.hpp>
#include <boost/intrusive/slist.hpp>

#include <glog/logging.h>

#include <folly/CPortability.h>
#include <folly/Conv.h>
#include <folly/CppAttributes.h>
#include <folly/ExceptionString.h>
#include <folly/Function.h>
#include <folly/IPAddress.h>
#include <folly/Optional.h>
#include <folly/Range.h>
#include <folly/io/IOBuf.h>
#include <folly/io/async/EventBase.h>
#include <folly/io/async/EventBaseBackendBase.h>
#include <folly/io/async/IoUringBase.h>
#include <folly/io/async/IoUringOptions.h>
#include <folly/io/async/IoUringProvidedBufferRing.h>
#include <folly/io/async/IoUringZeroCopyBufferPool.h>
#include <folly/io/async/Liburing.h>
#include <folly/portability/Asm.h>
#include <folly/small_vector.h>

#if __has_include(<poll.h>)
#include <poll.h>
#endif

#if FOLLY_HAS_LIBURING

#include <liburing.h> // @manual
#include <net/if.h>

namespace folly {

class IoUringBackend : public EventBaseBackendBase {
 public:
  class FOLLY_EXPORT NotAvailable : public std::runtime_error {
   public:
    using std::runtime_error::runtime_error;
  };

  // Type aliases for backwards compatibility
  using Options = IoUringOptions;

  explicit IoUringBackend(Options options);
  ~IoUringBackend() override;
  Options const& options() const { __builtin_trap() /* STUB: not implemented */; }

  uint32_t getArenaIndex() const { __builtin_trap() /* STUB: not implemented */; }

  bool isWaitingToSubmit() const { __builtin_trap() /* STUB: not implemented */; }
  io_uring* ioRingPtr() { __builtin_trap() /* STUB: not implemented */; }
  io_uring_params const& params() const { __builtin_trap() /* STUB: not implemented */; }
  bool useReqBatching() const { __builtin_trap() /* STUB: not implemented */; }
  bool supportAsyncSocket() { __builtin_trap() /* STUB: not implemented */; }
  bool useBundles() const { __builtin_trap() /* STUB: not implemented */; }

  int computeSrcPortForQueueId(
      const folly::IPAddress& destAddr,
      uint16_t destPort,
      uint16_t startPort,
      uint16_t minPort,
      uint16_t maxPort);

  // from EventBaseBackendBase
  int getPollableFd() const override { __builtin_trap() /* STUB: not implemented */; }
  int getNapiId() const override { __builtin_trap() /* STUB: not implemented */; }
  void queueRecvZc(
      int fd, void* buf, unsigned long nbytes, RecvZcCallback&& callback)
      override;

  event_base* getEventBase() override { __builtin_trap() /* STUB: not implemented */; }

  int eb_event_base_loop(int flags) override;
  int eb_event_base_loopbreak() override;

  int eb_event_add(Event& event, const timeval* timeout) override;
  int eb_event_del(Event& event) override;

  bool eb_event_active(Event&, int) override { __builtin_trap() /* STUB: not implemented */; }

  size_t loopPoll();
  void submitOutstanding();
  unsigned int processCompleted();

  // returns true if the current Linux kernel version
  // supports the io_uring backend
  static bool isAvailable();

  IoUringFdRegistrationRecord* registerFd(int fd) noexcept { __builtin_trap() /* STUB: not implemented */; }

  bool unregisterFd(IoUringFdRegistrationRecord* rec) { __builtin_trap() /* STUB: not implemented */; }

  // CQ poll mode loop callback
  using CQPollLoopCallback = folly::Function<void()>;

  void setCQPollLoopCallback(CQPollLoopCallback&& cb) { __builtin_trap() /* STUB: not implemented */; }

  // read/write/fsync/fdatasync file operation callback
  // int param is the io_uring_cqe res field
  // i.e. the result of the file operation
  using FileOpCallback = folly::Function<void(int)>;

  void queueRead(
      int fd, void* buf, size_t nbytes, off_t offset, FileOpCallback&& cb);

  void queueWrite(
      int fd,
      const void* buf,
      size_t nbytes,
      off_t offset,
      FileOpCallback&& cb);

  void queueReadv(
      int fd, Range<const iovec*> iovecs, off_t offset, FileOpCallback&& cb);

  void queueWritev(
      int fd, Range<const iovec*> iovecs, off_t offset, FileOpCallback&& cb);

  // there is no ordering between the prev submitted write
  // requests and the sync ops
  // ordering can be achieved by calling queue*sync from one of
  // the prev write callbacks, once all the write operations
  // we have to wait for are done
  void queueFsync(int fd, FileOpCallback&& cb);
  void queueFdatasync(int fd, FileOpCallback&& cb);

  void queueOpenat(
      int dfd, const char* path, int flags, mode_t mode, FileOpCallback&& cb);

  void queueOpenat2(
      int dfd, const char* path, open_how* how, FileOpCallback&& cb);

  void queueClose(int fd, FileOpCallback&& cb);

  void queueStatx(
      int dirfd,
      const char* pathname,
      int flags,
      unsigned int mask,
      struct statx* statxbuf,
      FileOpCallback&& cb);

  void queueRename(
      const char* oldPath, const char* newPath, FileOpCallback&& cb);

  void queueUnlinkat(
      int dirfd, const char* path, int flags, FileOpCallback&& cb);

  void queueUnlink(const char* path, FileOpCallback&& cb);

  void queueFallocate(
      int fd, int mode, off_t offset, off_t len, FileOpCallback&& cb);

  // sendmgs/recvmsg
  void queueSendmsg(
      int fd, const msghdr* msg, unsigned int flags, FileOpCallback&& cb);

  void queueRecvmsg(
      int fd, msghdr* msg, unsigned int flags, FileOpCallback&& cb);

  void submit(IoSqeBase& ioSqe) { __builtin_trap() /* STUB: not implemented */; }

  void submitNextLoop(IoSqeBase& ioSqe) noexcept;
  void submitSoon(IoSqeBase& ioSqe) noexcept;
  void submitNow(IoSqeBase& ioSqe);
  void cancel(IoSqeBase* sqe);

  // built in buffer provider
  IoUringProvidedBufferRing* bufferProvider() { __builtin_trap() /* STUB: not implemented */; }
  bool hasBufferProvider() { __builtin_trap() /* STUB: not implemented */; }
  uint16_t nextBufferProviderGid() { __builtin_trap() /* STUB: not implemented */; }
  IoUringZeroCopyBufferPool* zcBufferPool() { __builtin_trap() /* STUB: not implemented */; }
  bool createZcBufferPool();
  bool importZcBufferPool(IoUringZeroCopyBufferPool::ExportHandle handle);
  IoUringZeroCopyBufferPool::ExportHandle exportZcBufferPool();

  struct IoUringStats {
    IoUringZeroCopyBufferPool::Stats zcrx;
    IoUringProvidedBufferRing::Stats providedBuffer;

    auto operator<=>(const IoUringStats&) const = default;
  };

  IoUringStats getStats() { __builtin_trap() /* STUB: not implemented */; }

 protected:
  enum class WaitForEventsMode { WAIT, DONT_WAIT };

  class SocketPair {
   public:
    SocketPair();

    SocketPair(const SocketPair&) = delete;
    SocketPair& operator=(const SocketPair&) = delete;

    ~SocketPair();

    int readFd() const { __builtin_trap() /* STUB: not implemented */; }

    int writeFd() const { __builtin_trap() /* STUB: not implemented */; }

   private:
    std::array<int, 2> fds_{{-1, -1}};
  };

  struct UserData {
    uintptr_t value;
    explicit UserData(void* p) noexcept
        : value{reinterpret_cast<uintptr_t>(p)} { __builtin_trap() /* STUB: not implemented */; }
    /* implicit */ operator uint64_t() const noexcept { __builtin_trap() /* STUB: not implemented */; }
    /* implicit */ operator void*() const noexcept { __builtin_trap() /* STUB: not implemented */; }
  };

  static uint32_t getPollFlags(short events) { __builtin_trap() /* STUB: not implemented */; }

  static short getPollEvents(uint32_t flags, short events) { __builtin_trap() /* STUB: not implemented */; }

  // timer processing
  bool addTimerFd();
  void scheduleTimeout();
  void scheduleTimeout(const std::chrono::microseconds& us);
  void addTimerEvent(Event& event, const timeval* timeout);
  void removeTimerEvent(Event& event);
  size_t processTimers();
  void setProcessTimers();

  size_t processActiveEvents();

  struct IoSqe;

  static void processPollIoSqe(
      IoUringBackend* backend, IoSqe* ioSqe, const io_uring_cqe* cqe);
  static void processTimerIoSqe(
      IoUringBackend* backend, IoSqe* /*sqe*/, const io_uring_cqe* /*cqe*/);
  static void processSignalReadIoSqe(
      IoUringBackend* backend, IoSqe* /*sqe*/, const io_uring_cqe* /*cqe*/);

  // signal handling
  void addSignalEvent(Event& event);
  void removeSignalEvent(Event& event);
  bool addSignalFds();
  size_t processSignals();
  void setProcessSignals();

  void processPollIo(IoSqe* ioSqe, int res, uint32_t flags) noexcept;

  IoSqe* FOLLY_NULLABLE allocIoSqe();
  void releaseIoSqe(IoSqe* aioIoSqe) noexcept;

  // submit immediate if POLL_SQ | POLL_SQ_IMMEDIATE_IO flags are set
  void submitImmediateIoSqe(IoSqeBase& ioSqe);

  void internalSubmit(IoSqeBase& ioSqe) noexcept;

  enum class InternalProcessCqeMode {
    NORMAL, // process existing and any available
    AVAILABLE_ONLY, // process existing but don't get more
    CANCEL_ALL, // cancel every sqe
  };
  unsigned int internalProcessCqe(
      unsigned int maxGet, InternalProcessCqeMode mode) noexcept;

  int eb_event_modify_inserted(Event& event, IoSqe* ioSqe);

  struct FdRegistry {
    FdRegistry() = delete;
    FdRegistry(io_uring& ioRing, uint32_t n);

    IoUringFdRegistrationRecord* alloc(int fd) noexcept;
    bool free(IoUringFdRegistrationRecord* record);

    int init();
    size_t update();

    bool err_{false};
    io_uring& ioRing_;
    std::vector<int> files_;
    uint32_t inUse_;
    std::vector<IoUringFdRegistrationRecord> records_;
    boost::intrusive::
        slist<IoUringFdRegistrationRecord, boost::intrusive::cache_last<false>>
            free_;
  };

  struct IoSqe : public IoSqeBase {
    using BackendCb = void(IoUringBackend*, IoSqe*, const io_uring_cqe*);
    explicit IoSqe(
        IoUringBackend* backend = nullptr,
        bool poolAlloc = false,
        bool persist = false)
        : backend_(backend), poolAlloc_(poolAlloc), persist_(persist) { __builtin_trap() /* STUB: not implemented */; }

    void callback(const io_uring_cqe* cqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }
    void callbackCancelled(const io_uring_cqe*) noexcept override { __builtin_trap() /* STUB: not implemented */; }
    virtual void release() noexcept;

    IoUringBackend* backend_;
    BackendCb* backendCb_{nullptr};
    const bool poolAlloc_;
    const bool persist_;
    Event* event_{nullptr};
    IoUringFdRegistrationRecord* fdRecord_{nullptr};
    size_t useCount_{0};
    int res_;
    uint32_t cqeFlags_;

    FOLLY_ALWAYS_INLINE void resetEvent() { __builtin_trap() /* STUB: not implemented */; }

    void processSubmit(io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }

    virtual void processActive() { __builtin_trap() /* STUB: not implemented */; }

    void prepPollAdd(io_uring_sqe* sqe, int fd, uint32_t events) noexcept { __builtin_trap() /* STUB: not implemented */; }

    void prepRead(
        io_uring_sqe* sqe,
        int fd,
        const iovec* iov,
        off_t offset,
        bool registerFd) noexcept { __builtin_trap() /* STUB: not implemented */; }

    void prepWrite(
        io_uring_sqe* sqe,
        int fd,
        const iovec* iov,
        off_t offset,
        bool registerFd) noexcept { __builtin_trap() /* STUB: not implemented */; }

    template <typename Fn, typename... Args>
    void prepUtilFunc(
        Fn fn, io_uring_sqe* sqe, bool registerFd, int fd, Args... args) { __builtin_trap() /* STUB: not implemented */; }

    void prepRecvmsgMultishot(io_uring_sqe* sqe, int fd, msghdr* msg) noexcept { __builtin_trap() /* STUB: not implemented */; }

    FOLLY_ALWAYS_INLINE void prepCancel(io_uring_sqe* sqe, IoSqe* cancel_sqe) { __builtin_trap() /* STUB: not implemented */; }
  };

  using IoSqeBaseList = boost::intrusive::
      list<IoSqeBase, boost::intrusive::constant_time_size<false>>;
  using IoSqeList = boost::intrusive::
      list<IoSqe, boost::intrusive::constant_time_size<false>>;

  struct FileOpIoSqe : public IoSqe {
    FileOpIoSqe(IoUringBackend* backend, int fd, FileOpCallback&& cb)
        : IoSqe(backend, false), fd_(fd), cb_(std::move(cb)) { __builtin_trap() /* STUB: not implemented */; }

    void processActive() override { __builtin_trap() /* STUB: not implemented */; }

    int fd_{-1};

    FileOpCallback cb_;
  };

  struct ReadWriteIoSqe : public FileOpIoSqe {
    ReadWriteIoSqe(
        IoUringBackend* backend,
        int fd,
        const iovec* iov,
        off_t offset,
        FileOpCallback&& cb)
        : FileOpIoSqe(backend, fd, std::move(cb)),
          iov_(iov, iov + 1),
          offset_(offset) { __builtin_trap() /* STUB: not implemented */; }

    ReadWriteIoSqe(
        IoUringBackend* backend,
        int fd,
        Range<const iovec*> iov,
        off_t offset,
        FileOpCallback&& cb)
        : FileOpIoSqe(backend, fd, std::move(cb)), iov_(iov), offset_(offset) { __builtin_trap() /* STUB: not implemented */; }

    folly::small_vector<iovec> iov_;
    off_t offset_;
  };

  struct ReadIoSqe : public ReadWriteIoSqe {
    using ReadWriteIoSqe::ReadWriteIoSqe;

    void processSubmit(io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }
  };

  struct WriteIoSqe : public ReadWriteIoSqe {
    using ReadWriteIoSqe::ReadWriteIoSqe;

    void processSubmit(io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }
  };

  struct ReadvIoSqe : public ReadWriteIoSqe {
    using ReadWriteIoSqe::ReadWriteIoSqe;

    void processSubmit(io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }
  };

  struct WritevIoSqe : public ReadWriteIoSqe {
    using ReadWriteIoSqe::ReadWriteIoSqe;

    void processSubmit(io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }
  };

  enum class FSyncFlags {
    FLAGS_FSYNC = 0,
    FLAGS_FDATASYNC = 1,
  };

  struct FSyncIoSqe : public FileOpIoSqe {
    FSyncIoSqe(
        IoUringBackend* backend, int fd, FSyncFlags flags, FileOpCallback&& cb)
        : FileOpIoSqe(backend, fd, std::move(cb)), flags_(flags) { __builtin_trap() /* STUB: not implemented */; }

    void processSubmit(io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }

    FSyncFlags flags_;
  };

  struct FOpenAtIoSqe : public FileOpIoSqe {
    FOpenAtIoSqe(
        IoUringBackend* backend,
        int dfd,
        const char* path,
        int flags,
        mode_t mode,
        FileOpCallback&& cb)
        : FileOpIoSqe(backend, dfd, std::move(cb)),
          path_(path),
          flags_(flags),
          mode_(mode) { __builtin_trap() /* STUB: not implemented */; }

    void processSubmit(io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }

    std::string path_;
    int flags_;
    mode_t mode_;
  };

  struct FOpenAt2IoSqe : public FileOpIoSqe {
    FOpenAt2IoSqe(
        IoUringBackend* backend,
        int dfd,
        const char* path,
        open_how* how,
        FileOpCallback&& cb)
        : FileOpIoSqe(backend, dfd, std::move(cb)), path_(path), how_(*how) { __builtin_trap() /* STUB: not implemented */; }

    void processSubmit(io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }

    std::string path_;
    open_how how_;
  };

  struct FCloseIoSqe : public FileOpIoSqe {
    using FileOpIoSqe::FileOpIoSqe;

    void processSubmit(io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }
  };

  struct FStatxIoSqe : public FileOpIoSqe {
    FStatxIoSqe(
        IoUringBackend* backend,
        int dfd,
        const char* pathname,
        int flags,
        unsigned int mask,
        struct statx* statxbuf,
        FileOpCallback&& cb)
        : FileOpIoSqe(backend, dfd, std::move(cb)),
          path_(pathname),
          flags_(flags),
          mask_(mask),
          statxbuf_(statxbuf) { __builtin_trap() /* STUB: not implemented */; }

    void processSubmit(io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }

    const char* path_;
    int flags_;
    unsigned int mask_;
    struct statx* statxbuf_;
  };

  struct FRenameIoSqe : public FileOpIoSqe {
    FRenameIoSqe(
        IoUringBackend* backend,
        const char* oldPath,
        const char* newPath,
        FileOpCallback&& cb)
        : FileOpIoSqe(backend, -1, std::move(cb)),
          oldPath_(oldPath),
          newPath_(newPath) { __builtin_trap() /* STUB: not implemented */; }

    void processSubmit(io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }

    const char* oldPath_;
    const char* newPath_;
  };

  struct FUnlinkIoSqe : public FileOpIoSqe {
    FUnlinkIoSqe(
        IoUringBackend* backend,
        int dirfd,
        const char* path,
        int flags,
        FileOpCallback&& cb)
        : FileOpIoSqe(backend, dirfd, std::move(cb)),
          path_(path),
          flags_(flags) { __builtin_trap() /* STUB: not implemented */; }

    void processSubmit(io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }

    const char* path_;
    int flags_;
  };

  struct FAllocateIoSqe : public FileOpIoSqe {
    FAllocateIoSqe(
        IoUringBackend* backend,
        int fd,
        int mode,
        off_t offset,
        off_t len,
        FileOpCallback&& cb)
        : FileOpIoSqe(backend, fd, std::move(cb)),
          mode_(mode),
          offset_(offset),
          len_(len) { __builtin_trap() /* STUB: not implemented */; }

    void processSubmit(io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }

    int mode_;
    off_t offset_;
    off_t len_;
  };

  struct SendmsgIoSqe : public FileOpIoSqe {
    SendmsgIoSqe(
        IoUringBackend* backend,
        int fd,
        const msghdr* msg,
        unsigned int flags,
        FileOpCallback&& cb)
        : FileOpIoSqe(backend, fd, std::move(cb)), msg_(msg), flags_(flags) { __builtin_trap() /* STUB: not implemented */; }

    void processSubmit(io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }

    const msghdr* msg_;
    unsigned int flags_;
  };

  struct RecvmsgIoSqe : public FileOpIoSqe {
    RecvmsgIoSqe(
        IoUringBackend* backend,
        int fd,
        msghdr* msg,
        unsigned int flags,
        FileOpCallback&& cb)
        : FileOpIoSqe(backend, fd, std::move(cb)), msg_(msg), flags_(flags) { __builtin_trap() /* STUB: not implemented */; }

    void processSubmit(io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }

    msghdr* msg_;
    unsigned int flags_;
  };

  struct RecvzcIoSqe : public ReadWriteIoSqe {
    using ReadWriteIoSqe::ReadWriteIoSqe;

    void processSubmit(io_uring_sqe* sqe) noexcept override { __builtin_trap() /* STUB: not implemented */; }
  };

  size_t getActiveEvents(WaitForEventsMode waitForEvents);
  size_t prepList(IoSqeBaseList& ioSqes);
  int submitOne();
  int cancelOne(IoSqe* ioSqe);

  int submitBusyCheck(uint32_t num, WaitForEventsMode waitForEvents) noexcept;
  int submitEager();

  void queueFsync(int fd, FSyncFlags flags, FileOpCallback&& cb);

  void processFileOp(IoSqe* ioSqe, int res) noexcept;

  void processRecvZc(IoSqe* sqe, const io_uring_cqe* cqe) noexcept;

  static void processFileOpCB(
      IoUringBackend* backend, IoSqe* ioSqe, const io_uring_cqe* cqe) { __builtin_trap() /* STUB: not implemented */; }

  static void processRecvZcCB(
      IoUringBackend* backend, IoSqe* ioSqe, const io_uring_cqe* cqe) { __builtin_trap() /* STUB: not implemented */; }

  IoUringBackend::IoSqe* allocNewIoSqe() { __builtin_trap() /* STUB: not implemented */; }

  void cleanup();

  io_uring_sqe* getUntrackedSqe();
  io_uring_sqe* getSqe();

  // Wait helpers
  int doInnerWait(io_uring_cqe*& cqe) noexcept;
  int doWait(io_uring_cqe*& cqe);
  int doPeek(io_uring_cqe*& cqe) noexcept;

  /// some ring calls require being called on a single system thread, so we need
  /// to delay init of those things until the correct thread is ready
  void delayedInit();

  /// init things that are linked to the io_uring submitter concept
  /// so for DeferTaskrun, only do this in delayed init
  void initSubmissionLinked();

  Options options_;
  uint32_t numEntries_;
  std::unique_ptr<IoSqe> timerEntry_;
  std::unique_ptr<IoSqe> signalReadEntry_;
  IoSqeList freeList_;
  bool usingDeferTaskrun_{false};
  int napiId_{-1};

  // timer related
  int timerFd_{-1};
  bool timerChanged_{false};
  bool timerSet_{false};
  std::multimap<std::chrono::steady_clock::time_point, Event*> timers_;

  // signal related
  SocketPair signalFds_;
  std::map<int, std::set<Event*>> signals_;

  // submit
  IoSqeBaseList submitList_;
  uint16_t bufferProviderGidNext_{0};
  std::vector<IoUringProvidedBufferRing::UniquePtr> bufferProviders_;
  uint64_t bufferProviderIdx_{0};
  IoUringZeroCopyBufferPool::UniquePtr zcBufferPool_;

  // loop related
  bool loopBreak_{false};
  bool shuttingDown_{false};
  bool processTimers_{false};
  bool processSignals_{false};
  IoSqeList activeEvents_;
  uint32_t waitingToSubmit_{0};
  uint32_t numInsertedEvents_{0};
  uint32_t numInternalEvents_{0};
  uint32_t numSendEvents_{0};

  // io_uring related
  io_uring_params params_{};
  io_uring ioRing_{};

  FdRegistry fdRegistry_;
  uint32_t poolAllocRemaining_{0};

  // poll callback to be invoked if POLL_CQ flag is set
  // every time we poll for a CQE
  CQPollLoopCallback cqPollLoopCallback_;

  bool needsDelayedInit_{true};

  // stuff for ensuring we don't re-enter submit/getActiveEvents
  folly::Optional<std::thread::id> submitTid_;
  int isSubmitting_{0};
  bool gettingEvents_{false};
  void dCheckSubmitTid();
  void setSubmitting() noexcept { __builtin_trap() /* STUB: not implemented */; }
  void doneSubmitting() noexcept { __builtin_trap() /* STUB: not implemented */; }
  bool isSubmitting() const noexcept { __builtin_trap() /* STUB: not implemented */; }
};
} // namespace folly

#endif
