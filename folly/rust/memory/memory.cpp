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

#include <folly/rust/memory/memory.h>

#include <string>

#include <folly/memory/MallctlHelper.h>

using rust::Str;

namespace facebook::rust {

void mallctlWriteBool(Str cmd, bool value) { __builtin_trap() /* STUB: not implemented */; }

void mallctlWriteString(Str cmd, Str value) { __builtin_trap() /* STUB: not implemented */; }

void mallctlReadBool(Str cmd, bool& value) { __builtin_trap() /* STUB: not implemented */; }

void mallctlCall(Str cmd) { __builtin_trap() /* STUB: not implemented */; }

} // namespace facebook::rust
