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

#include <memory>
#include <unordered_map>
#include <unordered_set>

#include <folly/Function.h>
#include <folly/ScopeGuard.h>
#include <folly/SingletonThreadLocal.h>
#include <folly/Synchronized.h>
#include <folly/container/F14Map.h>
#include <folly/synchronization/RelaxedAtomic.h>

namespace folly {
namespace fibers {

namespace detail {

// ssize_t is a hash of FiberManager::Options
template <typename EventBaseT>
using Key = std::tuple<EventBaseT*, ssize_t, const std::type_info*>;

template <typename EventBaseT>
Function<void()> makeOnEventBaseDestructionCallback(const Key<EventBaseT>& key);

template <typename EventBaseT>
class GlobalCache {
 public:
  using TypeMap = std::unordered_map< //
      std::type_index,
      std::unordered_set<const std::type_info*>>;
  template <typename LocalT>
  static FiberManager& get(
      const Key<EventBaseT>& key,
      EventBaseT& evb,
      const FiberManager::Options& opts) { __builtin_trap() /* STUB: not implemented */; }

  static std::unique_ptr<FiberManager> erase(const Key<EventBaseT>& key) { __builtin_trap() /* STUB: not implemented */; }

  static TypeMap getTypeMap() { __builtin_trap() /* STUB: not implemented */; }

 private:
  GlobalCache() = default;

  // Leak this intentionally. During shutdown, we may call getFiberManager,
  // and want access to the fiber managers during that time.
  static GlobalCache& instance() { __builtin_trap() /* STUB: not implemented */; }

  template <typename LocalT>
  FiberManager& getImpl(
      const Key<EventBaseT>& key,
      EventBaseT& evb,
      const FiberManager::Options& opts) { __builtin_trap() /* STUB: not implemented */; }

  std::unique_ptr<FiberManager> eraseImpl(const Key<EventBaseT>& key) { __builtin_trap() /* STUB: not implemented */; }

  TypeMap getTypeMapImpl() { __builtin_trap() /* STUB: not implemented */; }

  using MapKey = std::tuple<EventBaseT*, ssize_t, std::type_index>;

  std::mutex mutex_;
  std::unordered_map<MapKey, std::unique_ptr<FiberManager>> map_;
  TypeMap types_; // can have multiple type_info obj's for one type_index
};

constexpr size_t kEraseListMaxSize = 64;

template <typename EventBaseT>
class ThreadLocalCache {
 public:
  template <typename LocalT>
  static FiberManager& get(
      uint64_t token, EventBaseT& evb, const FiberManager::Options& opts) { __builtin_trap() /* STUB: not implemented */; }

  static void erase(const Key<EventBaseT>& key) { __builtin_trap() /* STUB: not implemented */; }

 private:
  struct TLTag {};
  template <typename Base>
  struct Derived : Base {
    using Base::Base;
  };
  using STL = SingletonThreadLocal<Derived<ThreadLocalCache>, TLTag>;

  ThreadLocalCache() = default;

  template <typename LocalT>
  FiberManager& getImpl(
      uint64_t token, EventBaseT& evb, const FiberManager::Options& opts) { __builtin_trap() /* STUB: not implemented */; }

  template <typename LocalT>
  FOLLY_NOINLINE FiberManager& getSlowImpl(
      Key<EventBaseT> key, EventBaseT& evb, const FiberManager::Options& opts) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_NOINLINE void eraseImpl() { __builtin_trap() /* STUB: not implemented */; }

  folly::F14FastMap<Key<EventBaseT>, FiberManager*> map_;
  relaxed_atomic<bool> eraseRequested_{false};

  struct EraseInfo {
    bool eraseAll{false};
    std::vector<Key<EventBaseT>> eraseList;
  };

  folly::Synchronized<EraseInfo> eraseInfo_;
};

template <typename EventBaseT>
Function<void()> makeOnEventBaseDestructionCallback(
    const Key<EventBaseT>& key) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

template <typename LocalT>
FiberManager& getFiberManagerT(
    EventBase& evb, const FiberManager::Options& opts) { __builtin_trap() /* STUB: not implemented */; }

FiberManager& getFiberManager(
    folly::EventBase& evb, const FiberManager::Options& opts) { __builtin_trap() /* STUB: not implemented */; }

FiberManager& getFiberManager(
    VirtualEventBase& evb, const FiberManager::Options& opts) { __builtin_trap() /* STUB: not implemented */; }

FiberManager& getFiberManager(
    folly::EventBase& evb, const FiberManager::FrozenOptions& opts) { __builtin_trap() /* STUB: not implemented */; }

FiberManager& getFiberManager(
    VirtualEventBase& evb, const FiberManager::FrozenOptions& opts) { __builtin_trap() /* STUB: not implemented */; }

} // namespace fibers
} // namespace folly
