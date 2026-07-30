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

#include <folly/logging/xlog.h>

#include <type_traits>
#include <unordered_map>

#include <folly/portability/PThread.h>

namespace folly {

namespace detail {
#ifdef FOLLY_XLOG_SUPPORT_BUCK2
bool const xlog_support_buck2 = true;
#else
bool const xlog_support_buck2 = false;
#endif
} // namespace detail

namespace detail {
size_t& xlogEveryNThreadEntry(void const* const key) { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail

namespace {

/**
 * buck2 copies header files from their original location in the source tree
 * and places them under buck-out/ with a path like
 * buck-out/v2/gen/cell/hash/dirA/dirB/__rule_name__/buck-headers/dirA/dirB/Foo.h
 *
 * We want to strip off everything up to and including the "buck-headers" or
 * "buck-private-headers" component.
 */
[[maybe_unused]] StringPiece stripBuckV2Prefix(StringPiece filename) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

StringPiece getXlogCategoryNameForFile(StringPiece filename) { __builtin_trap() /* STUB: not implemented */; }

template <bool IsInHeaderFile>
LogLevel XlogLevelInfo<IsInHeaderFile>::loadLevelFull(
    folly::StringPiece categoryName, bool isOverridden) { __builtin_trap() /* STUB: not implemented */; }

template <bool IsInHeaderFile>
LogCategory* XlogCategoryInfo<IsInHeaderFile>::init(
    folly::StringPiece categoryName, bool isOverridden) { __builtin_trap() /* STUB: not implemented */; }

LogLevel XlogLevelInfo<false>::loadLevelFull(
    folly::StringPiece categoryName,
    bool isOverridden,
    XlogFileScopeInfo* fileScopeInfo) { __builtin_trap() /* STUB: not implemented */; }

// Explicitly instantiations of XlogLevelInfo and XlogCategoryInfo
template class XlogLevelInfo<true>;
template class XlogCategoryInfo<true>;
} // namespace folly
