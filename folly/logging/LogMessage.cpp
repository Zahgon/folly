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

#include <folly/logging/LogMessage.h>

#include <folly/logging/LogCategory.h>
#include <folly/logging/LoggerDB.h>
#include <folly/system/ThreadId.h>

using std::chrono::system_clock;

namespace {
std::string getContextStringFromCategory(const folly::LogCategory* category) { __builtin_trap() /* STUB: not implemented */; }
} // namespace

namespace folly {

LogMessage::LogMessage(
    const LogCategory* category,
    LogLevel level,
    StringPiece filename,
    unsigned int lineNumber,
    StringPiece functionName,
    std::string&& msg)
    : category_{category},
      level_{level},
      threadID_{getOSThreadID()},
      timestamp_{system_clock::now()},
      filename_{filename},
      lineNumber_{lineNumber},
      functionName_{functionName},
      contextString_{getContextStringFromCategory(category_)},
      rawMessage_{std::move(msg)} { __builtin_trap() /* STUB: not implemented */; }

LogMessage::LogMessage(
    const LogCategory* category,
    LogLevel level,
    system_clock::time_point timestamp,
    StringPiece filename,
    unsigned int lineNumber,
    StringPiece functionName,
    std::string&& msg)
    : category_{category},
      level_{level},
      threadID_{getOSThreadID()},
      timestamp_{timestamp},
      filename_{filename},
      lineNumber_{lineNumber},
      functionName_{functionName},
      contextString_{getContextStringFromCategory(category_)},
      rawMessage_{std::move(msg)} { __builtin_trap() /* STUB: not implemented */; }

StringPiece LogMessage::getFileBaseName() const { __builtin_trap() /* STUB: not implemented */; }

void LogMessage::sanitizeMessage() { __builtin_trap() /* STUB: not implemented */; }
} // namespace folly
