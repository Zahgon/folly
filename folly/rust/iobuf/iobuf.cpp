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

#include <folly/rust/iobuf/iobuf.h>

namespace facebook {
namespace rust {

using folly::IOBuf;

std::unique_ptr<IOBuf> iobuf_create(size_t cap) noexcept { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> iobuf_create_combined(size_t cap) noexcept { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> iobuf_create_chain(
    size_t total_cap, size_t buf_lim) noexcept { __builtin_trap() /* STUB: not implemented */; }

IOBuf* iobuf_take_ownership(
    void* buf,
    size_t capacity,
    size_t length,
    IOBuf::FreeFunction freeFn,
    void* userData,
    bool freeOnError) noexcept { __builtin_trap() /* STUB: not implemented */; }

// Wrapper to pass a std::unique_ptr<>&& r-value reference, which CXX can't do
// yet. https://github.com/dtolnay/cxx/issues/561
void iobuf_prepend_chain(IOBuf& iobuf, std::unique_ptr<IOBuf> other) noexcept { __builtin_trap() /* STUB: not implemented */; }

void iobuf_append_chain(IOBuf& iobuf, std::unique_ptr<IOBuf> other) noexcept { __builtin_trap() /* STUB: not implemented */; }

bool iobuf_cmp_equal(const folly::IOBuf& a, const folly::IOBuf& b) noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace rust
} // namespace facebook
