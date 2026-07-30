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

#include <cerrno>
#include <limits>
#include <stdexcept>

#include <folly/Utility.h>
#include <folly/lang/Exception.h>
#include <folly/portability/Windows.h>

#if defined(_WIN32)

#elif defined(__APPLE__)

#include <dispatch/dispatch.h> // @manual

#else

#include <semaphore.h>

#endif

namespace folly {

#if defined(_WIN32)

class NativeSemaphore {
 public:
  static constexpr size_t value_max_v =
      static_cast<size_t>(std::numeric_limits<int>::max());

  NativeSemaphore() : NativeSemaphore(0) { __builtin_trap() /* STUB: not implemented */; }
  explicit NativeSemaphore(size_t value) { __builtin_trap() /* STUB: not implemented */; }

  ~NativeSemaphore() { __builtin_trap() /* STUB: not implemented */; }

  void post() { __builtin_trap() /* STUB: not implemented */; }

  void wait() { __builtin_trap() /* STUB: not implemented */; }

  bool try_wait() { __builtin_trap() /* STUB: not implemented */; }

 private:
  HANDLE sem_{INVALID_HANDLE_VALUE};
};

#elif defined(__APPLE__)

class NativeSemaphore {
 public:
  static constexpr size_t value_max_v =
      static_cast<size_t>(std::numeric_limits<intptr_t>::max());

  NativeSemaphore() : NativeSemaphore(0) { __builtin_trap() /* STUB: not implemented */; }
  explicit NativeSemaphore(size_t value) { __builtin_trap() /* STUB: not implemented */; }

  ~NativeSemaphore() { __builtin_trap() /* STUB: not implemented */; }

  void post() { __builtin_trap() /* STUB: not implemented */; }

  void wait() { __builtin_trap() /* STUB: not implemented */; }

  bool try_wait() { __builtin_trap() /* STUB: not implemented */; }

 private:
  dispatch_semaphore_t sem_{};
};

#else

class NativeSemaphore {
 public:
  static constexpr size_t value_max_v =
      static_cast<size_t>(std::numeric_limits<int>::max());

  NativeSemaphore() : NativeSemaphore(0) { __builtin_trap() /* STUB: not implemented */; }
  explicit NativeSemaphore(size_t value) { __builtin_trap() /* STUB: not implemented */; }

  ~NativeSemaphore() { __builtin_trap() /* STUB: not implemented */; }

  void post() { __builtin_trap() /* STUB: not implemented */; }

  void wait() { __builtin_trap() /* STUB: not implemented */; }

  bool try_wait() { __builtin_trap() /* STUB: not implemented */; }

 private:
  sem_t sem_{};
};

#endif

} // namespace folly
