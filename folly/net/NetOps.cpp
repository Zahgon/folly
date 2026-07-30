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

#include <folly/net/NetOps.h>

#include <fcntl.h>
#include <cerrno>

#ifdef __EMSCRIPTEN__
#include <cassert>
#endif

#include <cstddef>
#include <stdexcept> // IWYU pragma: keep -- used in __EMSCRIPTEN__ blocks

#include <folly/CPortability.h>
#include <folly/ScopeGuard.h> // IWYU pragma: keep -- used in _WIN32 blocks
#include <folly/Utility.h>
#include <folly/net/detail/SocketFileDescriptorMap.h>

#ifdef _WIN32
#include <MSWSock.h> // @manual
#endif

#if (defined(__linux__) && !defined(__ANDROID__)) ||                       \
    (defined(__ANDROID__) && __ANDROID_API__ >= 21 /* released 2014 */) || \
    defined(__FreeBSD__) || defined(__SGX__) || defined(__EMSCRIPTEN__)
static_assert(folly::to_bool(::recvmmsg));
static_assert(folly::to_bool(::sendmmsg));
#else
static int (*recvmmsg)(...) = nullptr;
static int (*sendmmsg)(...) = nullptr;
#endif

namespace folly {
namespace netops {

namespace {
#ifdef _WIN32
// WSA has to be explicitly initialized.
static struct WinSockInit {
  WinSockInit() { __builtin_trap() /* STUB: not implemented */; }
  ~WinSockInit() { __builtin_trap() /* STUB: not implemented */; }
} winsockInit;

static int wsa_error_translator_base(
    NetworkSocket, intptr_t, intptr_t, int wsaErr) { __builtin_trap() /* STUB: not implemented */; }

wsa_error_translator_ptr wsa_error_translator = wsa_error_translator_base;

#define translate_wsa_error(e, s, f, r) \
  wsa_error_translator(                 \
      s, reinterpret_cast<intptr_t>(f), static_cast<intptr_t>(r), e)

#endif

template <class R, class F, class... Args>
static R wrapSocketFunction(F f, NetworkSocket s, Args... args) { __builtin_trap() /* STUB: not implemented */; }
} // namespace

#ifdef _WIN32
void set_wsa_error_translator(
    wsa_error_translator_ptr translator,
    wsa_error_translator_ptr* previousOut) { __builtin_trap() /* STUB: not implemented */; }
#endif

NetworkSocket accept(NetworkSocket s, sockaddr* addr, socklen_t* addrlen) { __builtin_trap() /* STUB: not implemented */; }

int bind(NetworkSocket s, const sockaddr* name, socklen_t namelen) { __builtin_trap() /* STUB: not implemented */; }

int close(NetworkSocket s) { __builtin_trap() /* STUB: not implemented */; }

int connect(NetworkSocket s, const sockaddr* name, socklen_t namelen) { __builtin_trap() /* STUB: not implemented */; }

int getpeername(NetworkSocket s, sockaddr* name, socklen_t* namelen) { __builtin_trap() /* STUB: not implemented */; }

int getsockname(NetworkSocket s, sockaddr* name, socklen_t* namelen) { __builtin_trap() /* STUB: not implemented */; }

int getsockopt(
    NetworkSocket s, int level, int optname, void* optval, socklen_t* optlen) { __builtin_trap() /* STUB: not implemented */; }

int inet_aton(const char* cp, in_addr* inp) { __builtin_trap() /* STUB: not implemented */; }

int listen(NetworkSocket s, int backlog) { __builtin_trap() /* STUB: not implemented */; }

int poll(PollDescriptor fds[], nfds_t nfds, int timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t recv(NetworkSocket s, void* buf, size_t len, int flags) { __builtin_trap() /* STUB: not implemented */; }

#ifdef _WIN32
ssize_t wsaRecvMesg(NetworkSocket s, WSAMSG* wsaMsg) { __builtin_trap() /* STUB: not implemented */; }
#endif

ssize_t recvfrom(
    NetworkSocket s,
    void* buf,
    size_t len,
    int flags,
    sockaddr* from,
    socklen_t* fromlen) { __builtin_trap() /* STUB: not implemented */; }

ssize_t recvmsg(NetworkSocket s, msghdr* message, int flags) { __builtin_trap() /* STUB: not implemented */; }

int recvmmsg(
    NetworkSocket s,
    mmsghdr* msgvec,
    unsigned int vlen,
    unsigned int flags,
    timespec* timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t send(NetworkSocket s, const void* buf, size_t len, int flags) { __builtin_trap() /* STUB: not implemented */; }

#ifdef _WIN32
static ssize_t fakeSendmsg(
    [[maybe_unused]] NetworkSocket socket,
    [[maybe_unused]] const msghdr* message) { __builtin_trap() /* STUB: not implemented */; }
#endif

#ifdef _WIN32
[[maybe_unused]] ssize_t wsaSendMsgDirect(
    [[maybe_unused]] NetworkSocket socket, [[maybe_unused]] WSAMSG* msg) { __builtin_trap() /* STUB: not implemented */; }
#endif

#ifdef _WIN32
static ssize_t wsaSendMsg(
    [[maybe_unused]] NetworkSocket socket,
    [[maybe_unused]] const msghdr* message,
    [[maybe_unused]] int flags) { __builtin_trap() /* STUB: not implemented */; }
#endif

ssize_t sendmsg(NetworkSocket socket, const msghdr* message, int flags) { __builtin_trap() /* STUB: not implemented */; }

int sendmmsg(
    NetworkSocket socket, mmsghdr* msgvec, unsigned int vlen, int flags) { __builtin_trap() /* STUB: not implemented */; }

ssize_t sendto(
    NetworkSocket s,
    const void* buf,
    size_t len,
    int flags,
    const sockaddr* to,
    socklen_t tolen) { __builtin_trap() /* STUB: not implemented */; }

int setsockopt(
    NetworkSocket s,
    int level,
    int optname,
    const void* optval,
    socklen_t optlen) { __builtin_trap() /* STUB: not implemented */; }

int shutdown(NetworkSocket s, int how) { __builtin_trap() /* STUB: not implemented */; }

NetworkSocket socket(int af, int type, int protocol) { __builtin_trap() /* STUB: not implemented */; }

#ifdef _WIN32

//  adapted from like code in libevent, itself adapted from like code in tor
//
//  from: https://github.com/libevent/libevent/tree/release-2.1.12-stable
//  license: 3-Clause BSD
static int socketpair_win32(
    int family, int type, int protocol, intptr_t fd[2]) { __builtin_trap() /* STUB: not implemented */; }

#endif

int socketpair(int domain, int type, int protocol, NetworkSocket sv[2]) { __builtin_trap() /* STUB: not implemented */; }

int set_socket_non_blocking(NetworkSocket s) { __builtin_trap() /* STUB: not implemented */; }

int set_socket_blocking(NetworkSocket s) { __builtin_trap() /* STUB: not implemented */; }

int set_socket_close_on_exec(NetworkSocket s) { __builtin_trap() /* STUB: not implemented */; }

void Msgheader::setName(sockaddr_storage* addrStorage, size_t len) { __builtin_trap() /* STUB: not implemented */; }

void Msgheader::setIovecs(const struct iovec* vec, size_t iovec_len) { __builtin_trap() /* STUB: not implemented */; }

void Msgheader::setCmsgPtr(char* ctrlBuf) { __builtin_trap() /* STUB: not implemented */; }

void Msgheader::setCmsgLen(size_t len) { __builtin_trap() /* STUB: not implemented */; }

void Msgheader::setFlags(int flags) { __builtin_trap() /* STUB: not implemented */; }

void Msgheader::incrCmsgLen(size_t val) { __builtin_trap() /* STUB: not implemented */; }

XPLAT_CMSGHDR* Msgheader::getFirstOrNextCmsgHeader(XPLAT_CMSGHDR* cm) { __builtin_trap() /* STUB: not implemented */; }

XPLAT_MSGHDR* Msgheader::getMsg() { __builtin_trap() /* STUB: not implemented */; }

XPLAT_CMSGHDR* Msgheader::cmsgNextHrd(XPLAT_CMSGHDR* cm) { __builtin_trap() /* STUB: not implemented */; }

XPLAT_CMSGHDR* Msgheader::cmsgFirstHrd() { __builtin_trap() /* STUB: not implemented */; }
} // namespace netops
} // namespace folly
