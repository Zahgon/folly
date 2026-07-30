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

#pragma once

#include <folly/DefaultKeepAliveExecutor.h>

namespace folly {

/**
 * VirtualExecutor implements a light-weight view onto existing Executor.
 *
 * Multiple VirtualExecutors can be backed by a single Executor.
 *
 * VirtualExecutor's destructor blocks until all tasks scheduled through it are
 * complete. Executor's destructor also blocks until all VirtualExecutors
 * backed by it are released.
 */
class VirtualExecutor : public DefaultKeepAliveExecutor {
  auto wrapFunc(Func f) { __builtin_trap() /* STUB: not implemented */; }

 public:
  explicit VirtualExecutor(KeepAlive<> executor)
      : executor_(std::move(executor)) { __builtin_trap() /* STUB: not implemented */; }

  explicit VirtualExecutor(Executor* executor)
      : VirtualExecutor(getKeepAliveToken(executor)) { __builtin_trap() /* STUB: not implemented */; }

  explicit VirtualExecutor(Executor& executor)
      : VirtualExecutor(getKeepAliveToken(executor)) { __builtin_trap() /* STUB: not implemented */; }

  VirtualExecutor(const VirtualExecutor&) = delete;
  VirtualExecutor& operator=(const VirtualExecutor&) = delete;

  uint8_t getNumPriorities() const override { __builtin_trap() /* STUB: not implemented */; }

  void add(Func f) override { __builtin_trap() /* STUB: not implemented */; }

  void addWithPriority(Func f, int8_t priority) override { __builtin_trap() /* STUB: not implemented */; }

  ~VirtualExecutor() override { __builtin_trap() /* STUB: not implemented */; }

 private:
  const KeepAlive<> executor_;
};

} // namespace folly
