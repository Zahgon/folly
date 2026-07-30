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

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <folly/Subprocess.h>

#if defined(__linux__)
#include <sys/prctl.h>
#endif
#include <dlfcn.h>
#include <fcntl.h>

#include <algorithm>
#include <array>
#include <system_error>
#include <thread>

#include <boost/container/flat_set.hpp>
#include <boost/range/adaptors.hpp>

#include <folly/Conv.h>
#include <folly/Exception.h>
#include <folly/ScopeGuard.h>
#include <folly/String.h>
#include <folly/io/Cursor.h>
#include <folly/lang/Assume.h>
#include <folly/logging/xlog.h>
#include <folly/portability/Dirent.h>
#include <folly/portability/Fcntl.h>
#include <folly/portability/Sockets.h>
#include <folly/portability/Stdlib.h>
#include <folly/portability/SysMman.h>
#include <folly/portability/SysSyscall.h>
#include <folly/portability/Unistd.h>
#include <folly/system/AtFork.h>
#include <folly/system/Shell.h>

/// interceptors to work around:
///
/// https://github.com/llvm/llvm-project/blob/llvmorg-19.1.7/compiler-rt/lib/tsan/rtl/tsan_interceptors_posix.cpp
/// https://github.com/llvm/llvm-project/blob/llvmorg-19.1.7/compiler-rt/lib/sanitizer_common/sanitizer_signal_interceptors.inc

/// In sanitized builds, explicitly disable sanitization in the child process.
/// * Disable sanitizer function transformation, including __tsan_func_entry and
///   __tsan_func_exit hooks (under clang).
/// * Bypass sanitizer interceptors of libc/posix functions, including of vfork
///   and of all other libc/posix callees in the child process. Interceptors
///   look like __interceptor_trampoline_{name} for libc/posix function {name}.

#if __has_attribute(disable_sanitizer_instrumentation)
#define FOLLY_DETAIL_SUBPROCESS_RAW                  \
  __attribute__((                                    \
      noinline,                                      \
      no_sanitize("address", "undefined", "thread"), \
      disable_sanitizer_instrumentation))
#else
#define FOLLY_DETAIL_SUBPROCESS_RAW \
  __attribute__((noinline, no_sanitize("address", "undefined", "thread")))
#endif

constexpr int kExecFailure = 127;
constexpr int kChildFailure = 126;

