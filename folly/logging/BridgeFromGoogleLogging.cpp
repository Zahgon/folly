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

#include <folly/logging/BridgeFromGoogleLogging.h>

#include <folly/Utility.h>
#include <folly/logging/Logger.h>
#include <folly/logging/xlog.h>

namespace folly {
namespace logging {

namespace {
constexpr folly::LogLevel asFollyLogLevel(::google::LogSeverity severity) { return {}; }
} // namespace

BridgeFromGoogleLogging::BridgeFromGoogleLogging() { __builtin_trap() /* STUB: not implemented */; }

BridgeFromGoogleLogging::~BridgeFromGoogleLogging() noexcept { __builtin_trap() /* STUB: not implemented */; }

void BridgeFromGoogleLogging::send(
    ::google::LogSeverity severity,
    const char* full_filename,
    const char* base_filename,
    int line,
    const struct ::tm* pTime,
    const char* message,
    size_t message_len,
    int32_t usecs) { __builtin_trap() /* STUB: not implemented */; }

void BridgeFromGoogleLogging::send(
    ::google::LogSeverity severity,
    const char* full_filename,
    const char* base_filename,
    int line,
    const struct ::tm* pTime,
    const char* message,
    size_t message_len) { __builtin_trap() /* STUB: not implemented */; }

} // namespace logging
} // namespace folly
