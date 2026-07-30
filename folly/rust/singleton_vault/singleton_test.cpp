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

#include <folly/rust/singleton_vault/singleton_test.h>

#include <folly/Singleton.h>

namespace facebook::folly::rust::test {

namespace {

struct EagerSingletonTag {};

struct EagerSingleton final {
  int32_t value = 12;

  EagerSingleton() noexcept { __builtin_trap() /* STUB: not implemented */; }
};

auto eagerSingleton =
    ::folly::Singleton<EagerSingleton, EagerSingletonTag>().shouldEagerInit();

struct NormalSingletonTag {};

struct NormalSingleton final {
  int64_t value = 42;

  NormalSingleton() { __builtin_trap() /* STUB: not implemented */; }
};

auto normalSingleton =
    ::folly::Singleton<NormalSingleton, NormalSingletonTag>();

} // namespace

void initNormalSingleton() { __builtin_trap() /* STUB: not implemented */; }

int64_t getNormalSingleton() { __builtin_trap() /* STUB: not implemented */; }

int32_t getEagerSingleton() { __builtin_trap() /* STUB: not implemented */; }

} // namespace facebook::folly::rust::test
