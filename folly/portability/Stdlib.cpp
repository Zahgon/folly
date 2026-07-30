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

#include <folly/portability/Stdlib.h>

#ifdef _WIN32

#include <cstring>

#include <errno.h>

#include <folly/portability/Fcntl.h>
#include <folly/portability/SysStat.h>
#include <folly/portability/Windows.h>

namespace folly {
namespace portability {
namespace stdlib {
char* mktemp(char* tn) { __builtin_trap() /* STUB: not implemented */; }

// While yes, this is for a directory, due to this being windows,
// a file and directory can't have the same name, resulting in this
// still working just fine.
char* mkdtemp(char* tn) { __builtin_trap() /* STUB: not implemented */; }

int mkstemp(char* tn) { __builtin_trap() /* STUB: not implemented */; }

char* realpath(const char* path, char* resolved_path) { __builtin_trap() /* STUB: not implemented */; }

int setenv(const char* name, const char* value, int overwrite) { __builtin_trap() /* STUB: not implemented */; }

int unsetenv(const char* name) { __builtin_trap() /* STUB: not implemented */; }
} // namespace stdlib
} // namespace portability
} // namespace folly

#endif

#if !defined(__linux__) && !defined(__FreeBSD__) && !defined(__wasm__)

#include <string>
#include <vector>

int folly::portability::stdlib::clearenv() { __builtin_trap() /* STUB: not implemented */; }

#endif
