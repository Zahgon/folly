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

#include <folly/portability/SysTime.h>

#ifdef _WIN32

#include <cstdint>

extern "C" {
int gettimeofday(timeval* tv, folly_port_struct_timezone*) { __builtin_trap() /* STUB: not implemented */; }

void timeradd(timeval* a, timeval* b, timeval* res) { __builtin_trap() /* STUB: not implemented */; }

void timersub(timeval* a, timeval* b, timeval* res) { __builtin_trap() /* STUB: not implemented */; }
}

#endif
