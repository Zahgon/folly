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

#include <folly/portability/Sockets.h>

#ifdef _MSC_VER

#include <errno.h>
#include <fcntl.h>

#include <MSWSock.h> // @manual

#include <folly/ScopeGuard.h>
#include <folly/net/NetworkSocket.h>
#include <folly/net/detail/SocketFileDescriptorMap.h>

namespace folly {
namespace portability {
namespace sockets {

namespace {
int network_socket_to_fd(NetworkSocket sock) { __builtin_trap() /* STUB: not implemented */; }

NetworkSocket fd_to_network_socket(int fd) { __builtin_trap() /* STUB: not implemented */; }
} // namespace

bool is_fh_socket(int fh) { __builtin_trap() /* STUB: not implemented */; }

SOCKET fd_to_socket(int fd) { __builtin_trap() /* STUB: not implemented */; }

int socket_to_fd(SOCKET s) { __builtin_trap() /* STUB: not implemented */; }

template <class R, class F, class... Args>
static R wrapSocketFunction(F f, int s, Args... args) { __builtin_trap() /* STUB: not implemented */; }

int accept(int s, struct sockaddr* addr, socklen_t* addrlen) { __builtin_trap() /* STUB: not implemented */; }

int bind(int s, const struct sockaddr* name, socklen_t namelen) { __builtin_trap() /* STUB: not implemented */; }

int connect(int s, const struct sockaddr* name, socklen_t namelen) { __builtin_trap() /* STUB: not implemented */; }

int getpeername(int s, struct sockaddr* name, socklen_t* namelen) { __builtin_trap() /* STUB: not implemented */; }

int getsockname(int s, struct sockaddr* name, socklen_t* namelen) { __builtin_trap() /* STUB: not implemented */; }

int getsockopt(int s, int level, int optname, char* optval, socklen_t* optlen) { __builtin_trap() /* STUB: not implemented */; }

int getsockopt(int s, int level, int optname, void* optval, socklen_t* optlen) { __builtin_trap() /* STUB: not implemented */; }

int inet_aton(const char* cp, struct in_addr* inp) { __builtin_trap() /* STUB: not implemented */; }

const char* inet_ntop(int af, const void* src, char* dst, socklen_t size) { __builtin_trap() /* STUB: not implemented */; }

int listen(int s, int backlog) { __builtin_trap() /* STUB: not implemented */; }

int poll(struct pollfd fds[], nfds_t nfds, int timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t recv(int s, void* buf, size_t len, int flags) { __builtin_trap() /* STUB: not implemented */; }

ssize_t recv(int s, char* buf, int len, int flags) { __builtin_trap() /* STUB: not implemented */; }

ssize_t recv(int s, void* buf, int len, int flags) { __builtin_trap() /* STUB: not implemented */; }

ssize_t recvfrom(
    int s,
    void* buf,
    size_t len,
    int flags,
    struct sockaddr* from,
    socklen_t* fromlen) { __builtin_trap() /* STUB: not implemented */; }

ssize_t recvfrom(
    int s,
    char* buf,
    int len,
    int flags,
    struct sockaddr* from,
    socklen_t* fromlen) { __builtin_trap() /* STUB: not implemented */; }

ssize_t recvfrom(
    int s,
    void* buf,
    int len,
    int flags,
    struct sockaddr* from,
    socklen_t* fromlen) { __builtin_trap() /* STUB: not implemented */; }

ssize_t recvmsg(int s, struct msghdr* message, int flags) { __builtin_trap() /* STUB: not implemented */; }

ssize_t send(int s, const void* buf, size_t len, int flags) { __builtin_trap() /* STUB: not implemented */; }

ssize_t send(int s, const char* buf, int len, int flags) { __builtin_trap() /* STUB: not implemented */; }

ssize_t send(int s, const void* buf, int len, int flags) { __builtin_trap() /* STUB: not implemented */; }

ssize_t sendmsg(int s, const struct msghdr* message, int flags) { __builtin_trap() /* STUB: not implemented */; }

ssize_t sendto(
    int s,
    const void* buf,
    size_t len,
    int flags,
    const sockaddr* to,
    socklen_t tolen) { __builtin_trap() /* STUB: not implemented */; }

ssize_t sendto(
    int s,
    const char* buf,
    int len,
    int flags,
    const sockaddr* to,
    socklen_t tolen) { __builtin_trap() /* STUB: not implemented */; }

ssize_t sendto(
    int s,
    const void* buf,
    int len,
    int flags,
    const sockaddr* to,
    socklen_t tolen) { __builtin_trap() /* STUB: not implemented */; }

int setsockopt(
    int s, int level, int optname, const void* optval, socklen_t optlen) { __builtin_trap() /* STUB: not implemented */; }

int setsockopt(
    int s, int level, int optname, const char* optval, socklen_t optlen) { __builtin_trap() /* STUB: not implemented */; }

int shutdown(int s, int how) { __builtin_trap() /* STUB: not implemented */; }

int socket(int af, int type, int protocol) { __builtin_trap() /* STUB: not implemented */; }

int socketpair(int domain, int type, int protocol, int sv[2]) { __builtin_trap() /* STUB: not implemented */; }
} // namespace sockets
} // namespace portability
} // namespace folly
#endif
