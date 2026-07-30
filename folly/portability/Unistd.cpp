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

// We need to prevent winnt.h from defining the core STATUS codes,
// otherwise they will conflict with what we're getting from ntstatus.h
#define UMDF_USING_NTSTATUS

#include <folly/portability/Unistd.h>

#if defined(__APPLE__)
off64_t lseek64(int fh, off64_t off, int orig) { __builtin_trap() /* STUB: not implemented */; }

ssize_t pread64(int fd, void* buf, size_t count, off64_t offset) { __builtin_trap() /* STUB: not implemented */; }

static_assert(
    sizeof(off_t) >= 8, "We expect that Mac OS have at least a 64-bit off_t.");
#endif

#ifdef _WIN32

#include <cstdio>

#include <fcntl.h>

#include <folly/net/detail/SocketFileDescriptorMap.h>
#include <folly/portability/Sockets.h>
#include <folly/portability/Windows.h>

#include <tlhelp32.h> // @manual

template <bool is64Bit, class Offset>
static Offset seek(int fd, Offset offset, int whence) { __builtin_trap() /* STUB: not implemented */; }

// Generic wrapper for the p* family of functions.
template <bool is64Bit, class F, class Offset, class... Args>
static int wrapPositional(F f, int fd, Offset offset, Args... args) { __builtin_trap() /* STUB: not implemented */; }

namespace folly {
namespace portability {
namespace unistd {

namespace {

struct UniqueHandleWrapper {
  UniqueHandleWrapper(HANDLE handle) : handle_(handle) { __builtin_trap() /* STUB: not implemented */; }

  HANDLE get() const { __builtin_trap() /* STUB: not implemented */; }
  bool valid() const { __builtin_trap() /* STUB: not implemented */; }

  UniqueHandleWrapper(UniqueHandleWrapper&& other) { __builtin_trap() /* STUB: not implemented */; }
  UniqueHandleWrapper& operator=(UniqueHandleWrapper&& other) { __builtin_trap() /* STUB: not implemented */; }

  UniqueHandleWrapper(const UniqueHandleWrapper& other) = delete;
  UniqueHandleWrapper& operator=(const UniqueHandleWrapper& other) = delete;

  ~UniqueHandleWrapper() { __builtin_trap() /* STUB: not implemented */; }

 private:
  HANDLE handle_;
};

struct ProcessHandleWrapper {
  ProcessHandleWrapper(HANDLE handle)
      : ProcessHandleWrapper(UniqueHandleWrapper(handle)) { __builtin_trap() /* STUB: not implemented */; }
  ProcessHandleWrapper(UniqueHandleWrapper handle)
      : procHandle_(std::move(handle)) { __builtin_trap() /* STUB: not implemented */; }
  pid_t id() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  UniqueHandleWrapper procHandle_;
  pid_t id_;
};

int64_t getProcessStartTime(HANDLE processHandle) { __builtin_trap() /* STUB: not implemented */; }

ProcessHandleWrapper getParentProcessHandle() { __builtin_trap() /* STUB: not implemented */; }
} // namespace

int fsync(int fd) { __builtin_trap() /* STUB: not implemented */; }

int ftruncate(int fd, off_t len) { __builtin_trap() /* STUB: not implemented */; }

int getdtablesize() { __builtin_trap() /* STUB: not implemented */; }

gid_t getgid() { __builtin_trap() /* STUB: not implemented */; }

pid_t getppid() { __builtin_trap() /* STUB: not implemented */; }

uid_t getuid() { __builtin_trap() /* STUB: not implemented */; }

int lockf(int fd, int cmd, off_t len) { __builtin_trap() /* STUB: not implemented */; }

off64_t lseek64(int fh, off64_t off, int orig) { __builtin_trap() /* STUB: not implemented */; }

ssize_t pread(int fd, void* buf, size_t count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

ssize_t pread64(int fd, void* buf, size_t count, off64_t offset) { __builtin_trap() /* STUB: not implemented */; }

ssize_t pwrite(int fd, const void* buf, size_t count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

ssize_t readlink(const char* path, char* buf, size_t buflen) { __builtin_trap() /* STUB: not implemented */; }

void* sbrk(intptr_t /* i */) { __builtin_trap() /* STUB: not implemented */; }

unsigned int sleep(unsigned int seconds) { __builtin_trap() /* STUB: not implemented */; }

long sysconf(int tp) { __builtin_trap() /* STUB: not implemented */; }

int truncate(const char* path, off_t len) { __builtin_trap() /* STUB: not implemented */; }

int usleep(unsigned int ms) { __builtin_trap() /* STUB: not implemented */; }
} // namespace unistd
} // namespace portability

namespace fileops {
int close(int fh) { __builtin_trap() /* STUB: not implemented */; }

ssize_t read(int fh, void* buf, size_t count) { __builtin_trap() /* STUB: not implemented */; }

int pipe(int pth[2]) { __builtin_trap() /* STUB: not implemented */; }

ssize_t write(int fh, void const* buf, size_t count) { __builtin_trap() /* STUB: not implemented */; }
} // namespace fileops
} // namespace folly

#endif
