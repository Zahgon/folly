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

#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <tuple>
#include <utility>

#include <glog/logging.h>

namespace folly {

namespace detail {

struct MergingCancellationStateTag {};

// Internal cancellation state object.
class CancellationState {
 public:
  [[nodiscard]] static CancellationStateSourcePtr create();

 protected:
  // Constructed initially with a CancellationSource reference count of 1.
  CancellationState() noexcept;
  // Constructed initially with a CancellationToken reference count of 1.
  explicit CancellationState(MergingCancellationStateTag) noexcept;

  virtual ~CancellationState();

  friend struct CancellationStateTokenDeleter;
  friend struct CancellationStateSourceDeleter;

  void removeTokenReference() noexcept;
  void removeSourceReference() noexcept;

 public:
  [[nodiscard]] CancellationStateTokenPtr addTokenReference() noexcept;

  [[nodiscard]] CancellationStateSourcePtr addSourceReference() noexcept;

  bool tryAddCallback(
      CancellationCallback* callback,
      bool incrementRefCountIfSuccessful) noexcept;

  void removeCallback(CancellationCallback* callback) noexcept;

  bool isCancellationRequested() const noexcept;
  bool canBeCancelled() const noexcept;

  // Request cancellation.
  // Return 'true' if cancellation had already been requested.
  // Return 'false' if this was the first thread to request
  // cancellation.
  bool requestCancellation() noexcept;

 private:
  void lock() noexcept;
  void unlock() noexcept;
  void unlockAndIncrementTokenCount() noexcept;
  void unlockAndDecrementTokenCount() noexcept;
  bool tryLockAndCancelUnlessCancelled() noexcept;

  template <typename Predicate>
  bool tryLock(Predicate predicate) noexcept;

  static bool canBeCancelled(std::uint64_t state) noexcept;
  static bool isCancellationRequested(std::uint64_t state) noexcept;
  static bool isLocked(std::uint64_t state) noexcept;

  static constexpr std::uint64_t kCancellationRequestedFlag = 1;
  static constexpr std::uint64_t kLockedFlag = 2;
  static constexpr std::uint64_t kMergingFlag = 4;
  static constexpr std::uint64_t kTokenReferenceCountIncrement = 8;
  static constexpr std::uint64_t kSourceReferenceCountIncrement =
      std::uint64_t(1) << 34u;
  static constexpr std::uint64_t kTokenReferenceCountMask =
      (kSourceReferenceCountIncrement - 1u) -
      (kTokenReferenceCountIncrement - 1u);
  static constexpr std::uint64_t kSourceReferenceCountMask =
      std::numeric_limits<std::uint64_t>::max() -
      (kSourceReferenceCountIncrement - 1u);

  // Bit 0 - Cancellation Requested
  // Bit 1 - Locked Flag
  // Bit 2 - MergingCancellationState Flag
  // Bits 3-33  - Token reference count (max ~2 billion)
  // Bits 34-63 - Source reference count (max ~1 billion)
  std::atomic<std::uint64_t> state_;
  CancellationCallback* head_{nullptr};
  std::thread::id signallingThreadId_;
};

template <typename... Data>
class CancellationStateWithData : public CancellationState {
  template <typename... Args>
  CancellationStateWithData(Args&&... data);

 public:
  template <typename... Args>
  [[nodiscard]] static std::
      pair<CancellationStateSourcePtr, std::tuple<Data...>*>
      create(Args&&... data);

