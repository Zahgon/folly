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

#include <folly/io/ShutdownSocketSet.h>

#include <chrono>
#include <thread>

#include <glog/logging.h>

#include <folly/FileUtil.h>
#include <folly/net/NetOps.h>
#include <folly/portability/Sockets.h>

namespace folly {

using handle_t = NetworkSocket::native_handle_type;
static constexpr auto handle_tag = std::is_integral<handle_t>{};
static constexpr auto invalid_pos = ~size_t(0);

template <typename Cap>
static size_t cap_(std::false_type, Cap) { __builtin_trap() /* STUB: not implemented */; }
template <typename Cap, typename H = handle_t>
static size_t cap_(std::true_type, Cap cap) { __builtin_trap() /* STUB: not implemented */; }
static size_t cap(size_t capacity) { __builtin_trap() /* STUB: not implemented */; }

template <typename Data>
static size_t pos_(std::false_type, Data) { __builtin_trap() /* STUB: not implemented */; }
template <typename Data>
static size_t pos_(std::true_type, Data data) { __builtin_trap() /* STUB: not implemented */; }
static size_t pos(NetworkSocket fd) { __builtin_trap() /* STUB: not implemented */; }

template <typename Pos>
static NetworkSocket at_(std::false_type, Pos) { __builtin_trap() /* STUB: not implemented */; }
template <typename Pos>
static NetworkSocket at_(std::true_type, Pos p) { __builtin_trap() /* STUB: not implemented */; }
static NetworkSocket at(size_t p) { __builtin_trap() /* STUB: not implemented */; }

ShutdownSocketSet::ShutdownSocketSet(size_t capacity)
    : capacity_(cap(capacity)),
      data_(
          static_cast<relaxed_atomic<uint8_t>*>(folly::checkedCalloc(
              capacity_, sizeof(relaxed_atomic<uint8_t>)))),
      nullFile_("/dev/null", O_RDWR) { __builtin_trap() /* STUB: not implemented */; }

void ShutdownSocketSet::add(NetworkSocket fd) { __builtin_trap() /* STUB: not implemented */; }

void ShutdownSocketSet::remove(NetworkSocket fd) { __builtin_trap() /* STUB: not implemented */; }

int ShutdownSocketSet::close(NetworkSocket fd) { __builtin_trap() /* STUB: not implemented */; }

void ShutdownSocketSet::shutdown(NetworkSocket fd, bool abortive) { __builtin_trap() /* STUB: not implemented */; }

void ShutdownSocketSet::shutdownAll(bool abortive) { __builtin_trap() /* STUB: not implemented */; }

void ShutdownSocketSet::doShutdown(NetworkSocket fd, bool abortive) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
