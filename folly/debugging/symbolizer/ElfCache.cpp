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

#include <folly/debugging/symbolizer/ElfCache.h>

#include <signal.h>

#include <folly/ScopeGuard.h>
#include <folly/portability/Config.h>
#include <folly/portability/SysMman.h>

#if FOLLY_HAVE_ELF

namespace folly {
namespace symbolizer {

SignalSafeElfCache::Path::Path(
    char const* const data,
    std::size_t const size,
    reentrant_allocator<char> const& alloc) noexcept
    : data_{alloc} { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<ElfFile> SignalSafeElfCache::getFile(StringPiece p) { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<ElfFile> ElfCache::getFile(StringPiece p) { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<ElfFile> ElfCache::filePtr(const std::shared_ptr<Entry>& e) { __builtin_trap() /* STUB: not implemented */; }
} // namespace symbolizer
} // namespace folly

#endif // FOLLY_HAVE_ELF