 private:
  std::tuple<Data...> data_;
};

inline void CancellationStateTokenDeleter::operator()(
    CancellationState* state) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void CancellationStateSourceDeleter::operator()(
    CancellationState* state) noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

inline CancellationToken::CancellationToken(
    const CancellationToken& other) noexcept
    : state_() { __builtin_trap() /* STUB: not implemented */; }

inline CancellationToken::CancellationToken(CancellationToken&& other) noexcept
    : state_(std::move(other.state_)) { __builtin_trap() /* STUB: not implemented */; }

inline CancellationToken& CancellationToken::operator=(
    const CancellationToken& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline CancellationToken& CancellationToken::operator=(
    CancellationToken&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline bool CancellationToken::isCancellationRequested() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline bool CancellationToken::canBeCancelled() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void CancellationToken::swap(CancellationToken& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline CancellationToken::CancellationToken(
    detail::CancellationStateTokenPtr state) noexcept
    : state_(std::move(state)) { __builtin_trap() /* STUB: not implemented */; }

inline bool operator==(
    const CancellationToken& a, const CancellationToken& b) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline bool operator!=(
    const CancellationToken& a, const CancellationToken& b) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline CancellationSource::CancellationSource()
    : state_(detail::CancellationState::create()) { __builtin_trap() /* STUB: not implemented */; }

inline CancellationSource::CancellationSource(
    const CancellationSource& other) noexcept
    : state_() { __builtin_trap() /* STUB: not implemented */; }

inline CancellationSource::CancellationSource(
    CancellationSource&& other) noexcept
    : state_(std::move(other.state_)) { __builtin_trap() /* STUB: not implemented */; }

inline CancellationSource& CancellationSource::operator=(
    const CancellationSource& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline CancellationSource& CancellationSource::operator=(
    CancellationSource&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline CancellationSource CancellationSource::invalid() noexcept { __builtin_trap() /* STUB: not implemented */; }

inline bool CancellationSource::isCancellationRequested() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline bool CancellationSource::canBeCancelled() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline CancellationToken CancellationSource::getToken() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline bool CancellationSource::requestCancellation() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void CancellationSource::swap(CancellationSource& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline CancellationSource::CancellationSource(
    detail::CancellationStateSourcePtr&& state) noexcept
    : state_(std::move(state)) { __builtin_trap() /* STUB: not implemented */; }

template <typename Callable>
  requires std::is_constructible<CancellationCallback::VoidFunction, Callable>::
               value
inline CancellationCallback::CancellationCallback(
    CancellationToken&& ct, Callable&& callable)
    : next_(nullptr),
      prevNext_(nullptr),
      state_(nullptr),
      callback_(static_cast<Callable&&>(callable)),
      destructorHasRunInsideCallback_(nullptr),
      callbackCompleted_(false) { __builtin_trap() /* STUB: not implemented */; }

template <typename Callable>
  requires std::is_constructible<CancellationCallback::VoidFunction, Callable>::
               value
inline CancellationCallback::CancellationCallback(
    const CancellationToken& ct, Callable&& callable)
    : next_(nullptr),
      prevNext_(nullptr),
      state_(nullptr),
      callback_(static_cast<Callable&&>(callable)),
      destructorHasRunInsideCallback_(nullptr),
      callbackCompleted_(false) { __builtin_trap() /* STUB: not implemented */; }

inline CancellationCallback::~CancellationCallback() { __builtin_trap() /* STUB: not implemented */; }

inline void CancellationCallback::invokeCallback() noexcept { __builtin_trap() /* STUB: not implemented */; }

namespace detail {

inline CancellationStateSourcePtr CancellationState::create() { __builtin_trap() /* STUB: not implemented */; }

inline CancellationState::CancellationState() noexcept
    : state_(kSourceReferenceCountIncrement) { __builtin_trap() /* STUB: not implemented */; }
inline CancellationState::CancellationState(
    MergingCancellationStateTag) noexcept
    : state_(kTokenReferenceCountIncrement | kMergingFlag) { __builtin_trap() /* STUB: not implemented */; }

inline CancellationStateTokenPtr
CancellationState::addTokenReference() noexcept { __builtin_trap() /* STUB: not implemented */; }

// This `alignas()` is here because "create" will going to allocate this
// back-to-back with our `CancellationCallback` array.
class alignas(CancellationState) alignas(CancellationCallback)
    MergingCancellationState : public CancellationState {
  // There's a noticeable perf gain from specializing the constructors
  struct CopyTag {};
  struct MoveTag {};
  struct CopyMoveTag {};

  explicit MergingCancellationState();

  CancellationCallback* callbackEnd_; // byte after the last callback

 public:
  // Ctors are a private implementation detail of the create*() factory funcs
  explicit MergingCancellationState(
      CopyTag, size_t nCopy, const CancellationToken** copyToks);
  explicit MergingCancellationState(
      MoveTag, size_t nMove, CancellationToken** moveToks);
  explicit MergingCancellationState(
      CopyMoveTag,
      size_t nCopy,
      const CancellationToken** copyToks,
      size_t nMove,
      CancellationToken** moveToks);
  ~MergingCancellationState() override;

  static CancellationStateTokenPtr createCopy(
      size_t nCopy, const CancellationToken** copyToks);
  static CancellationStateTokenPtr createMove(
      size_t nMove, CancellationToken** moveToks);
  static CancellationStateTokenPtr createCopyMove(
      size_t nCopy,
      const CancellationToken** copyToks,
      size_t nMove,
      CancellationToken** moveToks);
  void destroy() noexcept;
};

inline void CancellationState::removeTokenReference() noexcept { __builtin_trap() /* STUB: not implemented */; }

inline CancellationStateSourcePtr
CancellationState::addSourceReference() noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void CancellationState::removeSourceReference() noexcept { __builtin_trap() /* STUB: not implemented */; }

inline bool CancellationState::isCancellationRequested() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline bool CancellationState::canBeCancelled() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline bool CancellationState::canBeCancelled(std::uint64_t state) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline bool CancellationState::isCancellationRequested(
    std::uint64_t state) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline bool CancellationState::isLocked(std::uint64_t state) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename... Data>
struct WithDataTag {};

template <typename... Data>
template <typename... Args>
CancellationStateWithData<Data...>::CancellationStateWithData(Args&&... data)
    : data_(std::forward<Args>(data)...) { __builtin_trap() /* STUB: not implemented */; }

template <typename... Data>
template <typename... Args>
std::pair<CancellationStateSourcePtr, std::tuple<Data...>*>
CancellationStateWithData<Data...>::create(Args&&... data) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

template <typename... Data, typename... Args>
std::pair<CancellationSource, std::tuple<Data...>*> CancellationSource::create(
    detail::WithDataTag<Data...>, Args&&... data) { __builtin_trap() /* STUB: not implemented */; }

template <typename... Ts>
CancellationToken cancellation_token_merge_fn::operator()(
    Ts&&... tokens) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
