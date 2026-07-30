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

#include <iostream>
#include <folly/Executor.h>
#include <folly/coro/Baton.h>
#include <folly/coro/Task.h>
#include <folly/executors/ManualExecutor.h>
#include <folly/futures/Future.h>

class LoggingExecutor : public folly::Executor {
 public:
  void add(folly::Func f) override { __builtin_trap() /* STUB: not implemented */; }

  void step() { __builtin_trap() /* STUB: not implemented */; }

 private:
  folly::ManualExecutor e_;
};

folly::coro::Task<int> baz() { __builtin_trap() /* STUB: not implemented */; }

folly::coro::Task<int> foo(folly::coro::Baton& b, int x) { __builtin_trap() /* STUB: not implemented */; }

int bar(int x) { __builtin_trap() /* STUB: not implemented */; }

int main() { __builtin_trap() /* STUB: not implemented */; }
