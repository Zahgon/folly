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

#include <folly/portability/Stdio.h>

#ifdef _WIN32

#include <cstdlib>

#include <folly/ScopeGuard.h>
#include <folly/portability/Unistd.h>

extern "C" {
int dprintf(int fd, const char* fmt, ...) { __builtin_trap() /* STUB: not implemented */; }

int pclose(FILE* f) { __builtin_trap() /* STUB: not implemented */; }

FILE* popen(const char* name, const char* mode) { __builtin_trap() /* STUB: not implemented */; }

void setbuffer(FILE* f, char* buf, size_t size) { __builtin_trap() /* STUB: not implemented */; }

int vasprintf(char** dest, const char* format, va_list ap) { __builtin_trap() /* STUB: not implemented */; }
}

#endif
