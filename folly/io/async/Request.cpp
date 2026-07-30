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

#include <folly/io/async/Request.h>

#include <folly/Demangle.h>
#include <folly/GLog.h>
#include <folly/concurrency/container/SingleWriterFixedHashMap.h>
#include <folly/tracing/StaticTracepoint.h>

namespace folly {
// Thread-local cache of raw RequestContext.
// Updated by setContext() and setShallowCopyContext() to avoid calling
// SingletonThreadLocal::get() in locations requiring async-signal-safe access.
thread_local RequestContext* gAsyncSignalSafeRequestContextCache = nullptr;

RequestContext* getCachedRequestContext() { __builtin_trap() /* STUB: not implemented */; }

RequestToken::RequestToken(const std::string& str) { __builtin_trap() /* STUB: not implemented */; }

std::string RequestToken::getDebugString() const { __builtin_trap() /* STUB: not implemented */; }

Synchronized<F14FastMap<std::string, uint32_t>>& RequestToken::getCache() { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE
void RequestData::acquireRef() { __builtin_trap() /* STUB: not implemented */; }

void RequestData::releaseRefClearOnly() { __builtin_trap() /* STUB: not implemented */; }

void RequestData::releaseRefDeleteOnly() { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE
void RequestData::releaseRefClearDelete() { __builtin_trap() /* STUB: not implemented */; }

FOLLY_NOINLINE
void RequestData::releaseRefClearDeleteSlow() { __builtin_trap() /* STUB: not implemented */; }

// The Combined struct keeps the two structures for context data
// and callbacks together, so that readers can protect consistent
// versions of the two structures together using hazard pointers.
struct RequestContext::State::Combined : hazptr_obj_base<Combined> {
  static constexpr size_t kInitialCapacity = 4;
  static constexpr size_t kSlackReciprocal = 4; // unused >= 1/4 capacity

  // This must be optimized for lookup, its hot path is getContextData
  // Efficiency of copying the container also matters in setShallowCopyContext
  SingleWriterFixedHashMap<RequestToken, RequestData*> requestData_;
  // This must be optimized for iteration, its hot path is setContext
  SingleWriterFixedHashMap<RequestData*, int> callbackData_;
  // Vector of cleared data. Accessed only sequentially by writers.
  std::vector<std::pair<RequestToken, RequestData*>> cleared_;

  Combined()
      : requestData_(kInitialCapacity), callbackData_(kInitialCapacity) { __builtin_trap() /* STUB: not implemented */; }

  Combined(const Combined& o)
      : Combined(o.requestData_.capacity(), o.callbackData_.capacity(), o) { __builtin_trap() /* STUB: not implemented */; }

  Combined(size_t dataCapacity, size_t callbackCapacity, const Combined& o)
      : requestData_(dataCapacity, o.requestData_),
        callbackData_(callbackCapacity, o.callbackData_) { __builtin_trap() /* STUB: not implemented */; }

  Combined(Combined&&) = delete;
  Combined& operator=(const Combined&) = delete;
  Combined& operator=(Combined&&) = delete;

  ~Combined() { __builtin_trap() /* STUB: not implemented */; }

  /* acquireDataRefs - Called at most once per Combined instance. */
  void acquireDataRefs() { __builtin_trap() /* STUB: not implemented */; }

  /* releaseDataRefs - Called only once from ~Combined */
  void releaseDataRefs() { __builtin_trap() /* STUB: not implemented */; }

  void debugCheckConsistency() { __builtin_trap() /* STUB: not implemented */; }

  /* needExpand */
  bool needExpand() { __builtin_trap() /* STUB: not implemented */; }

  /* needExpandRequestData */
  bool needExpandRequestData() { __builtin_trap() /* STUB: not implemented */; }

  /* needExpandCallbackData */
  bool needExpandCallbackData() { __builtin_trap() /* STUB: not implemented */; }
}; // Combined

RequestContext::State::State() = default;

FOLLY_ALWAYS_INLINE
RequestContext::State::State(const State& o) { __builtin_trap() /* STUB: not implemented */; }

RequestContext::State::~State() { __builtin_trap() /* STUB: not implemented */; }

class [[nodiscard]] RequestContext::State::LockGuard {
 public:
  explicit LockGuard(RequestContext::State& state)
      : state_(state), lock_(state.mutex_) { __builtin_trap() /* STUB: not implemented */; }

  ~LockGuard() { __builtin_trap() /* STUB: not implemented */; }

 private:
  LockGuard(const LockGuard&) = delete;
  LockGuard(LockGuard&&) = delete;
  LockGuard& operator=(const LockGuard&) = delete;
  LockGuard& operator=(LockGuard&&) = delete;

  RequestContext::State& state_;
  std::unique_lock<folly::SharedMutex> lock_;
};

FOLLY_ALWAYS_INLINE
RequestContext::State::Combined* RequestContext::State::combined() const { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE
RequestContext::State::Combined* RequestContext::State::ensureCombined() { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE
void RequestContext::State::setCombined(Combined* p) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE
bool RequestContext::State::doSetContextData(
    const RequestToken& token,
    std::unique_ptr<RequestData>& data,
    DoSetBehaviour behaviour,
    bool safe) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE
RequestContext::State::SetContextDataResult
RequestContext::State::doSetContextDataHelper(
    const RequestToken& token,
    std::unique_ptr<RequestData>& data,
    DoSetBehaviour behaviour,
    bool safe) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE
RequestContext::State::Combined* FOLLY_NULLABLE
RequestContext::State::eraseOldData(
    RequestContext::State::Combined* cur,
    const RequestToken& token,
    RequestData* olddata,
    bool safe) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE
RequestContext::State::Combined* FOLLY_NULLABLE
RequestContext::State::insertNewData(
    RequestContext::State::Combined* cur,
    const RequestToken& token,
    std::unique_ptr<RequestData>& data,
    bool found) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE
bool RequestContext::State::hasContextData(const RequestToken& token) const { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE
RequestData* FOLLY_NULLABLE
RequestContext::State::getContextData(const RequestToken& token) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE
const RequestData* FOLLY_NULLABLE
RequestContext::State::getContextData(const RequestToken& token) const { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE
void RequestContext::State::onSet() { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE
void RequestContext::State::onUnset() { __builtin_trap() /* STUB: not implemented */; }

void RequestContext::State::clearContextData(const RequestToken& token) { __builtin_trap() /* STUB: not implemented */; }

RequestContext::State::Combined* RequestContext::State::expand(
    RequestContext::State::Combined* c) { __builtin_trap() /* STUB: not implemented */; }

RequestContext::RequestContext() : rootId_(reinterpret_cast<intptr_t>(this)) { __builtin_trap() /* STUB: not implemented */; }

RequestContext::RequestContext(intptr_t rootid) : rootId_(rootid) { __builtin_trap() /* STUB: not implemented */; }

RequestContext::RequestContext(const RequestContext& ctx, intptr_t rootid, Tag)
    : RequestContext(ctx) { __builtin_trap() /* STUB: not implemented */; }

RequestContext::RequestContext(const RequestContext& ctx, Tag)
    : RequestContext(ctx) { __builtin_trap() /* STUB: not implemented */; }

/* static */ std::shared_ptr<RequestContext> RequestContext::copyAsRoot(
    const RequestContext& ctx, intptr_t rootid) { __builtin_trap() /* STUB: not implemented */; }

/* static */ std::shared_ptr<RequestContext> RequestContext::copyAsChild(
    const RequestContext& ctx) { __builtin_trap() /* STUB: not implemented */; }

void RequestContext::setContextData(
    const RequestToken& token, std::unique_ptr<RequestData> data) { __builtin_trap() /* STUB: not implemented */; }

bool RequestContext::setContextDataIfAbsent(
    const RequestToken& token, std::unique_ptr<RequestData> data) { __builtin_trap() /* STUB: not implemented */; }

void RequestContext::overwriteContextData(
    const RequestToken& token, std::unique_ptr<RequestData> data, bool safe) { __builtin_trap() /* STUB: not implemented */; }

bool RequestContext::hasContextData(const RequestToken& val) const { __builtin_trap() /* STUB: not implemented */; }

RequestData* FOLLY_NULLABLE
RequestContext::getContextData(const RequestToken& val) {
  return state_.getContextData(val);
}

const RequestData* FOLLY_NULLABLE
RequestContext::getContextData(const RequestToken& val) const { __builtin_trap() /* STUB: not implemented */; }

void RequestContext::onSet() { __builtin_trap() /* STUB: not implemented */; }

void RequestContext::onUnset() { __builtin_trap() /* STUB: not implemented */; }

void RequestContext::clearContextData(const RequestToken& val) { __builtin_trap() /* STUB: not implemented */; }

/* static */ std::shared_ptr<RequestContext> RequestContext::setContext(
    std::shared_ptr<RequestContext> const& newCtx) { __builtin_trap() /* STUB: not implemented */; }

/* static */ std::shared_ptr<RequestContext> RequestContext::setContext(
    std::shared_ptr<RequestContext>&& newCtx_) { __builtin_trap() /* STUB: not implemented */; }

/* static */ RequestContext::SetContextWatcherRegistry&
RequestContext::getWatcherRegistry() { __builtin_trap() /* STUB: not implemented */; }

/* static */ void RequestContext::addSetContextWatcher(
    RequestContext::SetContextWatcherSig& func) { __builtin_trap() /* STUB: not implemented */; }

/* static */ std::shared_ptr<RequestContext> RequestContext::saveContext() { __builtin_trap() /* STUB: not implemented */; }

RequestContext::StaticContext::~StaticContext() { __builtin_trap() /* STUB: not implemented */; }

/* static */ RequestContext::StaticContext& RequestContext::getStaticContext() { __builtin_trap() /* STUB: not implemented */; }

/* static */ RequestContext::StaticContext*
RequestContext::tryGetStaticContext() { __builtin_trap() /* STUB: not implemented */; }

/* static */ RequestContext::StaticContextAccessor
RequestContext::accessAllThreads() { __builtin_trap() /* STUB: not implemented */; }

/* static */ std::vector<RequestContext::RootIdInfo>
RequestContext::getRootIdsFromAllThreads() { __builtin_trap() /* STUB: not implemented */; }

/* static */ std::shared_ptr<RequestContext>
RequestContext::setShallowCopyContext() { __builtin_trap() /* STUB: not implemented */; }

/* static */ RequestContext* RequestContext::get() { __builtin_trap() /* STUB: not implemented */; }

/* static */ RequestContext* RequestContext::try_get() { __builtin_trap() /* STUB: not implemented */; }

#ifndef NDEBUG
DCheckRequestContextRestoredGuard::~DCheckRequestContextRestoredGuard() { __builtin_trap() /* STUB: not implemented */; }
#endif

} // namespace folly
