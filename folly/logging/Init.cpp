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

#include <folly/logging/Init.h>

#include <algorithm>

#include <folly/logging/LogConfig.h>
#include <folly/logging/LogConfigParser.h>
#include <folly/logging/LoggerDB.h>

namespace folly {

void initLogging(std::initializer_list<StringPiece> configStrings) { __builtin_trap() /* STUB: not implemented */; }

void initLogging(StringPiece configString) { __builtin_trap() /* STUB: not implemented */; }

void initLoggingOrDie(std::initializer_list<StringPiece> configStrings) { __builtin_trap() /* STUB: not implemented */; }

void initLoggingOrDie(StringPiece configString) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
