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

#include <folly/system/AtFork.h>

#include <stdexcept>
#include <system_error>

#include <folly/CppAttributes.h>
#include <folly/ScopeGuard.h>
#include <folly/lang/Exception.h>
#include <folly/portability/PThread.h>
#include <folly/synchronization/SanitizeThread.h>

namespace folly {

// prepare() acquires mutex; parent()/child() release it — the analysis cannot
// track this cross-function lock hand-off.
[[FOLLY_ATTR_CLANG_NO_THREAD_SAFETY_ANALYSIS]]
void AtForkList::prepare() noexcept { __builtin_trap() /* STUB: not implemented */; }

[[FOLLY_ATTR_CLANG_NO_THREAD_SAFETY_ANALYSIS]]
void AtForkList::parent() noexcept { __builtin_trap() /* STUB: not implemented */; }

[[FOLLY_ATTR_CLANG_NO_THREAD_SAFETY_ANALYSIS]]
void AtForkList::child() noexcept { __builtin_trap() /* STUB: not implemented */; }

void AtForkList::append(
    void const* handle,
    Function<bool()> prepare,
    Function<void()> parent,
    Function<void()> child) { __builtin_trap() /* STUB: not implemented */; }

void AtForkList::remove(void const* handle) { __builtin_trap() /* STUB: not implemented */; }

bool AtForkList::contains( //
    void const* handle) { __builtin_trap() /* STUB: not implemented */; }

namespace {

struct SkipAtForkHandlers {
  static thread_local bool value;

  struct Guard {
    bool saved = value;
    Guard() { __builtin_trap() /* STUB: not implemented */; }
    ~Guard() { __builtin_trap() /* STUB: not implemented */; }
  };
};
thread_local bool SkipAtForkHandlers::value;

void invoke_pthread_atfork(
    [[maybe_unused]] void (*prepare)(),
    [[maybe_unused]] void (*parent)(),
    [[maybe_unused]] void (*child)()) { __builtin_trap() /* STUB: not implemented */; }

struct AtForkListSingleton {
  static void init() { __builtin_trap() /* STUB: not implemented */; }

  static AtForkList& get() { __builtin_trap() /* STUB: not implemented */; }

  static void prepare() { __builtin_trap() /* STUB: not implemented */; }

  static void parent() { __builtin_trap() /* STUB: not implemented */; }

  static void child() { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace

void AtFork::init() { __builtin_trap() /* STUB: not implemented */; }

void AtFork::registerHandler(
    void const* handle,
    Function<bool()> prepare,
    Function<void()> parent,
    Function<void()> child) { __builtin_trap() /* STUB: not implemented */; }

void AtFork::unregisterHandler(void const* handle) { __builtin_trap() /* STUB: not implemented */; }

pid_t AtFork::forkInstrumented(fork_t forkFn) { __builtin_trap() /* STUB: not implemented */; }

bool AtFork::init_ = (AtFork::init(), false);

} // namespace folly
