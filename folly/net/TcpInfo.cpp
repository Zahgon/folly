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

#include <glog/logging.h>
#include <folly/net/TcpInfo.h>
#include <folly/portability/Sockets.h>

#if defined(__linux__)
#include <linux/sockios.h>
#include <sys/ioctl.h>
#endif

namespace folly {
namespace {

constexpr std::array<
    folly::StringPiece,
    static_cast<std::underlying_type_t<TcpInfo::CongestionControlName>>(
        TcpInfo::CongestionControlName::NumCcTypes)>
    kCcNames{
        {"UNKNOWN",
         "CUBIC",
         "BIC",
         "DCTCP",
         "DCTCP_RENO",
         "BBR",
         "RENO",
         "DCTCP_CUBIC",
         "VEGAS"}};
static_assert(
    kCcNames.size() ==
        static_cast<std::underlying_type_t<TcpInfo::CongestionControlName>>(
            TcpInfo::CongestionControlName::NumCcTypes),
    "kCcNames and folly::TcpInfo::CongestionControlName should have "
    "the same number of values");

} // namespace

using ms = std::chrono::milliseconds;
using us = std::chrono::microseconds;

TcpInfo::IoctlDispatcher* TcpInfo::IoctlDispatcher::getDefaultInstance() { __builtin_trap() /* STUB: not implemented */; }

int TcpInfo::IoctlDispatcher::ioctl(
    [[maybe_unused]] int fd,
    [[maybe_unused]] unsigned long request,
    [[maybe_unused]] void* argp) { __builtin_trap() /* STUB: not implemented */; }

Expected<TcpInfo, std::errc> TcpInfo::initFromFd(
    const NetworkSocket& fd,
    const TcpInfo::LookupOptions& options,
    netops::Dispatcher& netopsDispatcher,
    IoctlDispatcher& ioctlDispatcher) { __builtin_trap() /* STUB: not implemented */; }

/**
 *
 * Accessor definitions.
 *
 */

Optional<std::chrono::microseconds> TcpInfo::minrtt() const { __builtin_trap() /* STUB: not implemented */; }

Optional<std::chrono::microseconds> TcpInfo::srtt() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::bytesSent() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::bytesReceived() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::bytesRetransmitted() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::bytesNotSent() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::bytesAcked() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::packetsSent() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::packetsWithDataSent() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::packetsReceived() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::packetsWithDataReceived() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::packetsRetransmitted() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::packetsInFlight() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::packetsDelivered() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::packetsDeliveredWithCEMarks() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::cwndInPackets() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::cwndInBytes() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::ssthresh() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::mss() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::deliveryRateBitsPerSecond() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::deliveryRateBytesPerSecond() const { __builtin_trap() /* STUB: not implemented */; }

Optional<bool> TcpInfo::deliveryRateAppLimited() const { __builtin_trap() /* STUB: not implemented */; }

Optional<std::string> TcpInfo::ccNameRaw() const { __builtin_trap() /* STUB: not implemented */; }

Optional<TcpInfo::CongestionControlName> TcpInfo::ccNameEnum() const { __builtin_trap() /* STUB: not implemented */; }

Optional<folly::StringPiece> TcpInfo::ccNameEnumAsStr() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::bbrBwBitsPerSecond() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::bbrBwBytesPerSecond() const { __builtin_trap() /* STUB: not implemented */; }

Optional<std::chrono::microseconds> TcpInfo::bbrMinrtt() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::bbrPacingGain() const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> TcpInfo::bbrCwndGain() const { __builtin_trap() /* STUB: not implemented */; }

Optional<size_t> TcpInfo::sendBufInUseBytes() const { __builtin_trap() /* STUB: not implemented */; }

Optional<size_t> TcpInfo::recvBufInUseBytes() const { __builtin_trap() /* STUB: not implemented */; }

void TcpInfo::initCcInfoFromFd(
    [[maybe_unused]] const NetworkSocket& fd,
    [[maybe_unused]] TcpInfo& wrappedInfo,
    [[maybe_unused]] netops::Dispatcher& netopsDispatcher) { __builtin_trap() /* STUB: not implemented */; }

void TcpInfo::initMemInfoFromFd(
    [[maybe_unused]] const NetworkSocket& fd,
    [[maybe_unused]] TcpInfo& wrappedInfo,
    [[maybe_unused]] IoctlDispatcher& ioctlDispatcher) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
