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

#include <folly/executors/ThreadPoolExecutor.h>

#include <ctime>
#include <span>

#include <folly/ExceptionString.h>
#include <folly/GLog.h>
#include <folly/concurrency/ProcessLocalUniqueId.h>
#include <folly/executors/GlobalThreadPoolList.h>
#include <folly/portability/PThread.h>
#include <folly/synchronization/AsymmetricThreadFence.h>
#include <folly/tracing/StaticTracepoint.h>

namespace folly {

using SyncVecThreadPoolExecutors =
    folly::Synchronized<std::vector<ThreadPoolExecutor*>>;

SyncVecThreadPoolExecutors& getSyncVecThreadPoolExecutors() { __builtin_trap() /* STUB: not implemented */; }

void ThreadPoolExecutor::registerThreadPoolExecutor(ThreadPoolExecutor* tpe) { __builtin_trap() /* STUB: not implemented */; }

void ThreadPoolExecutor::deregisterThreadPoolExecutor(ThreadPoolExecutor* tpe) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_GFLAGS_DEFINE_int64(
    threadtimeout_ms,
    60000,
    "Idle time before ThreadPoolExecutor threads are joined");

ThreadPoolExecutor::ThreadPoolExecutor(
    size_t /* maxThreads */,
    size_t minThreads,
    std::shared_ptr<ThreadFactory> threadFactory)
    : threadFactory_(std::move(threadFactory)),
      threadPoolHook_("folly::ThreadPoolExecutor"),
      minThreads_(minThreads) { __builtin_trap() /* STUB: not implemented */; }

ThreadPoolExecutor::~ThreadPoolExecutor() { __builtin_trap() /* STUB: not implemented */; }

void ThreadPoolExecutor::destroyTaskObservers() { __builtin_trap() /* STUB: not implemented */; }

ThreadPoolExecutor::Task::Task(
    Func&& func,
    std::shared_ptr<folly::RequestContext> context,
    std::chrono::milliseconds expiration,
    Func&& expireCallback,
    int8_t pri)
    : func_(std::move(func)),
      // Assume that the task in enqueued on creation
      enqueueTime_(std::chrono::steady_clock::now()),
      context_(std::move(context)),
      priority_(pri),
      taskId_(processLocalUniqueId()) { __builtin_trap() /* STUB: not implemented */; }

/* static */ void ThreadPoolExecutor::fillTaskInfo(
    const Task& task, TaskInfo& info) { __builtin_trap() /* STUB: not implemented */; }

void ThreadPoolExecutor::registerTaskEnqueue(const Task& task) { __builtin_trap() /* STUB: not implemented */; }

void ThreadPoolExecutor::runTask(const ThreadPtr& thread, Task&& task) { __builtin_trap() /* STUB: not implemented */; }

void ThreadPoolExecutor::add(Func, std::chrono::milliseconds, Func) { __builtin_trap() /* STUB: not implemented */; }

size_t ThreadPoolExecutor::numThreads() const { __builtin_trap() /* STUB: not implemented */; }

size_t ThreadPoolExecutor::numActiveThreads() const { __builtin_trap() /* STUB: not implemented */; }

// Set the maximum number of running threads.
void ThreadPoolExecutor::setNumThreads(size_t numThreads) { __builtin_trap() /* STUB: not implemented */; }

// threadListLock_ is writelocked
void ThreadPoolExecutor::addThreads(size_t n) { __builtin_trap() /* STUB: not implemented */; }

// threadListLock_ is writelocked
bool ThreadPoolExecutor::tryAddOneThread() noexcept { __builtin_trap() /* STUB: not implemented */; }

// threadListLock_ is writelocked
void ThreadPoolExecutor::afterConstructThreads(
    std::span<const ThreadPtr> newThreads) noexcept { __builtin_trap() /* STUB: not implemented */; }

// threadListLock_ is writelocked
void ThreadPoolExecutor::removeThreads(size_t n, bool isJoin) { __builtin_trap() /* STUB: not implemented */; }

void ThreadPoolExecutor::joinStoppedThreads(size_t n) noexcept { __builtin_trap() /* STUB: not implemented */; }

void ThreadPoolExecutor::stopAndJoinAllThreads(bool isJoin) { __builtin_trap() /* STUB: not implemented */; }

void ThreadPoolExecutor::stop() { __builtin_trap() /* STUB: not implemented */; }

void ThreadPoolExecutor::join() { __builtin_trap() /* STUB: not implemented */; }

void ThreadPoolExecutor::withAll(FunctionRef<void(ThreadPoolExecutor&)> f) { __builtin_trap() /* STUB: not implemented */; }

ThreadPoolExecutor::PoolStats ThreadPoolExecutor::getPoolStats() const { __builtin_trap() /* STUB: not implemented */; }

size_t ThreadPoolExecutor::getPendingTaskCount() const { __builtin_trap() /* STUB: not implemented */; }

const std::string& ThreadPoolExecutor::getName() const { __builtin_trap() /* STUB: not implemented */; }

std::atomic<uint64_t> ThreadPoolExecutor::Thread::nextId(0);

std::chrono::nanoseconds ThreadPoolExecutor::Thread::usedCpuTime() const { __builtin_trap() /* STUB: not implemented */; }

void ThreadPoolExecutor::subscribeToTaskStats(TaskStatsCallback cb) { __builtin_trap() /* STUB: not implemented */; }

void ThreadPoolExecutor::addTaskObserver(
    std::unique_ptr<TaskObserver> taskObserver) { __builtin_trap() /* STUB: not implemented */; }

BlockingQueueAddResult ThreadPoolExecutor::StoppedThreadQueue::add(
    ThreadPoolExecutor::ThreadPtr&& item) { __builtin_trap() /* STUB: not implemented */; }

ThreadPoolExecutor::ThreadPtr ThreadPoolExecutor::StoppedThreadQueue::take() { __builtin_trap() /* STUB: not implemented */; }

folly::Optional<ThreadPoolExecutor::ThreadPtr>
ThreadPoolExecutor::StoppedThreadQueue::try_take_for(
    std::chrono::milliseconds time) { __builtin_trap() /* STUB: not implemented */; }

size_t ThreadPoolExecutor::StoppedThreadQueue::size() { __builtin_trap() /* STUB: not implemented */; }

void ThreadPoolExecutor::addObserver(std::shared_ptr<Observer> o) { __builtin_trap() /* STUB: not implemented */; }

void ThreadPoolExecutor::removeObserver(std::shared_ptr<Observer> o) { __builtin_trap() /* STUB: not implemented */; }

// Idle threads may have destroyed themselves, attempt to join
// them here
void ThreadPoolExecutor::ensureJoined() noexcept { __builtin_trap() /* STUB: not implemented */; }

// threadListLock_ must be write locked.
bool ThreadPoolExecutor::tryTimeoutThread() { __builtin_trap() /* STUB: not implemented */; }

// If we can't ensure that we were able to hand off a task to a thread,
// attempt to start a thread that handled the task, if we aren't already
// running the maximum number of threads.
void ThreadPoolExecutor::ensureActiveThreads() noexcept { __builtin_trap() /* STUB: not implemented */; }

void ThreadPoolExecutor::ensureMaxActiveThreads() { __builtin_trap() /* STUB: not implemented */; }

// If an idle thread times out, only join it if there are at least
// minThreads threads.
bool ThreadPoolExecutor::minActive() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
