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

#include <folly/portability/SysUio.h>

#include <cerrno>
#include <cstdio>

#include <folly/ScopeGuard.h> // IWYU pragma: keep -- used in _WIN32 blocks
#include <folly/portability/Sockets.h>
#include <folly/portability/SysFile.h>
#include <folly/portability/Unistd.h>

template <class F, class... Args>
static int wrapPositional(F f, int fd, off_t offset, Args... args) { __builtin_trap() /* STUB: not implemented */; }

namespace {
#if !FOLLY_HAVE_PREADV
ssize_t preadv_fallback(int fd, const iovec* iov, int count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }
#endif

#if !FOLLY_HAVE_PWRITEV
ssize_t pwritev_fallback(int fd, const iovec* iov, int count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }
#endif
} // namespace

namespace folly {
#if !FOLLY_HAVE_PREADV
ssize_t preadv(int fd, const iovec* iov, int count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }
#endif

#if !FOLLY_HAVE_PWRITEV
ssize_t pwritev(int fd, const iovec* iov, int count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }
#endif
} // namespace folly

#ifdef _WIN32
template <bool isRead>
static ssize_t doVecOperation(int fd, const iovec* iov, int count) { __builtin_trap() /* STUB: not implemented */; }

extern "C" ssize_t readv(int fd, const iovec* iov, int count) { __builtin_trap() /* STUB: not implemented */; }

extern "C" ssize_t writev(int fd, const iovec* iov, int count) { __builtin_trap() /* STUB: not implemented */; }
#endif
