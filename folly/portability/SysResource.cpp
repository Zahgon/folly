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

#include <folly/portability/SysResource.h>

#include <cerrno>
#include <cstring>

#ifdef _WIN32
#include <folly/portability/Windows.h>

extern "C" {
int getrlimit(int type, rlimit* dst) { __builtin_trap() /* STUB: not implemented */; }

int getrusage(int /* who */, rusage* usage) { __builtin_trap() /* STUB: not implemented */; }

int setrlimit(int /* type */, rlimit* /* src */) { __builtin_trap() /* STUB: not implemented */; }

int getpriority(int which, int who) { __builtin_trap() /* STUB: not implemented */; }

int setpriority(int which, int who, int value) { __builtin_trap() /* STUB: not implemented */; }
}

#endif
