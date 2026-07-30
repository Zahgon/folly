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

#include <folly/logging/StandardLogHandler.h>

#include <utility>

#include <folly/logging/LogFormatter.h>
#include <folly/logging/LogMessage.h>
#include <folly/logging/LogWriter.h>

namespace folly {

StandardLogHandler::StandardLogHandler(
    LogHandlerConfig config,
    std::shared_ptr<LogFormatter> formatter,
    std::shared_ptr<LogWriter> writer,
    LogLevel syncLevel)
    : syncLevel_(syncLevel),
      formatter_{std::move(formatter)},
      writer_{std::move(writer)},
      config_{std::move(config)} { __builtin_trap() /* STUB: not implemented */; }

StandardLogHandler::~StandardLogHandler() = default;

void StandardLogHandler::handleMessage(
    const LogMessage& message, const LogCategory* handlerCategory) { __builtin_trap() /* STUB: not implemented */; }

void StandardLogHandler::flush() { __builtin_trap() /* STUB: not implemented */; }

LogHandlerConfig StandardLogHandler::getConfig() const { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
