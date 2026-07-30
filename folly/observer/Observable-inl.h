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

#include <folly/Function.h>

namespace folly {
namespace observer {

namespace detail {

#if FOLLY_CPLUSPLUS >= 202002L && defined(__cpp_concepts) && __cpp_concepts && \
    __has_include(<concepts>)
template <typename T, typename O>
concept HasStaticGetName = requires(O& o) {
  { T::getName(o) } -> std::convertible_to<std::string_view>;
};
#else
template <typename T, typename O>
constexpr bool HasStaticGetName = false;
#endif

template <typename Observable, typename Traits>
class ObserverCreatorContext {
  using T = typename Traits::element_type;

 public:
  template <typename... Args>
  ObserverCreatorContext(Args&&... args)
      : observable_(std::forward<Args>(args)...) { __builtin_trap() /* STUB: not implemented */; }

  ~ObserverCreatorContext() { __builtin_trap() /* STUB: not implemented */; }

  void setCore(observer_detail::Core::WeakPtr coreWeak) { __builtin_trap() /* STUB: not implemented */; }

  std::shared_ptr<const T> get() { __builtin_trap() /* STUB: not implemented */; }

  observer_detail::Core::Ptr update() noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename F>
  void subscribe(F&& callback) { __builtin_trap() /* STUB: not implemented */; }

  std::string getName() { __builtin_trap() /* STUB: not implemented */; }

 private:
  mutable SharedMutex updateLock_;
  struct State {
    bool updateValue(std::shared_ptr<const T> newValue) { __builtin_trap() /* STUB: not implemented */; }

    std::shared_ptr<const T> value;
    bool updateRequested{false};
  };
  folly::Synchronized<State> state_;

  observer_detail::Core::WeakPtr coreWeak_;

  Observable observable_;
};

} // namespace detail

// This master shared_ptr allows grabbing derived weak_ptrs, pointing to the
// the same Context object, but using a separate reference count. Primary
// shared_ptr destructor then blocks until all shared_ptrs obtained from
// derived weak_ptrs are released.
template <typename Observable, typename Traits>
class ObserverCreator<Observable, Traits>::ContextPrimaryPtr {
 public:
  explicit ContextPrimaryPtr(std::shared_ptr<Context> context)
      : contextPrimary_(std::move(context)),
        context_(
            contextPrimary_.get(), [destroyBaton = destroyBaton_](Context*) {
              destroyBaton->post();
            }) { __builtin_trap() /* STUB: not implemented */; }
  ~ContextPrimaryPtr() { __builtin_trap() /* STUB: not implemented */; }
  ContextPrimaryPtr(const ContextPrimaryPtr&) = delete;
  ContextPrimaryPtr(ContextPrimaryPtr&&) = default;
  ContextPrimaryPtr& operator=(const ContextPrimaryPtr&) = delete;
  ContextPrimaryPtr& operator=(ContextPrimaryPtr&&) = default;

  Context* operator->() const { __builtin_trap() /* STUB: not implemented */; }

  std::weak_ptr<Context> get_weak() { __builtin_trap() /* STUB: not implemented */; }

 private:
  std::shared_ptr<folly::Baton<>> destroyBaton_{
      std::make_shared<folly::Baton<>>()};
  std::shared_ptr<Context> contextPrimary_;
  std::shared_ptr<Context> context_;
};

template <typename Observable, typename Traits>
class ObserverCreator<Observable, Traits>::NamedCreator {
 public:
  NamedCreator(
      std::string nameP, folly::Function<std::shared_ptr<const T>()> creatorP)
      : name_(std::move(nameP)), creator_(std::move(creatorP)) { __builtin_trap() /* STUB: not implemented */; }

  std::shared_ptr<const T> operator()() { __builtin_trap() /* STUB: not implemented */; }

  const std::string& getName() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  std::string name_;
  folly::Function<std::shared_ptr<const T>()> creator_;
};

template <typename Observable, typename Traits>
template <typename... Args>
ObserverCreator<Observable, Traits>::ObserverCreator(Args&&... args)
    : context_(std::make_shared<Context>(std::forward<Args>(args)...)) { __builtin_trap() /* STUB: not implemented */; }

template <typename Observable, typename Traits>
Observer<typename ObserverCreator<Observable, Traits>::T>
ObserverCreator<Observable, Traits>::getObserver() && { __builtin_trap() /* STUB: not implemented */; }
} // namespace observer
} // namespace folly
