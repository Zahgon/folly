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

#include <folly/logging/LogCategory.h>

#include <cstdio>
#include <cstdlib>

#include <folly/ConstexprMath.h>
#include <folly/ExceptionString.h>
#include <folly/FileUtil.h>
#include <folly/MapUtil.h>
#include <folly/logging/LogHandler.h>
#include <folly/logging/LogMessage.h>
#include <folly/logging/LogName.h>
#include <folly/logging/LoggerDB.h>

namespace folly {

LogCategory::LogCategory(LoggerDB* db)
    : effectiveLevel_{LogLevel::ERR},
      level_{static_cast<uint32_t>(LogLevel::ERR)},
      parent_{nullptr},
      name_{},
      db_{db} { __builtin_trap() /* STUB: not implemented */; }

LogCategory::LogCategory(StringPiece name, LogCategory* parent)
    : effectiveLevel_{parent->getEffectiveLevel()},
      level_{static_cast<uint32_t>(LogLevel::MAX_LEVEL) | FLAG_INHERIT},
      parent_{parent},
      name_{LogName::canonicalize(name)},
      db_{parent->getDB()},
      nextSibling_{parent_->firstChild_} { __builtin_trap() /* STUB: not implemented */; }

void LogCategory::admitMessage(
    const LogMessage& message, bool skipAbortOnFatal) const { __builtin_trap() /* STUB: not implemented */; }

/*static*/ void LogCategory::processMessageWalker(
    const LogCategory* category, const LogMessage& message) { __builtin_trap() /* STUB: not implemented */; }

void LogCategory::processMessage(const LogMessage& message) const { __builtin_trap() /* STUB: not implemented */; }

void LogCategory::addHandler(std::shared_ptr<LogHandler> handler) { __builtin_trap() /* STUB: not implemented */; }

void LogCategory::clearHandlers() { __builtin_trap() /* STUB: not implemented */; }

std::vector<std::shared_ptr<LogHandler>> LogCategory::getHandlers() const { __builtin_trap() /* STUB: not implemented */; }

void LogCategory::replaceHandlers(
    std::vector<std::shared_ptr<LogHandler>> handlers) { __builtin_trap() /* STUB: not implemented */; }

void LogCategory::updateHandlers(
    const std::unordered_map<
        std::shared_ptr<LogHandler>,
        std::shared_ptr<LogHandler>>& handlerMap) { __builtin_trap() /* STUB: not implemented */; }

void LogCategory::setLevel(LogLevel level, bool inherit) { __builtin_trap() /* STUB: not implemented */; }

void LogCategory::setPropagateLevelMessagesToParent(LogLevel level) { __builtin_trap() /* STUB: not implemented */; }

LogLevel LogCategory::getPropagateLevelMessagesToParentRelaxed() const { __builtin_trap() /* STUB: not implemented */; }

void LogCategory::setLevelLocked(LogLevel level, bool inherit) { __builtin_trap() /* STUB: not implemented */; }

void LogCategory::updateEffectiveLevel(LogLevel newEffectiveLevel) { __builtin_trap() /* STUB: not implemented */; }

void LogCategory::parentLevelUpdated(LogLevel parentEffectiveLevel) { __builtin_trap() /* STUB: not implemented */; }

void LogCategory::registerXlogLevel(std::atomic<LogLevel>* levelPtr) { __builtin_trap() /* STUB: not implemented */; }
} // namespace folly
