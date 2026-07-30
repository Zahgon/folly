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

#pragma once

#include <chrono>
#include <optional>
#include <set>
#include <string>

#if defined(__linux__)
#include <net/if.h>
#endif

#include <folly/Conv.h>
#include <folly/Function.h>
#include <folly/IPAddress.h>
#include <folly/io/async/IoUringZeroCopyBufferPool.h>
#include <folly/lang/Bits.h>

namespace folly {
#if FOLLY_HAS_LIBURING

// Callback types for IoUringBackend configuration
using ResolveNapiIdCallback =
    folly::Function<int(int ifindex, uint32_t queueId)>;
using SrcPortForQueueIdCallback = folly::Function<int(
    const folly::IPAddress& destAddr,
    uint16_t destPort,
    int targetQueueId,
    const char* ifname,
    uint16_t startPort,
    uint16_t minPort,
    uint16_t maxPort)>;

struct IoUringOptions {
  enum Flags {
    POLL_SQ = 0x1,
    POLL_CQ = 0x2,
    POLL_SQ_IMMEDIATE_IO = 0x4, // do not enqueue I/O operations
  };

  IoUringOptions() = default;
  IoUringOptions(const IoUringOptions&) = delete;
  IoUringOptions& operator=(const IoUringOptions&) = delete;
  IoUringOptions(IoUringOptions&&) = default;
  IoUringOptions& operator=(IoUringOptions&&) = default;
  ~IoUringOptions() = default;

  IoUringOptions& setCapacity(uint32_t v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setMinCapacity(uint32_t v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setMaxSubmit(uint32_t v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setSqeSize(int32_t v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setMaxGet(uint32_t v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setUseRegisteredFds(uint32_t v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setFlags(uint32_t v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setSQIdle(std::chrono::milliseconds v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setCQIdle(std::chrono::milliseconds v) { __builtin_trap() /* STUB: not implemented */; }

  // Set the CPU as preferred for submission queue poll thread.
  //
  // This only has effect if POLL_SQ flag is specified.
  //
  // Can call multiple times to specify multiple CPUs.
  IoUringOptions& setSQCpu(uint32_t v) { __builtin_trap() /* STUB: not implemented */; }

  // Set the preferred CPUs for submission queue poll thread(s).
  //
  // This only has effect if POLL_SQ flag is specified.
  IoUringOptions& setSQCpus(std::set<uint32_t> const& cpus) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setSQGroupName(const std::string& v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setSQGroupNumThreads(uint32_t v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setInitialProvidedBuffers(uint32_t eachSize, uint32_t count) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setProvidedBufRings(uint32_t v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setProvidedBufUseBundles(bool v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setRegisterRingFd(bool v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setTaskRunCoop(bool v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setDeferTaskRun(bool v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setDisableIoWait(bool v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setTimeout(std::chrono::microseconds v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setBatchSize(int v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setZeroCopyRx(bool v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setZeroCopyImport(bool v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setZeroCopyRxInterface(std::string v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setZeroCopyRxQueue(int queueId) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setResolveNapiCallback(ResolveNapiIdCallback&& v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setZcrxSrcPortCallback(SrcPortForQueueIdCallback&& v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setZeroCopyRxNumBuffers(int v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setZeroCopyRxRefillEntries(int v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setZeroCopyRxBufferSizeHint(uint32_t v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setEnableIncrementalBuffers(bool v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setNativeAsyncSocketSupport(bool v) { __builtin_trap() /* STUB: not implemented */; }

  IoUringOptions& setArenaRegion(void* base, size_t size, uint32_t index) { __builtin_trap() /* STUB: not implemented */; }

  int32_t sqeSize{-1};

  uint32_t capacity{256};
  uint32_t minCapacity{0};
  uint32_t maxSubmit{128};
  uint32_t maxGet{256};
  uint32_t registeredFds{0};
  uint32_t sqGroupNumThreads{1};
  uint32_t initialProvidedBuffersCount{0};
  uint32_t initialProvidedBuffersEachSize{0};
  uint32_t providedBufRings{1};
  bool providedBufUseBundles{false};

  uint32_t flags{0};

  // Minimum number of requests (defined as sockets with data to read) to wait
  // for per io_uring_enter
  int batchSize{0};

  bool registerRingFd{false};
  bool taskRunCoop{false};
  bool deferTaskRun{false};

  // Disable io_uring iowait accounting by passing IORING_ENTER_NO_IOWAIT on
  // io_uring_enter, so that waiting for completions is not charged as iowait
  // time. This stops io_uring from inflating cgroup io.pressure / iowait
  // accounting when backend threads park in io_uring_enter with no real I/O
  // outstanding. Requires a kernel with IORING_FEAT_NO_IOWAIT; otherwise
  // io_uring_set_iowait is a no-op that returns -EOPNOTSUPP. Independent of
  // request batching.
  bool disableIoWait{false};

  // Maximum amount of time to wait (in microseconds) per io_uring_enter
  // Both timeout _and_ batchSize must be set for io_uring_enter wait_nr to be
  // set!
  std::chrono::microseconds timeout{0};
  std::chrono::milliseconds sqIdle{0};
  std::chrono::milliseconds cqIdle{0};

  std::set<uint32_t> sqCpus;

  std::string sqGroupName;

  // Zero copy receive
  bool zeroCopyRx{false};
  bool zcRxImport{false};
  std::string zcRxIfname;
  int zcRxQueueId{-1};
  int zcRxIfindex{-1};
  ResolveNapiIdCallback resolveNapiId;
  SrcPortForQueueIdCallback srcPortQueueId;
  int zcRxNumBuffers{-1};
  int zcRxRefillEntries{-1};
  uint32_t zcRxBufferSizeHint{0};

  // Incremental Buffers
  bool enableIncrementalBuffers{false};

  bool nativeAsyncSocketSupport{false};

  struct iovec arenaRegion{};
  uint32_t arenaIndex{0};
};
#endif

} // namespace folly
