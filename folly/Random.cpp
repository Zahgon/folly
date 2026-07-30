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

#include <folly/Random.h>

#include <array>
#include <mutex>

#include <glog/logging.h>
#include <folly/SingletonThreadLocal.h>
#include <folly/ThreadLocal.h>
#include <folly/detail/FileUtilDetail.h>
#include <folly/portability/Config.h>
#include <folly/portability/SysTime.h>
#include <folly/portability/Unistd.h>
#include <folly/synchronization/RelaxedAtomic.h>

#ifdef _WIN32
#include <wincrypt.h> // @manual
#pragma comment(lib, "advapi32.lib")
#else
#include <fcntl.h>
#endif

#if FOLLY_HAVE_GETRANDOM
#include <sys/random.h>
#endif

namespace folly {

namespace {

void readRandomDevice(void* data, size_t size) { __builtin_trap() /* STUB: not implemented */; }

class BufferedRandomDevice {
 public:
  static constexpr size_t kDefaultBufferSize = 128;

  static void notifyNewGlobalEpoch() { __builtin_trap() /* STUB: not implemented */; }

  explicit BufferedRandomDevice(size_t bufferSize = kDefaultBufferSize);

  void get(void* data, size_t size) { __builtin_trap() /* STUB: not implemented */; }

 private:
  void getSlow(unsigned char* data, size_t size);

  inline size_t remaining() const { __builtin_trap() /* STUB: not implemented */; }

  static relaxed_atomic<size_t> globalEpoch_;

  size_t epoch_{size_t(-1)}; // refill on first use
  const size_t bufferSize_;
  std::unique_ptr<unsigned char[]> buffer_;
  unsigned char* ptr_;
};

relaxed_atomic<size_t> BufferedRandomDevice::globalEpoch_{0};
struct RandomTag {};

BufferedRandomDevice::BufferedRandomDevice(size_t bufferSize)
    : bufferSize_(bufferSize),
      buffer_(new unsigned char[bufferSize]),
      ptr_(buffer_.get() + bufferSize) { __builtin_trap() /* STUB: not implemented */; }

void BufferedRandomDevice::getSlow(unsigned char* data, size_t size) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

void Random::secureRandom(void* data, size_t size) { __builtin_trap() /* STUB: not implemented */; }

ThreadLocalPRNG::result_type ThreadLocalPRNG::operator()() { __builtin_trap() /* STUB: not implemented */; }
} // namespace folly
