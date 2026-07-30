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

#include <folly/io/async/TerminateCancellationToken.h>

#include <csignal>

#include <folly/Singleton.h>
#include <folly/io/async/AsyncSignalHandler.h>
#include <folly/io/async/ScopedEventBaseThread.h>

namespace folly {
namespace {
/**
 * A helper class that starts a new thread to listen for signals. It can issue
 * CancellationToken that can be used to schedule callback to execute on
 * receiving the signals.
 */
class ScopedTerminateSignalHandler : private AsyncSignalHandler {
 public:
  ScopedTerminateSignalHandler() : AsyncSignalHandler(nullptr) { __builtin_trap() /* STUB: not implemented */; }

  CancellationToken getCancellationToken() { __builtin_trap() /* STUB: not implemented */; }

 private:
  void signalReceived(int) noexcept override { __builtin_trap() /* STUB: not implemented */; }

  ScopedEventBaseThread scopedEventBase_;
  CancellationSource cancellationSource_;
};

folly::Singleton<ScopedTerminateSignalHandler> singletonSignalHandler;

} // namespace

CancellationToken getTerminateCancellationToken() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
