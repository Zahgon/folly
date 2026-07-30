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

#include <folly/channels/MaxConcurrentRateLimiter.h>

namespace folly {
namespace channels {

class MaxConcurrentRateLimiter::Token : public RateLimiter::Token {
 public:
  explicit Token(
      std::shared_ptr<MaxConcurrentRateLimiter> maxConcurrentRateLimiter)
      : maxConcurrentRateLimiter_{std::move(maxConcurrentRateLimiter)} { __builtin_trap() /* STUB: not implemented */; }

  Token(Token&&) = default;
  Token& operator=(Token&&) = default;
  Token(const Token&) = delete;
  Token& operator=(const Token&) = delete;

  ~Token() override { __builtin_trap() /* STUB: not implemented */; }

 private:
  std::shared_ptr<MaxConcurrentRateLimiter> maxConcurrentRateLimiter_;
};

std::shared_ptr<MaxConcurrentRateLimiter> MaxConcurrentRateLimiter::create(
    size_t maxConcurrent) { __builtin_trap() /* STUB: not implemented */; }

MaxConcurrentRateLimiter::MaxConcurrentRateLimiter(size_t maxConcurrent)
    : maxConcurrent_(maxConcurrent) { __builtin_trap() /* STUB: not implemented */; }

void MaxConcurrentRateLimiter::executeWhenReady(
    folly::Function<void(std::unique_ptr<RateLimiter::Token>)> func,
    Executor::KeepAlive<SequencedExecutor> executor) { __builtin_trap() /* STUB: not implemented */; }

void MaxConcurrentRateLimiter::release() { __builtin_trap() /* STUB: not implemented */; }

} // namespace channels
} // namespace folly
