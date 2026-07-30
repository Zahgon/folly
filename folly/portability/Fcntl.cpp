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

#include <folly/portability/Fcntl.h>

#ifdef _WIN32
#include <folly/portability/Sockets.h>
#include <folly/portability/SysStat.h>
#include <folly/portability/Windows.h>

namespace folly {
namespace portability {
namespace fcntl {
int fcntl(int fd, int cmd, ...) { __builtin_trap() /* STUB: not implemented */; }

int posix_fallocate(
    [[maybe_unused]] int fd,
    [[maybe_unused]] off_t offset,
    [[maybe_unused]] off_t len) { __builtin_trap() /* STUB: not implemented */; }
} // namespace fcntl
} // namespace portability

namespace fileops {
int open(char const* fn, int of, [[maybe_unused]] int pm) { __builtin_trap() /* STUB: not implemented */; }
} // namespace fileops
} // namespace folly
#endif
