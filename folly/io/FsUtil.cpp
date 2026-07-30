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

#include <folly/io/FsUtil.h>

#include <random>

#include <folly/Exception.h>

#ifdef __APPLE__
#include <mach-o/dyld.h> // @manual
#endif

#if defined(_WIN32)
#include <folly/portability/Windows.h>
#endif

namespace bsys = ::boost::system;

namespace folly {
namespace fs {

namespace {
bool skipPrefix(const path& pth, const path& prefix, path::const_iterator& it) { __builtin_trap() /* STUB: not implemented */; }
} // namespace

bool starts_with(const path& pth, const path& prefix) { __builtin_trap() /* STUB: not implemented */; }

path remove_prefix(const path& pth, const path& prefix) { __builtin_trap() /* STUB: not implemented */; }

path canonical_parent(const path& pth, const path& base) { __builtin_trap() /* STUB: not implemented */; }

path executable_path() { __builtin_trap() /* STUB: not implemented */; }

[[maybe_unused]] static constexpr char const* hex_(char) { return {}; }
[[maybe_unused]] static constexpr wchar_t const* hex_(wchar_t) { return {}; }

std_fs::path unique_path_fn::operator()(std_fs::path const& model) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace fs
} // namespace folly