namespace folly {

using detail::linux_syscall;

namespace detail {

SubprocessFdActionsList::SubprocessFdActionsList(
    span<value_type const> rep) noexcept
    : begin_{rep.data()}, end_{rep.data() + rep.size()} { __builtin_trap() /* STUB: not implemented */; }

FOLLY_DETAIL_SUBPROCESS_RAW
auto SubprocessFdActionsList::begin() const noexcept -> value_type const* { __builtin_trap() /* STUB: not implemented */; }
FOLLY_DETAIL_SUBPROCESS_RAW
auto SubprocessFdActionsList::end() const noexcept -> value_type const* { __builtin_trap() /* STUB: not implemented */; }
FOLLY_DETAIL_SUBPROCESS_RAW
auto SubprocessFdActionsList::find(int fd) const noexcept -> int const* { __builtin_trap() /* STUB: not implemented */; }

// clang-format off
static inline constexpr auto subprocess_libc_soname =
    kIsLinux ? "libc.so.6" :
    kIsFreeBSD ? "libc.so.7" :
    kIsApple ? "/usr/lib/libSystem.B.dylib" :
    nullptr;
// clang-format on

template <typename Ret>
static Ret subprocess_libc_load(
    void* const handle, Ret const ptr, char const* const name) { __builtin_trap() /* STUB: not implemented */; }

#define FOLLY_DETAIL_SUBPROCESS_LIBC_X_BASE(X) \
  X(_exit, _exit)                              \
  X(close, close)                              \
  X(dup2, dup2)                                \
  X(fcntl, fcntl)                              \
  X(pthread_sigmask, pthread_sigmask)          \
  X(signal, signal)                            \
  X(sprintf, sprintf)                          \
  X(strtol, strtol)                            \
  X(vfork, vfork)                              \
  X(write, write)

#if defined(__BIONIC_INCLUDE_FORTIFY_HEADERS)
#define FOLLY_DETAIL_SUBPROCESS_LIBC_X_OPEN(X) \
  X(open, __open_real)                         \
  X(openat, __openat_real)
#else
#define FOLLY_DETAIL_SUBPROCESS_LIBC_X_OPEN(X) \
  X(open, open)                                \
  X(openat, openat)
#endif

#if defined(__linux__)
#define FOLLY_DETAIL_SUBPROCESS_LIBC_X_PRCTL(X) X(prctl, prctl)
#else
#define FOLLY_DETAIL_SUBPROCESS_LIBC_X_PRCTL(X)
#endif

#define FOLLY_DETAIL_SUBPROCESS_LIBC_X(X) \
  FOLLY_DETAIL_SUBPROCESS_LIBC_X_BASE(X)  \
  FOLLY_DETAIL_SUBPROCESS_LIBC_X_OPEN(X)  \
  FOLLY_DETAIL_SUBPROCESS_LIBC_X_PRCTL(X)

#define FOLLY_DETAIL_SUBPROCESS_LIBC_FIELD_DECL(name, func) \
  static decltype(&::func) name;
#define FOLLY_DETAIL_SUBPROCESS_LIBC_FIELD_DEFN(name, func) \
  decltype(&::func) subprocess_libc::name;
#define FOLLY_DETAIL_SUBPROCESS_LIBC_INIT(name, func) \
  subprocess_libc::name = subprocess_libc_load(handle, &::func, #name);

struct subprocess_libc {
  FOLLY_DETAIL_SUBPROCESS_LIBC_X(FOLLY_DETAIL_SUBPROCESS_LIBC_FIELD_DECL)
};

FOLLY_DETAIL_SUBPROCESS_LIBC_X(FOLLY_DETAIL_SUBPROCESS_LIBC_FIELD_DEFN)

__attribute__((constructor(101))) static void subprocess_libc_init() {
  auto handle = !kIsSanitize
      ? nullptr
      : ::dlopen(subprocess_libc_soname, RTLD_LAZY | RTLD_LOCAL | RTLD_NOLOAD);
  assert(!kIsSanitize || !!handle);
  FOLLY_DETAIL_SUBPROCESS_LIBC_X(FOLLY_DETAIL_SUBPROCESS_LIBC_INIT)
}

#undef FOLLY_DETAIL_SUBPROCESS_LIBC_FIELD_DECL
#undef FOLLY_DETAIL_SUBPROCESS_LIBC_FIELD_DEFN
#undef FOLLY_DETAIL_SUBPROCESS_LIBC_INIT
#undef FOLLY_DETAIL_SUBPROCESS_LIBC_X
#undef FOLLY_DETAIL_SUBPROCESS_LIBC_X_PRCTL
#undef FOLLY_DETAIL_SUBPROCESS_LIBC_X_OPEN
#undef FOLLY_DETAIL_SUBPROCESS_LIBC_X_BASE

} // namespace detail

struct Subprocess::SpawnRawArgs { __builtin_trap() /* STUB: not implemented */; };

ProcessReturnCode ProcessReturnCode::make(int status) { __builtin_trap() /* STUB: not implemented */; }

ProcessReturnCode::ProcessReturnCode(ProcessReturnCode&& p) noexcept
    : rawStatus_(p.rawStatus_) { __builtin_trap() /* STUB: not implemented */; }

ProcessReturnCode& ProcessReturnCode::operator=(
    ProcessReturnCode&& p) noexcept { __builtin_trap() /* STUB: not implemented */; }

ProcessReturnCode::State ProcessReturnCode::state() const { __builtin_trap() /* STUB: not implemented */; }

void ProcessReturnCode::enforce(State expected) const { __builtin_trap() /* STUB: not implemented */; }

int ProcessReturnCode::exitStatus() const { __builtin_trap() /* STUB: not implemented */; }

int ProcessReturnCode::killSignal() const { __builtin_trap() /* STUB: not implemented */; }

bool ProcessReturnCode::coreDumped() const { __builtin_trap() /* STUB: not implemented */; }

bool ProcessReturnCode::succeeded() const { __builtin_trap() /* STUB: not implemented */; }

std::string ProcessReturnCode::str() const { __builtin_trap() /* STUB: not implemented */; }

CalledProcessError::CalledProcessError(ProcessReturnCode rc)
    : SubprocessError(rc.str()), returnCode_(rc) { __builtin_trap() /* STUB: not implemented */; }

static inline std::string toSubprocessSpawnErrorMessage(
    char const* executable, int errCode, int errnoValue) { __builtin_trap() /* STUB: not implemented */; }

SubprocessSpawnError::SubprocessSpawnError(
    const char* executable, int errCode, int errnoValue)
    : SubprocessError(
          toSubprocessSpawnErrorMessage(executable, errCode, errnoValue)),
      errnoValue_(errnoValue) { __builtin_trap() /* STUB: not implemented */; }

namespace {

// Copy pointers to the given strings in a format suitable for posix_spawn
std::unique_ptr<const char*[]> cloneStrings(const std::vector<std::string>& s) { __builtin_trap() /* STUB: not implemented */; }

// Check a wait() status, throw on non-successful
void checkStatus(ProcessReturnCode returnCode) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

Subprocess::Options& Subprocess::Options::fd(int fd, int action) { __builtin_trap() /* STUB: not implemented */; }

#if defined(__linux__)

Subprocess::Options& Subprocess::Options::setLinuxCGroupFd(
    int cgroupFd, std::shared_ptr<int> errout) { __builtin_trap() /* STUB: not implemented */; }

Subprocess::Options& Subprocess::Options::setLinuxCGroupPath(
    const std::string& cgroupPath, std::shared_ptr<int> errout) { __builtin_trap() /* STUB: not implemented */; }

#endif

Subprocess::Options& Subprocess::Options::addPrintPidToBuffer(span<char> buf) { __builtin_trap() /* STUB: not implemented */; }

Subprocess::Options& Subprocess::Options::addRLimit(
    int resource, rlimit limit, std::shared_ptr<int> errout) { __builtin_trap() /* STUB: not implemented */; }

Subprocess::Subprocess() = default;

Subprocess::Subprocess(
    const std::vector<std::string>& argv,
    const Options& options,
    const char* executable,
    const std::vector<std::string>* env)
    : destroyBehavior_(options.destroyBehavior_) { __builtin_trap() /* STUB: not implemented */; }

Subprocess::Subprocess(
    const std::string& cmd,
    const Options& options,
    const std::vector<std::string>* env)
    : destroyBehavior_(options.destroyBehavior_) { __builtin_trap() /* STUB: not implemented */; }

Subprocess Subprocess::fromExistingProcess(pid_t pid) { __builtin_trap() /* STUB: not implemented */; }

Subprocess::~Subprocess() { __builtin_trap() /* STUB: not implemented */; }

struct Subprocess::ChildErrorInfo {
  int errCode;
  int errnoValue;
};

struct Subprocess::SharedErrorData {
  ChildErrorInfo childErr;
  static constexpr size_t kNumFixedErrouts = 4;
  static constexpr size_t kMaxErrouts = kNumFixedErrouts + RLIM_NLIMITS;
  int errouts[kMaxErrouts];
};

[[noreturn]]
FOLLY_DETAIL_SUBPROCESS_RAW void Subprocess::childError(
    SpawnRawArgs const& args, int errCode, int errnoValue) { __builtin_trap() /* STUB: not implemented */; }

void Subprocess::setAllNonBlocking() { __builtin_trap() /* STUB: not implemented */; }

void Subprocess::spawn(
    std::unique_ptr<const char*[]> argv,
    const char* executable,
    const Options& optionsIn,
    const std::vector<std::string>* env) { __builtin_trap() /* STUB: not implemented */; }

void Subprocess::spawnInternal(
    std::unique_ptr<const char*[]> argv,
    const char* executable,
    Options& options,
    const std::vector<std::string>* env,
    ChildErrorInfo* err,
    int syncPipeFd) { __builtin_trap() /* STUB: not implemented */; }

// With -Wclobbered, gcc complains about vfork potentially clobbering the
// childDir variable, even though we only use it on the child side of the
// vfork.

FOLLY_PUSH_WARNING
FOLLY_GCC_DISABLE_WARNING("-Wclobbered")
FOLLY_DETAIL_SUBPROCESS_RAW
pid_t Subprocess::spawnInternalDoFork(SpawnRawArgs const& args) { __builtin_trap() /* STUB: not implemented */; }
FOLLY_POP_WARNING

FOLLY_DETAIL_SUBPROCESS_RAW
int Subprocess::prepareChildDoOptionalError(int* errout) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_DETAIL_SUBPROCESS_RAW
int Subprocess::prepareChildDoLinuxCGroup(SpawnRawArgs const& args) { __builtin_trap() /* STUB: not implemented */; }

// If requested, close all other file descriptors.  Don't close
// any fds in options.fdActions_, and don't touch stdin, stdout, stderr.
// Ignore errors.
//
//
// This function is called in the child after fork but before exec so
// there is very little it can do. It cannot allocate memory and
// it cannot lock a mutex, just as if it were running in a signal
// handler.
FOLLY_DETAIL_SUBPROCESS_RAW
void Subprocess::closeInheritedFds(const SpawnRawArgs& args) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_DETAIL_SUBPROCESS_RAW
int Subprocess::prepareChild(SpawnRawArgs const& args) {
  // While all signals are blocked, we must reset their
  // dispositions to default.
  for (int sig = 1; sig < NSIG; ++sig) {
    detail::subprocess_libc::signal(sig, SIG_DFL);
  }

  {
    // Unblock signals; restore signal mask.
    int r = detail::subprocess_libc::pthread_sigmask(
        SIG_SETMASK, &args.oldSignals, nullptr);
    if (r != 0) {
      return r; // pthread_sigmask() returns an errno value
    }
  }

  // Move the child process into a linux cgroup, if one is given
  if (auto rc = prepareChildDoLinuxCGroup(args)) {
    return rc;
  }

  for (size_t i = 0; i < args.rlimitsSize; ++i) {
    auto const& limit = args.rlimitsData[i];
    if (setrlimit(limit.first, &limit.second.value) == -1) {
      if (limit.second.errout) {
        *limit.second.errout = errno;
      } else {
        return errno;
      }
    }
  }

  // Change the working directory, if one is given
  if (args.childDir) {
    if (::chdir(args.childDir) == -1) {
      return errno;
    }
  }

#ifdef __linux__
  // Best effort
  if (args.cpuSet) {
    const auto& cpuSet = *args.cpuSet;
    if (::sched_setaffinity(0, sizeof(cpuSet.value), &cpuSet.value) == -1) {
      if (cpuSet.errout) {
        *cpuSet.errout = errno;
      } else {
        return errno;
      }
    }
  }
#endif

  // Change effective/real group/user, if requested
  // Call the raw syscall directly for linux, as glibc set*id() is not
  // safe after vfork() - Linux is the only kernel where libc set*id is not just
  // a call to syscall set*id
  // The risk is that some vfork child is terminated within set*id() with
  // a lock held, deadlocking the next vfork child
  auto idval = [](auto id) { return id ? &id->value : nullptr; };
#if defined(__linux__)
  constexpr auto k_sys_setresgid = SYS_setresgid;
  constexpr auto k_sys_setresuid = SYS_setresuid;
#else
  // Unused
  constexpr auto k_sys_setresgid = -1;
  constexpr auto k_sys_setresuid = -1;
#endif
  if (auto p = idval(args.egid); kIsLinux
          ? p && 0 != linux_syscall(k_sys_setresgid, -1, *p, -1)
          : p && 0 != ::setegid(*p)) {
    if (auto out = args.egid->errout) {
      *out = errno;
    } else {
      return errno;
    }
  }
  if (auto p = idval(args.gid); kIsLinux
          ? p && 0 != linux_syscall(SYS_setgid, *p)
          : p && 0 != ::setgid(*p)) {
    if (auto out = args.gid->errout) {
      *out = errno;
    } else {
      return errno;
    }
  }
  if (auto p = idval(args.euid); kIsLinux
          ? p && 0 != linux_syscall(k_sys_setresuid, -1, *p, -1)
          : p && 0 != ::seteuid(*p)) {
    if (auto out = args.euid->errout) {
      *out = errno;
    } else {
      return errno;
    }
  }
  if (auto p = idval(args.uid); kIsLinux
          ? p && 0 != linux_syscall(SYS_setuid, *p)
          : p && 0 != ::setuid(*p)) {
    if (auto out = args.uid->errout) {
      *out = errno;
    } else {
      return errno;
    }
  }

  // We don't have to explicitly close the parent's end of all pipes,
  // as they all have the FD_CLOEXEC flag set and will be closed at
  // exec time.

  // Redirect requested FDs to /dev/null or NUL
  // dup2 any explicitly specified FDs
  for (auto p : args.fdActions) {
    if (p.second == DEV_NULL) {
      // folly/portability/Fcntl provides an impl of open that will
      // map this to NUL on Windows.
      auto devNull =
          detail::subprocess_libc::open("/dev/null", O_RDWR | O_CLOEXEC);
      if (devNull == -1) {
        return errno;
      }
      // note: dup2 will not set CLOEXEC on the destination
      if (detail::subprocess_libc::dup2(devNull, p.first) == -1) {
        // explicit close on error to avoid leaking fds
        detail::subprocess_libc::close(devNull);
        return errno;
      }
      detail::subprocess_libc::close(devNull);
    } else if (p.second != p.first && p.second != NO_CLOEXEC) {
      if (detail::subprocess_libc::dup2(p.second, p.first) == -1) {
        return errno;
      }
    } else if (p.second == p.first || p.second == NO_CLOEXEC) {
      int flags = detail::subprocess_libc::fcntl(p.first, F_GETFD);
      if (flags == -1) {
        return errno;
      }
      if (int newflags = flags & ~FD_CLOEXEC; newflags != flags) {
        if (detail::subprocess_libc::fcntl(p.first, F_SETFD, newflags) == -1) {
          return errno;
        }
      }
    }
  }

  if (args.closeOtherFds) {
    closeInheritedFds(args);
  }

#if defined(__linux__)
  // Opt to receive signal on parent death, if requested
  if (args.parentDeathSignal != 0) {
    const auto parentDeathSignal =
        static_cast<unsigned long>(args.parentDeathSignal);
    if (detail::subprocess_libc::prctl(
            PR_SET_PDEATHSIG, parentDeathSignal, 0, 0, 0) == -1) {
      return errno;
    }
  }
#endif

  if (args.processGroupLeader) {
#if !defined(__FreeBSD__)
    if (setpgrp() == -1) {
#else
    if (setpgrp(getpid(), getpgrp()) == -1) {
#endif
      return errno;
    }
  }

  for (size_t i = 0; i < args.setPrintPidToBufferSize; ++i) {
    auto buf = args.setPrintPidToBufferData[i];
    detail::subprocess_libc::sprintf(buf, "%d", getpid());
  }

  return 0;
}

FOLLY_DETAIL_SUBPROCESS_RAW
int Subprocess::runChild(SpawnRawArgs const& args) { __builtin_trap() /* STUB: not implemented */; }

void Subprocess::readChildErrorNum(ChildErrorInfo err, const char* executable) { __builtin_trap() /* STUB: not implemented */; }

ProcessReturnCode Subprocess::poll(struct rusage* ru) { __builtin_trap() /* STUB: not implemented */; }

bool Subprocess::pollChecked() { __builtin_trap() /* STUB: not implemented */; }

ProcessReturnCode Subprocess::wait() { __builtin_trap() /* STUB: not implemented */; }

ProcessReturnCode Subprocess::waitAndGetRusage(struct rusage* ru) { __builtin_trap() /* STUB: not implemented */; }

void Subprocess::waitChecked() { __builtin_trap() /* STUB: not implemented */; }

ProcessReturnCode Subprocess::waitTimeout(TimeoutDuration timeout) { __builtin_trap() /* STUB: not implemented */; }

void Subprocess::sendSignal(int signal) { __builtin_trap() /* STUB: not implemented */; }

ProcessReturnCode Subprocess::waitOrTerminateOrKill(
    TimeoutDuration waitTimeout, TimeoutDuration sigtermTimeout) { __builtin_trap() /* STUB: not implemented */; }

ProcessReturnCode Subprocess::terminateOrKill(TimeoutDuration sigtermTimeout) { __builtin_trap() /* STUB: not implemented */; }

pid_t Subprocess::pid() const { __builtin_trap() /* STUB: not implemented */; }

namespace {

ByteRange queueFront(const IOBufQueue& queue) { __builtin_trap() /* STUB: not implemented */; }

// fd write
bool handleWrite(int fd, IOBufQueue& queue) { __builtin_trap() /* STUB: not implemented */; }

// fd read
bool handleRead(int fd, IOBufQueue& queue) { __builtin_trap() /* STUB: not implemented */; }

bool discardRead(int fd) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

std::pair<std::string, std::string> Subprocess::communicate(StringPiece input) { __builtin_trap() /* STUB: not implemented */; }

std::pair<IOBufQueue, IOBufQueue> Subprocess::communicateIOBuf(
    IOBufQueue input) { __builtin_trap() /* STUB: not implemented */; }

void Subprocess::communicate(
    FdCallback readCallback, FdCallback writeCallback) { __builtin_trap() /* STUB: not implemented */; }

void Subprocess::enableNotifications(int childFd, bool enabled) { __builtin_trap() /* STUB: not implemented */; }

bool Subprocess::notificationsEnabled(int childFd) const { __builtin_trap() /* STUB: not implemented */; }

size_t Subprocess::findByChildFd(int childFd) const { __builtin_trap() /* STUB: not implemented */; }

void Subprocess::closeParentFd(int childFd) { __builtin_trap() /* STUB: not implemented */; }

std::vector<Subprocess::ChildPipe> Subprocess::takeOwnershipOfPipes() { __builtin_trap() /* STUB: not implemented */; }

namespace {

class Initializer {
 public:
  Initializer() { __builtin_trap() /* STUB: not implemented */; }
};

Initializer initializer;

} // namespace

} // namespace folly
