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

#include <folly/portability/String.h>

#if defined(_WIN32) || defined(__FreeBSD__)
extern "C" char* strndup(const char* a, size_t len) { __builtin_trap() /* STUB: not implemented */; }
#endif

#ifdef _WIN32
extern "C" {
void bzero(void* s, size_t n) { __builtin_trap() /* STUB: not implemented */; }

int strcasecmp(const char* a, const char* b) { __builtin_trap() /* STUB: not implemented */; }

int strncasecmp(const char* a, const char* b, size_t c) { __builtin_trap() /* STUB: not implemented */; }

char* strtok_r(char* str, char const* delim, char** ctx) { __builtin_trap() /* STUB: not implemented */; }
}
#endif
