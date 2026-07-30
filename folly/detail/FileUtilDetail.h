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
#include <cstddef>
#include <functional>
#include <string>
#include <type_traits>

#include <folly/portability/SysTypes.h>

//  This header is intended to be extremely lightweight. In particular, the
//  parallel private functions for wrapping vector file-io are in a separate
//  header.

namespace folly {
namespace fileutil_detail {

//  The following wrapX() funcions are private functions for wrapping file-io
//  against interrupt and partial op completions.

// Wrap call to f(args) in loop to retry on EINTR
template <class F, class... Args, class R = std::invoke_result_t<F&, Args&...>>
R wrapNoInt(F f, Args... args) { __builtin_trap() /* STUB: not implemented */; }

inline void incr(ssize_t) { __builtin_trap() /* STUB: not implemented */; }
template <typename Offset>
inline void incr(ssize_t n, Offset& offset) { __builtin_trap() /* STUB: not implemented */; }

// Wrap call to read/pread/write/pwrite(fd, buf, count, offset?) to retry on
// incomplete reads / writes.  The variadic argument magic is there to support
// an additional argument (offset) for pread / pwrite; see the incr() functions
// above which do nothing if the offset is not present and increment it if it
// is.
template <class F, class... Offset>
ssize_t wrapFull(F f, int fd, void* buf, size_t count, Offset... offset) { __builtin_trap() /* STUB: not implemented */; }

//  Returns a string compatible for mkstemp()
std::string getTemporaryFilePathString(
    const std::string& filePath, const std::string& temporaryDirectory);

} // namespace fileutil_detail
} // namespace folly
