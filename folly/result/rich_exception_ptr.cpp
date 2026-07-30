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

#include <folly/result/rich_exception_ptr.h>

#include <ostream>

#include <folly/Demangle.h>
#include <folly/lang/Switch.h>
#include <folly/result/rich_error_base.h>

#if FOLLY_HAS_RESULT

namespace folly {

void rich_exception_ptr::format_to(
    fmt::appender out, detail::format_to_skip_rich_t opts) const { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const rich_exception_ptr& rep) { __builtin_trap() /* STUB: not implemented */; }

namespace detail {

const std::exception_ptr& bad_result_access_singleton() { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail
} // namespace folly

#endif // FOLLY_HAS_RESULT
