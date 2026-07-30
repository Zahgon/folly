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

#ifndef __STDC_FORMAT_MACROS
#define __STDC_FORMAT_MACROS
#endif

#include <folly/SocketAddress.h>

#include <cassert>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <sstream>
#include <string>
#include <system_error>
#include <type_traits>

#include <boost/functional/hash.hpp>

#include <fmt/core.h>

#include <folly/Exception.h>
#include <folly/hash/Hash.h>
#include <folly/net/NetOps.h>
#include <folly/net/NetworkSocket.h>

namespace {

/**
 * A structure to free a struct addrinfo when it goes out of scope.
 */
struct ScopedAddrInfo {
  explicit ScopedAddrInfo(struct addrinfo* addrinfo) : info(addrinfo) { __builtin_trap() /* STUB: not implemented */; }
  ~ScopedAddrInfo() { __builtin_trap() /* STUB: not implemented */; }

  struct addrinfo* info;
};

/**
 * A simple data structure for parsing a host-and-port string.
 *
 * Accepts a string of the form "<host>:<port>" or just "<port>",
 * and contains two string pointers to the host and the port portion of the
 * string.
 *
 * The HostAndPort may contain pointers into the original string.  It is
 * responsible for the user to ensure that the input string is valid for the
 * lifetime of the HostAndPort structure.
 */
struct HostAndPort {
  HostAndPort(const char* str, bool hostRequired)
      : host(nullptr), port(nullptr), allocated(nullptr) { __builtin_trap() /* STUB: not implemented */; }

  ~HostAndPort() { __builtin_trap() /* STUB: not implemented */; }

  const char* host;
  const char* port;
  char* allocated;
};

struct GetAddrInfoError {
#ifdef _WIN32
  std::string error;
  const char* str() const { __builtin_trap() /* STUB: not implemented */; }
  explicit GetAddrInfoError(int errorCode) { __builtin_trap() /* STUB: not implemented */; }
#else
  const char* error;
  const char* str() const { __builtin_trap() /* STUB: not implemented */; }
  explicit GetAddrInfoError(int errorCode) : error(gai_strerror(errorCode)) { __builtin_trap() /* STUB: not implemented */; }
#endif
};

} // namespace

namespace folly {

bool SocketAddress::isPrivateAddress() const { __builtin_trap() /* STUB: not implemented */; }

bool SocketAddress::isLoopbackAddress() const { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::setFromHostPort(const char* host, uint16_t port) { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::setFromIpPort(const char* ip, uint16_t port) { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::setFromIpAddrPort(const IPAddress& ipAddr, uint16_t port) { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::setFromLocalPort(uint16_t port) { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::setFromLocalPort(const char* port) { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::setFromLocalIpPort(const char* addressAndPort) { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::setFromIpPort(const char* addressAndPort) { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::setFromHostPort(const char* hostAndPort) { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_HAVE_VSOCK
void SocketAddress::setFromVsockCIDPort(uint32_t cid, uint32_t port) { __builtin_trap() /* STUB: not implemented */; }
#endif

int SocketAddress::getPortFrom(const struct sockaddr* address) { __builtin_trap() /* STUB: not implemented */; }

const char* SocketAddress::getFamilyNameFrom(
    const struct sockaddr* address, const char* defaultResult) { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::setFromPath(StringPiece path) { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::setFromPeerAddress(NetworkSocket socket) { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::setFromLocalAddress(NetworkSocket socket) { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::setFromSockaddr(const struct sockaddr* address) { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::setFromSockaddr(
    const struct sockaddr* address, socklen_t addrlen) { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::setFromSockaddr(const struct sockaddr_in* address) { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::setFromSockaddr(const struct sockaddr_in6* address) { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::setFromSockaddr(
    const struct sockaddr_un* address, socklen_t addrlen) { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_HAVE_VSOCK
void SocketAddress::setFromSockaddr(const struct sockaddr_vm* address) { __builtin_trap() /* STUB: not implemented */; }
#endif

const folly::IPAddress& SocketAddress::getIPAddress() const { __builtin_trap() /* STUB: not implemented */; }

socklen_t SocketAddress::getActualSize() const { __builtin_trap() /* STUB: not implemented */; }

std::string SocketAddress::getFullyQualified() const { __builtin_trap() /* STUB: not implemented */; }

std::string SocketAddress::getAddressStr() const { __builtin_trap() /* STUB: not implemented */; }

bool SocketAddress::isFamilyInet() const { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::getAddressStr(char* buf, size_t buflen) const { __builtin_trap() /* STUB: not implemented */; }

uint16_t SocketAddress::getPort() const { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_HAVE_VSOCK
uint32_t SocketAddress::getVsockPort() const { __builtin_trap() /* STUB: not implemented */; }
#endif

void SocketAddress::setPort(uint16_t port) { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::convertToIPv4() { __builtin_trap() /* STUB: not implemented */; }

bool SocketAddress::tryConvertToIPv4() { __builtin_trap() /* STUB: not implemented */; }

bool SocketAddress::mapToIPv6() { __builtin_trap() /* STUB: not implemented */; }

std::string SocketAddress::getHostStr() const { __builtin_trap() /* STUB: not implemented */; }

std::string SocketAddress::getPath() const { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_HAVE_VSOCK
uint32_t SocketAddress::getVsockCID() const { __builtin_trap() /* STUB: not implemented */; }
#endif

std::string SocketAddress::describe() const { __builtin_trap() /* STUB: not implemented */; }

bool SocketAddress::operator==(const SocketAddress& other) const { __builtin_trap() /* STUB: not implemented */; }

bool SocketAddress::prefixMatch(
    const SocketAddress& other, unsigned prefixLength) const { __builtin_trap() /* STUB: not implemented */; }

size_t SocketAddress::hash() const { __builtin_trap() /* STUB: not implemented */; }

struct addrinfo* SocketAddress::getAddrInfo(
    const char* host, uint16_t port, int flags) { __builtin_trap() /* STUB: not implemented */; }

struct addrinfo* SocketAddress::getAddrInfo(
    const char* host, const char* port, int flags) { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::setFromAddrInfo(const struct addrinfo* info) { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::setFromLocalAddr(const struct addrinfo* info) { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::setFromSocket(
    NetworkSocket socket,
    int (*fn)(NetworkSocket, struct sockaddr*, socklen_t*)) { __builtin_trap() /* STUB: not implemented */; }

std::string SocketAddress::getIpString(int flags) const { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::getIpString(char* buf, size_t buflen, int flags) const { __builtin_trap() /* STUB: not implemented */; }

void SocketAddress::updateUnixAddressLength(socklen_t addrlen) { __builtin_trap() /* STUB: not implemented */; }

bool SocketAddress::operator<(const SocketAddress& other) const { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_HAVE_VSOCK
const char* SocketAddress::VsockAddr::getMappedName() const { __builtin_trap() /* STUB: not implemented */; }
#endif

size_t hash_value(const SocketAddress& address) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const SocketAddress& addr) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
