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

#include <folly/io/Cursor.h>

#include <cstdio>

#include <folly/ScopeGuard.h>

namespace folly {
namespace io {

static_assert(kIsWindows || is_register_pass_v<ThinCursor>);

void Appender::printf(const char* fmt, ...) { __builtin_trap() /* STUB: not implemented */; }

void Appender::vprintf(const char* fmt, va_list ap) { __builtin_trap() /* STUB: not implemented */; }
} // namespace io
} // namespace folly
