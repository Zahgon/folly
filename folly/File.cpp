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

#include <folly/File.h>

#include <folly/Exception.h>
#include <folly/FileUtil.h>
#ifdef _WIN32
#include <folly/ScopeGuard.h>
#else
#include <folly/portability/Filesystem.h>
#endif
#include <folly/portability/Fcntl.h>
#include <folly/portability/FmtCompile.h>
#include <folly/portability/SysFile.h>
#include <folly/portability/Unistd.h>

#include <system_error>

#include <glog/logging.h>

namespace folly {

File::File(int fd, bool ownsFd) noexcept : fd_(fd), ownsFd_(ownsFd) { __builtin_trap() /* STUB: not implemented */; }

File::File(const char* name, int flags, mode_t mode)
    : fd_(fileops::open(name, flags, mode)), ownsFd_(false) { __builtin_trap() /* STUB: not implemented */; }

File::File(const std::string& name, int flags, mode_t mode)
    : File(name.c_str(), flags, mode) { __builtin_trap() /* STUB: not implemented */; }

File::File(StringPiece name, int flags, mode_t mode)
    : File(name.str(), flags, mode) { __builtin_trap() /* STUB: not implemented */; }

File::File(File&& other) noexcept : fd_(other.fd_), ownsFd_(other.ownsFd_) { __builtin_trap() /* STUB: not implemented */; }

File& File::operator=(File&& other) { __builtin_trap() /* STUB: not implemented */; }

File::~File() { __builtin_trap() /* STUB: not implemented */; }

/* static */ File File::temporary() { __builtin_trap() /* STUB: not implemented */; }

int File::release() noexcept { __builtin_trap() /* STUB: not implemented */; }

void File::swap(File& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

void swap(File& a, File& b) noexcept { __builtin_trap() /* STUB: not implemented */; }

File File::dup() const { __builtin_trap() /* STUB: not implemented */; }

File File::dupCloseOnExec() const { __builtin_trap() /* STUB: not implemented */; }

void File::close() { __builtin_trap() /* STUB: not implemented */; }

bool File::closeNoThrow() { __builtin_trap() /* STUB: not implemented */; }

void File::lock() { __builtin_trap() /* STUB: not implemented */; }
bool File::try_lock() { __builtin_trap() /* STUB: not implemented */; }
void File::lock_shared() { __builtin_trap() /* STUB: not implemented */; }
bool File::try_lock_shared() { __builtin_trap() /* STUB: not implemented */; }

void File::doLock(int op) { __builtin_trap() /* STUB: not implemented */; }

bool File::doTryLock(int op) { __builtin_trap() /* STUB: not implemented */; }

void File::unlock() { __builtin_trap() /* STUB: not implemented */; }
void File::unlock_shared() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
