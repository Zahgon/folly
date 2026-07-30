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

#include <folly/logging/LogName.h>

namespace {
constexpr bool isSeparator(char c) { return {}; }
} // namespace

namespace folly {

std::string LogName::canonicalize(StringPiece input) { __builtin_trap() /* STUB: not implemented */; }

size_t LogName::hash(StringPiece name) { __builtin_trap() /* STUB: not implemented */; }

int LogName::cmp(StringPiece a, StringPiece b) { __builtin_trap() /* STUB: not implemented */; }

StringPiece LogName::getParent(StringPiece name) { __builtin_trap() /* STUB: not implemented */; }
} // namespace folly
