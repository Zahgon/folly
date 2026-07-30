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

#include <atomic>
#include <string>
#include <thread>

#include <folly/Conv.h>
#include <folly/Range.h>
#include <folly/executors/thread_factory/ThreadFactory.h>
#include <folly/system/ThreadName.h>

namespace folly {

class NamedThreadFactory : public ThreadFactory {
 public:
  explicit NamedThreadFactory(folly::StringPiece prefix)
      : prefix_(prefix.str()), suffix_(0) { __builtin_trap() /* STUB: not implemented */; }

  std::thread newThread(Func&& func) override { __builtin_trap() /* STUB: not implemented */; }

  void setNamePrefix(folly::StringPiece prefix) { __builtin_trap() /* STUB: not implemented */; }

  const std::string& getNamePrefix() const override { __builtin_trap() /* STUB: not implemented */; }

 protected:
  std::string prefix_;
  std::atomic<uint64_t> suffix_;
};

} // namespace folly
