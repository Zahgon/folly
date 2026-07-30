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

#include <folly/logging/LogHandlerConfig.h>

#include <folly/lang/SafeAssert.h>

using std::string;

namespace folly {

LogHandlerConfig::LogHandlerConfig() = default;

LogHandlerConfig::LogHandlerConfig(StringPiece t) : type{t.str()} { __builtin_trap() /* STUB: not implemented */; }

LogHandlerConfig::LogHandlerConfig(Optional<StringPiece> t)
    : type{t.has_value() ? Optional<string>{t->str()} : Optional<string>{}} { __builtin_trap() /* STUB: not implemented */; }

LogHandlerConfig::LogHandlerConfig(StringPiece t, Options opts)
    : type{t.str()}, options{std::move(opts)} { __builtin_trap() /* STUB: not implemented */; }

LogHandlerConfig::LogHandlerConfig(Optional<StringPiece> t, Options opts)
    : type{t.has_value() ? Optional<string>{t->str()} : Optional<string>{}},
      options{std::move(opts)} { __builtin_trap() /* STUB: not implemented */; }

void LogHandlerConfig::update(const LogHandlerConfig& other) { __builtin_trap() /* STUB: not implemented */; }

bool LogHandlerConfig::operator==(const LogHandlerConfig& other) const { __builtin_trap() /* STUB: not implemented */; }

bool LogHandlerConfig::operator!=(const LogHandlerConfig& other) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
