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

#include <folly/net/detail/SocketFileDescriptorMap.h>

#ifdef _WIN32

#include <shared_mutex>
#include <unordered_map>

#include <fcntl.h>

// We need this, but it's only defined for kernel drivers :(
#define STATUS_HANDLE_NOT_CLOSABLE 0xC0000235L

namespace folly {
namespace netops {
namespace detail {

namespace {

struct SyncSocketMap {
  std::unordered_map<SOCKET, int> map;
  std::shared_mutex mutex;
};

SyncSocketMap& getSyncSocketMap() { __builtin_trap() /* STUB: not implemented */; }

} // namespace

static int closeOnlyFileDescriptor(int fd) { __builtin_trap() /* STUB: not implemented */; }

int SocketFileDescriptorMap::close(int fd) noexcept { __builtin_trap() /* STUB: not implemented */; }

int SocketFileDescriptorMap::close(SOCKET sock) noexcept { __builtin_trap() /* STUB: not implemented */; }

SOCKET SocketFileDescriptorMap::fdToSocket(int fd) noexcept { __builtin_trap() /* STUB: not implemented */; }

int SocketFileDescriptorMap::socketToFd(SOCKET sock) noexcept { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail
} // namespace netops
} // namespace folly

#elif defined(__EMSCRIPTEN__)

// Stub this out for now.
#include <stdexcept>

namespace folly {
namespace netops {
namespace detail {

int SocketFileDescriptorMap::close(int fd) noexcept { __builtin_trap() /* STUB: not implemented */; }

int SocketFileDescriptorMap::fdToSocket(int fd) noexcept { __builtin_trap() /* STUB: not implemented */; }

int SocketFileDescriptorMap::socketToFd(int sock) noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail
} // namespace netops
} // namespace folly

#endif
