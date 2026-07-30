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

#include <folly/logging/LoggerDB.h>

#include <set>

#include <folly/CPortability.h>
#include <folly/Conv.h>
#include <folly/FileUtil.h>
#include <folly/String.h>
#include <folly/container/Reserve.h>
#include <folly/logging/LogCategory.h>
#include <folly/logging/LogConfig.h>
#include <folly/logging/LogHandler.h>
#include <folly/logging/LogHandlerFactory.h>
#include <folly/logging/LogLevel.h>
#include <folly/logging/Logger.h>
#include <folly/logging/RateLimiter.h>
#include <folly/logging/StreamHandlerFactory.h>

using std::string;

namespace folly {

/*
 * The default implementation of initializeLoggerDB().
 *
 * This is defined as a weak symbol to allow programs to provide their own
 * alternative definition if desired.
 */
FOLLY_ATTR_WEAK void initializeLoggerDB(LoggerDB& db) { __builtin_trap() /* STUB: not implemented */; }

LoggerDB::LoggerDB() { __builtin_trap() /* STUB: not implemented */; }

LoggerDB::LoggerDB(TestConstructorArg) : LoggerDB() { __builtin_trap() /* STUB: not implemented */; }

LoggerDB::~LoggerDB() = default;

LogCategory* LoggerDB::getCategory(StringPiece name) { __builtin_trap() /* STUB: not implemented */; }

LogCategory* FOLLY_NULLABLE LoggerDB::getCategoryOrNull(StringPiece name) {
  auto loggersByName = loggersByName_.rlock();

  auto it = loggersByName->find(name);
  if (it == loggersByName->end()) {
    return nullptr;
  }
  return it->second.get();
}

void LoggerDB::setLevel(folly::StringPiece name, LogLevel level, bool inherit) { __builtin_trap() /* STUB: not implemented */; }

void LoggerDB::setLevel(LogCategory* category, LogLevel level, bool inherit) { __builtin_trap() /* STUB: not implemented */; }

LogConfig LoggerDB::getConfig() const { __builtin_trap() /* STUB: not implemented */; }

LogConfig LoggerDB::getFullConfig() const { __builtin_trap() /* STUB: not implemented */; }

LogConfig LoggerDB::getConfigImpl(bool includeAllCategories) const { __builtin_trap() /* STUB: not implemented */; }

/**
 * Process handler config information when starting a config update operation.
 */
void LoggerDB::startConfigUpdate(
    const Synchronized<HandlerInfo>::LockedPtr& handlerInfo,
    const LogConfig& config,
    NewHandlerMap* handlers,
    OldToNewHandlerMap* oldToNewHandlerMap) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Update handlerInfo_ at the end of a config update operation.
 */
void LoggerDB::finishConfigUpdate(
    const Synchronized<HandlerInfo>::LockedPtr& handlerInfo,
    NewHandlerMap* handlers,
    OldToNewHandlerMap* oldToNewHandlerMap) { __builtin_trap() /* STUB: not implemented */; }

std::vector<std::shared_ptr<LogHandler>> LoggerDB::buildCategoryHandlerList(
    const NewHandlerMap& handlerMap,
    StringPiece categoryName,
    const std::vector<std::string>& categoryHandlerNames) { __builtin_trap() /* STUB: not implemented */; }

void LoggerDB::updateConfig(const LogConfig& config) { __builtin_trap() /* STUB: not implemented */; }

void LoggerDB::resetConfig(const LogConfig& config) { __builtin_trap() /* STUB: not implemented */; }

LogCategory* LoggerDB::getOrCreateCategoryLocked(
    LoggerNameMap& loggersByName, StringPiece name) { __builtin_trap() /* STUB: not implemented */; }

LogCategory* LoggerDB::createCategoryLocked(
    LoggerNameMap& loggersByName, StringPiece name, LogCategory* parent) { __builtin_trap() /* STUB: not implemented */; }

void LoggerDB::cleanupHandlers() { __builtin_trap() /* STUB: not implemented */; }

size_t LoggerDB::flushAllHandlers() { __builtin_trap() /* STUB: not implemented */; }

void LoggerDB::registerHandlerFactory(
    std::unique_ptr<LogHandlerFactory> factory, bool replaceExisting) { __builtin_trap() /* STUB: not implemented */; }

void LoggerDB::unregisterHandlerFactory(StringPiece type) { __builtin_trap() /* STUB: not implemented */; }

LogLevel LoggerDB::xlogInit(
    StringPiece categoryName,
    std::atomic<LogLevel>* xlogCategoryLevel,
    LogCategory** xlogCategory) { __builtin_trap() /* STUB: not implemented */; }

LogCategory* LoggerDB::xlogInitCategory(
    StringPiece categoryName,
    LogCategory** xlogCategory,
    std::atomic<bool>* isInitialized) { __builtin_trap() /* STUB: not implemented */; }

class LoggerDB::ContextCallbackList::CallbacksObj {
  using StorageBlock = std::array<ContextCallback, 16>;

 public:
  CallbacksObj() : end_(block_.begin()) { __builtin_trap() /* STUB: not implemented */; }

  template <typename F>
  void forEach(F&& f) const { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Callback list is implemented as an unsynchronized array, so an atomic
   * end flag is used for list readers to get a synchronized view of the
   * list with concurrent writers, protecting the underlying array.
   * There can be also race condition between list writers, because the end
   * flag is firstly tested before written, which should be serialized with
   * another global mutex to prevent TOCTOU bug.
   */
  void push(ContextCallback callback) { __builtin_trap() /* STUB: not implemented */; }

 private:
  StorageBlock block_;
  std::atomic<StorageBlock::iterator> end_;
};

LoggerDB::ContextCallbackList::~ContextCallbackList() { __builtin_trap() /* STUB: not implemented */; }

void LoggerDB::ContextCallbackList::addCallback(ContextCallback callback) { __builtin_trap() /* STUB: not implemented */; }

std::string LoggerDB::ContextCallbackList::getContextString() const { __builtin_trap() /* STUB: not implemented */; }

void LoggerDB::addContextCallback(ContextCallback callback) { __builtin_trap() /* STUB: not implemented */; }

std::string LoggerDB::getContextString() const { __builtin_trap() /* STUB: not implemented */; }

std::atomic<LoggerDB::InternalWarningHandler> LoggerDB::warningHandler_;

void LoggerDB::internalWarningImpl(
    folly::StringPiece filename, int lineNumber, std::string&& msg) noexcept { __builtin_trap() /* STUB: not implemented */; }

void LoggerDB::setInternalWarningHandler(InternalWarningHandler handler) { __builtin_trap() /* STUB: not implemented */; }

void LoggerDB::defaultInternalWarningImpl(
    folly::StringPiece filename, int lineNumber, std::string&& msg) noexcept { __builtin_trap() /* STUB: not implemented */; }
} // namespace folly
