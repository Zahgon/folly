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

#include <folly/rust/singleton_vault/singleton.h>

#include <folly/Singleton.h>

namespace facebook::folly::rust {

void setSingletonVaultMode(VaultType mode) { __builtin_trap() /* STUB: not implemented */; }

void registrationComplete() { __builtin_trap() /* STUB: not implemented */; }

void doEagerInit() { __builtin_trap() /* STUB: not implemented */; }

void destroyInstances() { __builtin_trap() /* STUB: not implemented */; }

void reenableInstances() { __builtin_trap() /* STUB: not implemented */; }

} // namespace facebook::folly::rust
