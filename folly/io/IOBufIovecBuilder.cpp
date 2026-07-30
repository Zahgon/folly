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

#include <folly/io/IOBufIovecBuilder.h>
#include <folly/portability/IOVec.h>

namespace folly {
size_t IOBufIovecBuilder::allocateBuffers(IoVecVec& iovs, size_t len) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<folly::IOBuf> IOBufIovecBuilder::extractIOBufChain(size_t len) { __builtin_trap() /* STUB: not implemented */; }
} // namespace folly
