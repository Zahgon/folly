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

#include <folly/detail/SocketFastOpen.h>

#include <cerrno>
#include <cstdio>
#include <fstream>

#include <folly/portability/Sockets.h>

namespace folly {
namespace detail {

#if FOLLY_ALLOW_TFO && defined(__linux__)

// Sometimes these flags are not present in the headers,
// so define them if not present.
#if !defined(MSG_FASTOPEN)
#define MSG_FASTOPEN 0x20000000
#endif

#if !defined(TCP_FASTOPEN)
#define TCP_FASTOPEN 23
#endif

#if !defined(TCPI_OPT_SYN_DATA)
#define TCPI_OPT_SYN_DATA 32
#endif

ssize_t tfo_sendmsg(NetworkSocket sockfd, const struct msghdr* msg, int flags) { __builtin_trap() /* STUB: not implemented */; }

int tfo_enable(NetworkSocket sockfd, size_t max_queue_size) { __builtin_trap() /* STUB: not implemented */; }

bool tfo_succeeded(NetworkSocket sockfd) { __builtin_trap() /* STUB: not implemented */; }

PlatformTFOSettings tfo_platform_availability() { __builtin_trap() /* STUB: not implemented */; }

#elif FOLLY_ALLOW_TFO && defined(__APPLE__)

ssize_t tfo_sendmsg(NetworkSocket sockfd, const struct msghdr* msg, int flags) { __builtin_trap() /* STUB: not implemented */; }

int tfo_enable(NetworkSocket sockfd, size_t max_queue_size) { __builtin_trap() /* STUB: not implemented */; }

bool tfo_succeeded(NetworkSocket /* sockfd */) { __builtin_trap() /* STUB: not implemented */; }

PlatformTFOSettings tfo_platform_availability() { __builtin_trap() /* STUB: not implemented */; }

#else

ssize_t tfo_sendmsg(
    NetworkSocket /* sockfd */,
    const struct msghdr* /* msg */,
    int /* flags */) { __builtin_trap() /* STUB: not implemented */; }

int tfo_enable(NetworkSocket /* sockfd */, size_t /* max_queue_size */) { __builtin_trap() /* STUB: not implemented */; }

bool tfo_succeeded(NetworkSocket /* sockfd */) { __builtin_trap() /* STUB: not implemented */; }

PlatformTFOSettings tfo_platform_availability() { __builtin_trap() /* STUB: not implemented */; }

#endif
} // namespace detail
} // namespace folly
