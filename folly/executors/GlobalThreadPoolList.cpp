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

#include <folly/executors/GlobalThreadPoolList.h>
#include <folly/system/ThreadId.h>

#include <memory>
#include <string>
#include <vector>

#include <folly/CppAttributes.h>
#include <folly/Indestructible.h>
#include <folly/Synchronized.h>
#include <folly/ThreadLocal.h>

namespace folly {

namespace debugger_detail {

class ThreadListHook {
 public:
  ThreadListHook(
      ThreadPoolListHook* poolId,
      std::thread::id threadId,
      uint64_t osThreadId);
  ~ThreadListHook();

 private:
  ThreadListHook() = default;
  ThreadPoolListHook* poolId_;
  std::thread::id threadId_;
  uint64_t osThreadId_;
};

class GlobalThreadPoolListImpl {
 public:
  GlobalThreadPoolListImpl() = default;

  void registerThreadPool(ThreadPoolListHook* threadPoolId, std::string name);

  void unregisterThreadPool(ThreadPoolListHook* threadPoolId);

  void registerThreadPoolThread(
      ThreadPoolListHook* threadPoolId,
      std::thread::id threadId,
      uint64_t osThreadId);

  void unregisterThreadPoolThread(
      ThreadPoolListHook* threadPoolId, std::thread::id threadId);

 private:
  struct PoolInfo {
    ThreadPoolListHook* addr;
    std::string name;
    std::vector<std::thread::id> threads;
    // separate data structure for backwards compatibility
    std::vector<uint64_t> osThreadIds;
  };

  struct Pools {
    // Just a vector since ease of access from gdb is the most important
    // property
    std::vector<PoolInfo> poolsInfo_;

    PoolInfo* FOLLY_NULLABLE getPool(void* threadPoolId) { __builtin_trap() /* STUB: not implemented */; }

    std::vector<PoolInfo>& vector() { __builtin_trap() /* STUB: not implemented */; }
  };

  Pools pools_;
};

class GlobalThreadPoolList {
 public:
  GlobalThreadPoolList() noexcept { __builtin_trap() /* STUB: not implemented */; }

  static GlobalThreadPoolList& instance();

  void registerThreadPool(ThreadPoolListHook* threadPoolId, std::string name);

  void unregisterThreadPool(ThreadPoolListHook* threadPoolId);

  void registerThreadPoolThread(
      ThreadPoolListHook* threadPoolId,
      std::thread::id threadId,
      uint64_t osThreadId);

  void unregisterThreadPoolThread(
      ThreadPoolListHook* threadPoolId, std::thread::id threadId);

  GlobalThreadPoolList(GlobalThreadPoolList const&) = delete;
  void operator=(GlobalThreadPoolList const&) = delete;

 private:
  // Make instance() available to the debugger
  static GlobalThreadPoolList* debug;

  folly::Synchronized<GlobalThreadPoolListImpl> globalListImpl_;
  folly::ThreadLocalPtr<ThreadListHook> threadHook_;
};

GlobalThreadPoolList* GlobalThreadPoolList::debug;

GlobalThreadPoolList& GlobalThreadPoolList::instance() { __builtin_trap() /* STUB: not implemented */; }

void GlobalThreadPoolList::registerThreadPool(
    ThreadPoolListHook* threadPoolId, std::string name) { __builtin_trap() /* STUB: not implemented */; }

void GlobalThreadPoolList::unregisterThreadPool(
    ThreadPoolListHook* threadPoolId) { __builtin_trap() /* STUB: not implemented */; }

void GlobalThreadPoolList::registerThreadPoolThread(
    ThreadPoolListHook* threadPoolId,
    std::thread::id threadId,
    uint64_t osThreadId) { __builtin_trap() /* STUB: not implemented */; }

void GlobalThreadPoolList::unregisterThreadPoolThread(
    ThreadPoolListHook* threadPoolId, std::thread::id threadId) { __builtin_trap() /* STUB: not implemented */; }

void GlobalThreadPoolListImpl::registerThreadPool(
    ThreadPoolListHook* threadPoolId, std::string name) { __builtin_trap() /* STUB: not implemented */; }

void GlobalThreadPoolListImpl::unregisterThreadPool(
    ThreadPoolListHook* threadPoolId) { __builtin_trap() /* STUB: not implemented */; }

void GlobalThreadPoolListImpl::registerThreadPoolThread(
    ThreadPoolListHook* threadPoolId,
    std::thread::id threadId,
    uint64_t osThreadId) { __builtin_trap() /* STUB: not implemented */; }

void GlobalThreadPoolListImpl::unregisterThreadPoolThread(
    ThreadPoolListHook* threadPoolId, std::thread::id threadId) { __builtin_trap() /* STUB: not implemented */; }

ThreadListHook::ThreadListHook(
    ThreadPoolListHook* poolId, std::thread::id threadId, uint64_t osThreadId) { __builtin_trap() /* STUB: not implemented */; }

ThreadListHook::~ThreadListHook() { __builtin_trap() /* STUB: not implemented */; }

} // namespace debugger_detail

ThreadPoolListHook::ThreadPoolListHook(std::string name) { __builtin_trap() /* STUB: not implemented */; }

ThreadPoolListHook::~ThreadPoolListHook() { __builtin_trap() /* STUB: not implemented */; }

void ThreadPoolListHook::registerThread() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
