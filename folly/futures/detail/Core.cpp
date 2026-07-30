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

#include <folly/futures/detail/Core.h>

#include <new>

#include <fmt/core.h>
#include <folly/Utility.h>
#include <folly/lang/Assume.h>

namespace folly {
namespace futures {
namespace detail {

namespace {

template <class Enum>
void terminate_unexpected_state(fmt::string_view context, Enum state) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

void UniqueDeleter::operator()(DeferredExecutor* ptr) { __builtin_trap() /* STUB: not implemented */; }

KeepAliveOrDeferred::KeepAliveOrDeferred(KeepAliveOrDeferred&& other) noexcept
    : state_(other.state_) { __builtin_trap() /* STUB: not implemented */; }

KeepAliveOrDeferred::~KeepAliveOrDeferred() { __builtin_trap() /* STUB: not implemented */; }

KeepAliveOrDeferred& KeepAliveOrDeferred::operator=(
    KeepAliveOrDeferred&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

DeferredExecutor* KeepAliveOrDeferred::getDeferredExecutor() const noexcept { __builtin_trap() /* STUB: not implemented */; }

Executor* KeepAliveOrDeferred::getKeepAliveExecutor() const noexcept { __builtin_trap() /* STUB: not implemented */; }

KeepAliveOrDeferred::KA KeepAliveOrDeferred::stealKeepAlive() && noexcept { __builtin_trap() /* STUB: not implemented */; }

KeepAliveOrDeferred::DW KeepAliveOrDeferred::stealDeferred() && noexcept { __builtin_trap() /* STUB: not implemented */; }

KeepAliveOrDeferred KeepAliveOrDeferred::copy() const { __builtin_trap() /* STUB: not implemented */; }

/* explicit */ KeepAliveOrDeferred::operator bool() const noexcept { __builtin_trap() /* STUB: not implemented */; }

void DeferredExecutor::addFrom(
    Executor::KeepAlive<>&& completingKA,
    Executor::KeepAlive<>::KeepAliveFunc func) { __builtin_trap() /* STUB: not implemented */; }

Executor* DeferredExecutor::getExecutor() const { __builtin_trap() /* STUB: not implemented */; }

void DeferredExecutor::setExecutor(
    folly::Executor::KeepAlive<> executor, bool inlineUnsafe) { __builtin_trap() /* STUB: not implemented */; }

void DeferredExecutor::setNestedExecutors(
    std::vector<DeferredWrapper> executors) { __builtin_trap() /* STUB: not implemented */; }

void DeferredExecutor::detach() { __builtin_trap() /* STUB: not implemented */; }

DeferredWrapper DeferredExecutor::copy() { __builtin_trap() /* STUB: not implemented */; }

/* static */ DeferredWrapper DeferredExecutor::create() { __builtin_trap() /* STUB: not implemented */; }

DeferredExecutor::DeferredExecutor() { __builtin_trap() /* STUB: not implemented */; }

void DeferredExecutor::acquire() { __builtin_trap() /* STUB: not implemented */; }

void DeferredExecutor::release() { __builtin_trap() /* STUB: not implemented */; }

InterruptHandler::~InterruptHandler() = default;

void InterruptHandler::acquire() { __builtin_trap() /* STUB: not implemented */; }

void InterruptHandler::release() { __builtin_trap() /* STUB: not implemented */; }

bool CoreBase::hasResult() const noexcept { __builtin_trap() /* STUB: not implemented */; }

DeferredWrapper CoreBase::stealDeferredExecutor() { __builtin_trap() /* STUB: not implemented */; }

void CoreBase::raise(exception_wrapper e) { __builtin_trap() /* STUB: not implemented */; }

void CoreBase::initCopyInterruptHandlerFrom(const CoreBase& other) { __builtin_trap() /* STUB: not implemented */; }

class CoreBase::CoreAndCallbackReference {
 public:
  explicit CoreAndCallbackReference(CoreBase* core) noexcept : core_(core) { __builtin_trap() /* STUB: not implemented */; }

  ~CoreAndCallbackReference() noexcept { __builtin_trap() /* STUB: not implemented */; }

  CoreAndCallbackReference(CoreAndCallbackReference const& o) = delete;
  CoreAndCallbackReference& operator=(CoreAndCallbackReference const& o) =
      delete;
  CoreAndCallbackReference& operator=(CoreAndCallbackReference&&) = delete;

  CoreAndCallbackReference(CoreAndCallbackReference&& o) noexcept
      : core_(std::exchange(o.core_, nullptr)) { __builtin_trap() /* STUB: not implemented */; }

  CoreBase* getCore() const noexcept { __builtin_trap() /* STUB: not implemented */; }

 private:
  void detach() noexcept { __builtin_trap() /* STUB: not implemented */; }

  CoreBase* core_{nullptr};
};

CoreBase::~CoreBase() { __builtin_trap() /* STUB: not implemented */; }

void CoreBase::setCallback_(
    Callback&& callback,
    std::shared_ptr<folly::RequestContext>&& context,
    futures::detail::InlineContinuation allowInline) { __builtin_trap() /* STUB: not implemented */; }

void CoreBase::setResult_(Executor::KeepAlive<>&& completingKA) { __builtin_trap() /* STUB: not implemented */; }

void CoreBase::setProxy_(CoreBase* proxy) { __builtin_trap() /* STUB: not implemented */; }

// May be called at most once.
void CoreBase::doCallback(
    Executor::KeepAlive<>&& completingKA, State priorState) { __builtin_trap() /* STUB: not implemented */; }

void CoreBase::proxyCallback(State priorState) { __builtin_trap() /* STUB: not implemented */; }

void CoreBase::detachOne() noexcept { __builtin_trap() /* STUB: not implemented */; }

void CoreBase::derefCallback() noexcept { __builtin_trap() /* STUB: not implemented */; }

bool CoreBase::destroyDerived() noexcept { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_USE_EXTERN_FUTURE_UNIT
template class Core<folly::Unit>;
#endif

} // namespace detail
} // namespace futures
} // namespace folly
