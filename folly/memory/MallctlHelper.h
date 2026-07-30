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

// Some helper functions for mallctl.

#pragma once

#include <folly/memory/Malloc.h>

#include <stdexcept>
#include <type_traits>

namespace folly {

namespace detail {

[[noreturn]] void handleMallctlError(const char* fn, const char* cmd, int err);

template <typename T>
void mallctlHelper(const char* cmd, T* out, T* in) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

template <typename T>
void mallctlRead(const char* cmd, T* out) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
void mallctlWrite(const char* cmd, T in) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
void mallctlReadWrite(const char* cmd, T* out, T in) { __builtin_trap() /* STUB: not implemented */; }

inline void mallctlCall(const char* cmd) { __builtin_trap() /* STUB: not implemented */; }

/*
 * The following implements a caching utility for usage cases where:
 * - the same mallctl command is called many times, and
 * - performance is important.
 */

namespace detail {

class MallctlMibCache {
 protected:
  explicit MallctlMibCache(const char* cmd) { __builtin_trap() /* STUB: not implemented */; }

  template <typename ReadType, typename WriteType>
  void mallctlbymibHelper(ReadType* out, WriteType* in) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  static constexpr size_t kMaxMibLen = 8;
  size_t mib[kMaxMibLen];
  size_t miblen = kMaxMibLen;

  template <typename T>
  constexpr size_t sizeofHelper() const { return {}; }
};

} // namespace detail

class MallctlMibCallCache : private detail::MallctlMibCache {
 public:
  explicit MallctlMibCallCache(const char* cmd) : MallctlMibCache(cmd) { __builtin_trap() /* STUB: not implemented */; }

  void operator()() const { __builtin_trap() /* STUB: not implemented */; }
};

template <typename ReadType>
class MallctlMibReadCache : private detail::MallctlMibCache {
 public:
  explicit MallctlMibReadCache(const char* cmd) : MallctlMibCache(cmd) { __builtin_trap() /* STUB: not implemented */; }

  ReadType operator()() const { __builtin_trap() /* STUB: not implemented */; }
};

template <typename WriteType>
class MallctlMibWriteCache : private detail::MallctlMibCache {
 public:
  explicit MallctlMibWriteCache(const char* cmd) : MallctlMibCache(cmd) { __builtin_trap() /* STUB: not implemented */; }

  void operator()(WriteType in) const { __builtin_trap() /* STUB: not implemented */; }
};

template <typename ReadType, typename WriteType>
class MallctlMibReadWriteCache : private detail::MallctlMibCache {
 public:
  explicit MallctlMibReadWriteCache(const char* cmd) : MallctlMibCache(cmd) { __builtin_trap() /* STUB: not implemented */; }

  ReadType operator()(WriteType in) const { __builtin_trap() /* STUB: not implemented */; }
};

template <typename ExchangeType>
using MallctlMibExchangeCache =
    MallctlMibReadWriteCache<ExchangeType, ExchangeType>;

} // namespace folly
