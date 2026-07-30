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

#include <folly/logging/StreamHandlerFactory.h>

#include <folly/Conv.h>
#include <folly/logging/FileWriterFactory.h>
#include <folly/logging/StandardLogHandler.h>
#include <folly/logging/StandardLogHandlerFactory.h>

namespace folly {

bool StreamHandlerFactory::WriterFactory::processOption(
    StringPiece name, StringPiece value) { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<LogWriter> StreamHandlerFactory::WriterFactory::createWriter() { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<LogHandler> StreamHandlerFactory::createHandler(
    const Options& options) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
