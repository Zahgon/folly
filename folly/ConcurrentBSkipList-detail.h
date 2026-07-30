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

// ConcurrentBSkipList-detail.h — Internal seqlock primitive, node types, and
// allocator support for ConcurrentBSkipList. Included by ConcurrentBSkipList.h.
// Do NOT include directly.

#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <memory>
#include <optional>
#include <type_traits>
#include <utility>
#include <variant>

#include <glog/logging.h>
#include <folly/Portability.h>
#include <folly/Utility.h>
#include <folly/lang/Align.h>
#include <folly/portability/Asm.h>
#include <folly/synchronization/RWSpinLock.h>
#include <folly/synchronization/RelaxedAtomic.h>
#include <folly/synchronization/SanitizeThread.h>

namespace folly {
// Separate (SoA): parallel keys_[] and payloads_[] arrays.
// Inline (AoS): interleaved {key, payload} records per slot.
enum class LeafStoragePolicy {
  Separate,
  Inline,
};

// How Skipper reads a key slot under concurrent writes. Default per T:
//   trivially-copyable + lock-free hardware atomic (≤8B) -> RelaxedAtomic
//   otherwise                                            -> Locked
enum class KeyReadPolicy {
  // Acquire the leaf shared mutex on every read. Always correct.
  Locked,
  // Atomic load (relaxed). T must be hardware-atomic + trivially copyable
  // (e.g. uint32_t, uint64_t, 16B struct on x86 with cmpxchg16b).
  RelaxedAtomic,
};

template <
    typename,
    typename,
    int,
    folly::KeyReadPolicy,
    folly::LeafStoragePolicy,
    typename>
class ConcurrentBSkipList;
} // namespace folly

namespace folly::bskip_detail {

// ---------------------------------------------------------------------------
// Seqlock for ConcurrentBSkipList OLC reader/writer bracketing.
//
// Standard seqlock protocol:
//   Writer: store(version+1, relaxed) → fence(release) → write data →
//           store(version+2, release)
//   Reader: load(version, acquire) → read data → fence(acquire) →
//           load(version, relaxed) → compare
//
// Key design choices:
//   - Typed field access (AtomicSlot<T>) instead of byte-at-a-time
//     memcpy. A 16-byte key read is one vmovdqa/ldp instruction.
//     Possible because we restrict keys to hardware-atomic types
//     (static_assert in InternalTraits).
//   - Spin-retry on odd version (writer in flight) before returning
//     to the caller, sized to absorb brief alloc-free insert epochs.
//   - RAII WriteGuard tied to the node's seqlock lifetime.
//
// Writers must be externally synchronized (node mutex held).
// ---------------------------------------------------------------------------

class Seqlock {
 public:
  class WriteGuard : folly::NonCopyableNonMovable {
   public:
    explicit WriteGuard(Seqlock& seq) : seq_(seq) { __builtin_trap() /* STUB: not implemented */; }
    ~WriteGuard() { __builtin_trap() /* STUB: not implemented */; }

   private:
    Seqlock& seq_;
  };

  // NOTE: caller must hold the node mutex for the lifetime of this guard.
  // Only one writer may increment the seqlock at a time.
  [[nodiscard]] WriteGuard writeGuard() { __builtin_trap() /* STUB: not implemented */; }

  template <int kReadSpins>
  uint32_t readBegin() const { __builtin_trap() /* STUB: not implemented */; }

  bool validate(uint32_t v) const { __builtin_trap() /* STUB: not implemented */; }

  bool isInWriteEpoch() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  // Writer is externally synchronized (node mutex held). Relaxed store is
  // sufficient; the release fence orders it before subsequent data writes.
  void beginWrite() { __builtin_trap() /* STUB: not implemented */; }

  void endWrite() { __builtin_trap() /* STUB: not implemented */; }

  void annotateVersionField(const char* file, int line) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  mutable std::atomic<uint32_t> version_;
};

// ---------------------------------------------------------------------------
// Node types, storage primitives, and allocator support
// ---------------------------------------------------------------------------

// Zero-size payload slot for [[no_unique_address]] in void-payload templates.
using Empty = std::monostate;

enum class BSkipTestHookEvent {
  ProbeNextLeafLoadNext,
  ProbeNextLeafValidateNext,
  OlcLoadNext,
  LeafKeyPostLoadValidate,
  SplitPublishComplete,
};

// Signature defined unconditionally so callers compile regardless of whether
// FOLLY_BSKIP_TEST_HOOKS is set; only bodies depend on the macro.
using BSkipTestHook = void (*)(
    BSkipTestHookEvent event,
    std::memory_order order,
    const void* node,
    const void* peer);

#ifdef FOLLY_BSKIP_TEST_HOOKS
inline std::atomic<BSkipTestHook> gBSkipTestHook{nullptr};

FOLLY_ALWAYS_INLINE void setBSkipTestHook(BSkipTestHook hook) { __builtin_trap() /* STUB: not implemented */; }

FOLLY_ALWAYS_INLINE void invokeBSkipTestHook(
    BSkipTestHookEvent event,
    std::memory_order order,
    const void* node,
    const void* peer) { __builtin_trap() /* STUB: not implemented */; }
#else
FOLLY_ALWAYS_INLINE void setBSkipTestHook(BSkipTestHook) { __builtin_trap() /* STUB: not implemented */; }
FOLLY_ALWAYS_INLINE void invokeBSkipTestHook(
    BSkipTestHookEvent, std::memory_order, const void*, const void*) { __builtin_trap() /* STUB: not implemented */; }
#endif

// Tuning knobs separated from InternalTraits so they can be adjusted without
// touching the Traits template parameter set.
struct BSkipTuning {
  // Same-leaf optimistic-miss retries before broader escalation. Sized to
  // absorb a brief writer epoch.
  static constexpr int kSeqlockRetries = 3;
  // Cached-path OLC + one root-reload retry before falling back to locked HOH.
  static constexpr int kOlcAttempts = 2;
  // Spin budget for an active writer before AdaptiveReadGuard takes the
  // shared lock. ARM: fewer spins because isb is heavier than x86 pause.
  static constexpr int kReadSpins = folly::kIsArchAArch64 ? 48 : 256;
};

// ---------------------------------------------------------------------------
// Storage primitive for optimistic-read paths. Locked-mode uses plain T
// (leaf mutex provides exclusion); optimistic mode uses AtomicSlot<T>.
// ---------------------------------------------------------------------------

// Lock-free read slot for hardware-atomic T. The atomic load instruction
// IS the bracket: a writer's store either fully precedes or fully follows
// the reader's load and never tears. Readers need no surrounding protocol.
//
// Wraps folly::relaxed_atomic<T>; synthesized copy/move ops let
// std::array element-assignment compile in splitKeys/moveChildren (raw
// std::atomic isn't copyable).
//
// Alignment inherits from std::atomic<T> and is STRICTER than alignof(T)
// when the lock-free instruction is wider than T's natural alignment
// (e.g. 16-byte cmpxchg16b on an 8-byte-aligned 16-byte struct). Do NOT
// replace this wrapper with std::atomic_ref<T> over raw T storage:
// atomic_ref surrenders that alignment guarantee back to the caller AND
// regressed children_ traversal on 16B-key benchmarks (misaligned loads).
template <typename T>
struct AtomicSlot {
  AtomicSlot() = default;
  ~AtomicSlot() = default;
  /* implicit */ AtomicSlot(const T& v) : val_(v) { __builtin_trap() /* STUB: not implemented */; }
  AtomicSlot(const AtomicSlot& o) : val_(o.val_.load()) { __builtin_trap() /* STUB: not implemented */; }
  AtomicSlot(AtomicSlot&& o) noexcept : val_(o.val_.load()) { __builtin_trap() /* STUB: not implemented */; }
  AtomicSlot& operator=(const AtomicSlot& o) { __builtin_trap() /* STUB: not implemented */; }
  AtomicSlot& operator=(AtomicSlot&& o) noexcept { __builtin_trap() /* STUB: not implemented */; }
  AtomicSlot& operator=(const T& v) { __builtin_trap() /* STUB: not implemented */; }
  /* implicit */ operator T() const { __builtin_trap() /* STUB: not implemented */; }

  folly::relaxed_atomic<T> val_;
};

// Non-void PayloadT only (InternalTraits gates instantiation).
template <typename KeyStorage, typename PayloadT>
struct InlineLeafRecord {
  KeyStorage key{};
  PayloadT payload{};
};

namespace detail_hw_atomic {
// Concept so the && short-circuits: std::atomic<void>::is_always_lock_free
// is ill-formed, but trivially_copyable<void> fails first.
template <typename T>
concept Check =
    std::is_trivially_copyable_v<T> && std::atomic<T>::is_always_lock_free;
} // namespace detail_hw_atomic

template <typename T>
inline constexpr bool kIsHardwareAtomic = detail_hw_atomic::Check<T>;

// Optimistic readers may call Comp on stale-but-complete key values
// (hw-atomic guarantees no tearing). The comparator must be safe on any
// complete value — no pointer dereferences, no side effects.
template <typename T>
inline constexpr folly::KeyReadPolicy kDefaultReadPolicy = kIsHardwareAtomic<T>
    ? folly::KeyReadPolicy::RelaxedAtomic
    : folly::KeyReadPolicy::Locked;

// Picks the leaf-slot storage type for a key/value type T:
//   !kOptimistic  → plain T (read under leaf mutex)
//   kOptimistic   → AtomicSlot<T> (single-instruction relaxed atomic load)
template <typename T, bool kOptimistic>
using KeyStorage = std::conditional_t<!kOptimistic, T, AtomicSlot<T>>;

// Same as KeyStorage but Empty when there's no payload at all.
template <typename T, bool kHasValue, bool kOptimistic>
using PayloadStorage =
    std::conditional_t<!kHasValue, Empty, KeyStorage<T, kOptimistic>>;

template <
    typename T,
    typename Comp,
    int B,
    int P,
    folly::KeyReadPolicy ReadPolicy = kDefaultReadPolicy<T>,
    typename PayloadT = void,
    folly::LeafStoragePolicy StoragePolicy = folly::LeafStoragePolicy::Separate>
struct InternalTraits {
  static_assert(B > 1, "B (fanout) must be > 1");
  static_assert(P > 1, "P (promotion denominator) must be > 1");
  static_assert(
      std::numeric_limits<T>::is_specialized,
      "T must have std::numeric_limits specialization for sentinel values");
  static_assert(
      std::is_void_v<PayloadT> || std::is_trivially_copyable_v<PayloadT>,
      "PayloadType must be void or trivially copyable");
  static_assert(
      StoragePolicy != folly::LeafStoragePolicy::Inline ||
          !std::is_void_v<PayloadT>,
      "Inline storage requires a non-void PayloadType");
  static_assert(
      ReadPolicy != folly::KeyReadPolicy::RelaxedAtomic || kIsHardwareAtomic<T>,
      "RelaxedAtomic requires a hardware-atomic key type "
      "(e.g. uint32_t, uint64_t, 16B struct on x86)");
  static_assert(
      ReadPolicy == folly::KeyReadPolicy::Locked || std::is_void_v<PayloadT> ||
          kIsHardwareAtomic<PayloadT>,
      "Optimistic mode with payload requires a hardware-atomic payload type");
  using key_type = T;
  using payload_type = PayloadT;
  static constexpr bool kHasPayload = !std::is_void_v<PayloadT>;
  using PayloadPtr =
      std::conditional_t<kHasPayload, const PayloadT*, std::nullptr_t>;
  static constexpr uint8_t kMaxKeys = B;
  static constexpr uint8_t kPromotionProbInverse = P;
  static constexpr bool kOptimistic =
      ReadPolicy != folly::KeyReadPolicy::Locked;

  using KeyStorage = bskip_detail::KeyStorage<T, kOptimistic>;
  using PayloadStorage =
      bskip_detail::PayloadStorage<PayloadT, kHasPayload, kOptimistic>;
  static constexpr bool kInlinePayload =
      kHasPayload && StoragePolicy == folly::LeafStoragePolicy::Inline;
  static constexpr bool kHasSeparatePayload =
      kHasPayload && StoragePolicy == folly::LeafStoragePolicy::Separate;
  using TombstoneWord = std::conditional_t<
      (B <= 8),
      uint8_t,
      std::conditional_t<
          (B <= 16),
          uint16_t,
          std::conditional_t<(B <= 32), uint32_t, uint64_t>>>;
  static_assert(kMaxKeys <= sizeof(TombstoneWord) * 8);

  // Concrete "negative infinity" under Comp.
  static inline const key_type kMinSentinel =
      Comp{}(std::numeric_limits<T>::min(), std::numeric_limits<T>::max())
      ? std::numeric_limits<T>::min()
      : std::numeric_limits<T>::max();
  // Concrete "positive infinity" under Comp.
  static inline const key_type kMaxSentinel =
      Comp{}(std::numeric_limits<T>::min(), std::numeric_limits<T>::max())
      ? std::numeric_limits<T>::max()
      : std::numeric_limits<T>::min();

  template <typename L, typename R>
  FOLLY_ALWAYS_INLINE static bool less(const L& a, const R& b) { __builtin_trap() /* STUB: not implemented */; }
  template <typename L, typename R>
  FOLLY_ALWAYS_INLINE static bool equal(const L& a, const R& b) { __builtin_trap() /* STUB: not implemented */; }
};

// Optimistic load: reads the slot, then validates. Returns nullopt if a
// writer epoch crossed the read (torn copy is discarded).
template <typename Value, typename Storage, typename Validator>
FOLLY_ALWAYS_INLINE std::optional<Value> loadValidated(
    const Storage& storage, Validator&& validate) { __builtin_trap() /* STUB: not implemented */; }

template <typename NodeAlloc = std::allocator<char>>
struct BSkipAllocator {
  BSkipAllocator() = default;
  explicit BSkipAllocator(const NodeAlloc& a) : alloc(a) { __builtin_trap() /* STUB: not implemented */; }

  template <typename U>
  U* allocate() { __builtin_trap() /* STUB: not implemented */; }

  template <typename U>
  void deallocate(U* ptr) { __builtin_trap() /* STUB: not implemented */; }

  [[no_unique_address]] NodeAlloc alloc;
};

template <typename Traits>
struct BSkipNode;
template <typename Traits>
class BSkipNodeLeaf;
template <typename Traits>
class BSkipNodeInternal;
template <typename Traits, int>
class AdaptiveReadGuard;

// Friend declaration for ConcurrentBSkipList; #undef at end of file.
#define FOLLY_BSKIP_FRIEND_LIST \
  template <                    \
      typename,                 \
      typename,                 \
      int,                      \
      folly::KeyReadPolicy,     \
      folly::LeafStoragePolicy, \
      typename>                 \
  friend class ::folly::ConcurrentBSkipList
template <typename Traits>
struct BSkipNode {
  using T = typename Traits::key_type;
  using KeyStorage = typename Traits::KeyStorage;
  using Seq = Seqlock;

  BSkipNode() { __builtin_trap() /* STUB: not implemented */; }

  // Extracts T out of KeyStorage (AtomicSlot<T> or plain T).
  FOLLY_ALWAYS_INLINE T loadNextMinKey() const { __builtin_trap() /* STUB: not implemented */; }

 protected:
  void annotateBaseRaces() { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_BSKIP_FRIEND_LIST;
  template <typename, int>
  friend class AdaptiveReadGuard;

  // std::atomic: readers pair load(acquire) with the release in
  // publishSplitSibling.
  std::atomic<BSkipNode<Traits>*> next_;
  mutable Seq seq_;
  mutable folly::RWSpinLock mutex_;
  KeyStorage nextMinKey_{Traits::kMaxSentinel};
  folly::relaxed_atomic<uint8_t> numElements_;
  // Set once at allocation; immutable thereafter.
  uint8_t level_{0};
};

// Callers under HOH locks get correct keys. Callers on the optimistic
// (lockfree) path may read stale-but-complete keys (hw-atomic guaranteed);
// they must validate the seqlock after this returns.
template <typename Traits, typename LookupKey, typename LoadKey>
FOLLY_ALWAYS_INLINE uint8_t findFirstGreaterLinear(
    uint8_t begin, uint8_t end, const LookupKey& target, LoadKey&& loadKey) { __builtin_trap() /* STUB: not implemented */; }

template <typename Traits, int kReadSpins = BSkipTuning::kReadSpins>
class AdaptiveReadGuard : folly::NonCopyableNonMovable {
 public:
  explicit AdaptiveReadGuard(BSkipNode<Traits>& node) : node_(node) { __builtin_trap() /* STUB: not implemented */; }

  ~AdaptiveReadGuard() { __builtin_trap() /* STUB: not implemented */; }

  bool valid() const { __builtin_trap() /* STUB: not implemented */; }

  // No-op on the pure-optimistic path. Releases the shared lock earlier than
  // the destructor would; clearing the flag prevents double-unlock.
  void releaseSharedLockEarly() { __builtin_trap() /* STUB: not implemented */; }

 private:
  BSkipNode<Traits>& node_;
  uint32_t version_ = 0;
  bool holdingSharedLock_ = false;
};

// Layout policy. Separate: parallel keys_/payloads_ arrays.
// Inline: AoS records_. BSkipNodeLeaf delegates here so the
// kInlinePayload branches live in one place.
template <typename Traits, bool kInline = Traits::kInlinePayload>
struct LeafStorage;

template <typename Traits>
struct LeafStorage<Traits, /*kInline=*/false> {
  using T = typename Traits::key_type;
  using KeyStorage = typename Traits::KeyStorage;
  using PayloadStorage = typename Traits::PayloadStorage;
  using KeyArray = std::array<KeyStorage, Traits::kMaxKeys>;
  using PayloadArray = std::conditional_t<
      Traits::kHasSeparatePayload,
      std::array<PayloadStorage, Traits::kMaxKeys>,
      Empty>;

  KeyArray keys_{};
  [[no_unique_address]] PayloadArray payloads_{};

  FOLLY_ALWAYS_INLINE T loadKey(uint8_t slot) const { __builtin_trap() /* STUB: not implemented */; }
  FOLLY_ALWAYS_INLINE void storeKey(uint8_t slot, const T& key) { __builtin_trap() /* STUB: not implemented */; }

  template <typename PayloadT>
  FOLLY_ALWAYS_INLINE PayloadT loadPayload(uint8_t slot) const { __builtin_trap() /* STUB: not implemented */; }
  template <typename PayloadT>
  FOLLY_ALWAYS_INLINE void storePayload(uint8_t slot, const PayloadT& payload) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE const KeyStorage& keyStorageAt(uint8_t slot) const { __builtin_trap() /* STUB: not implemented */; }
  FOLLY_ALWAYS_INLINE KeyStorage& keyStorageAt(uint8_t slot) { __builtin_trap() /* STUB: not implemented */; }
  template <bool HasPayload = Traits::kHasSeparatePayload>
  FOLLY_ALWAYS_INLINE const PayloadStorage& payloadStorageAt(uint8_t slot) const
    requires(HasPayload)
  { __builtin_trap() /* STUB: not implemented */; }
  template <bool HasPayload = Traits::kHasSeparatePayload>
  FOLLY_ALWAYS_INLINE PayloadStorage& payloadStorageAt(uint8_t slot)
    requires(HasPayload)
  { __builtin_trap() /* STUB: not implemented */; }

  void shiftElementsRight(uint8_t slot, uint8_t numElements) { __builtin_trap() /* STUB: not implemented */; }

  void clearElement(uint8_t slot) { __builtin_trap() /* STUB: not implemented */; }

  void annotateRaces(const char* file, int line) const { __builtin_trap() /* STUB: not implemented */; }
};

template <typename Traits>
struct LeafStorage<Traits, /*kInline=*/true> {
  using T = typename Traits::key_type;

  std::array<
      InlineLeafRecord<
          typename Traits::KeyStorage,
          typename Traits::PayloadStorage>,
      Traits::kMaxKeys>
      records_{};

  FOLLY_ALWAYS_INLINE T loadKey(uint8_t slot) const { __builtin_trap() /* STUB: not implemented */; }
  FOLLY_ALWAYS_INLINE void storeKey(uint8_t slot, const T& key) { __builtin_trap() /* STUB: not implemented */; }

  template <typename PayloadT>
  FOLLY_ALWAYS_INLINE PayloadT loadPayload(uint8_t slot) const { __builtin_trap() /* STUB: not implemented */; }
  template <typename PayloadT>
  FOLLY_ALWAYS_INLINE void storePayload(uint8_t slot, const PayloadT& payload) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE const typename Traits::KeyStorage& keyStorageAt(
      uint8_t slot) const { __builtin_trap() /* STUB: not implemented */; }
  template <typename PayloadT = typename Traits::payload_type>
  FOLLY_ALWAYS_INLINE const typename Traits::PayloadStorage& payloadStorageAt(
      uint8_t slot) const
    requires(!std::is_void_v<PayloadT>)
  { __builtin_trap() /* STUB: not implemented */; }

  void shiftElementsRight(uint8_t slot, uint8_t numElements) { __builtin_trap() /* STUB: not implemented */; }

  void clearElement(uint8_t slot) { __builtin_trap() /* STUB: not implemented */; }

  void annotateRaces(const char* file, int line) const { __builtin_trap() /* STUB: not implemented */; }
};

template <typename Traits>
class BSkipNodeLeaf : public BSkipNode<Traits> {
  using typename BSkipNode<Traits>::T;

 public:
  struct LeafSearchResult {
    // exactMatch=true: slot of the match. Otherwise: predecessor slot for
    // the insert (n-1 if the new key would go past the end).
    uint8_t slot = 0;
    bool exactMatch = false;
  };

  BSkipNodeLeaf() { __builtin_trap() /* STUB: not implemented */; }

  [[nodiscard]] T minKey() const { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE T loadKey(uint8_t slot) const { __builtin_trap() /* STUB: not implemented */; }
  FOLLY_ALWAYS_INLINE const typename Traits::KeyStorage& keyStorageAt(
      uint8_t slot) const { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE void storeKey(uint8_t slot, const T& key) { __builtin_trap() /* STUB: not implemented */; }

  template <typename RequestedPayload = typename Traits::payload_type>
  FOLLY_ALWAYS_INLINE RequestedPayload loadPayload(uint8_t slot) const
    requires(Traits::kHasPayload && !std::is_void_v<RequestedPayload>)
  { __builtin_trap() /* STUB: not implemented */; }
  template <typename RequestedPayload = typename Traits::payload_type>
  FOLLY_ALWAYS_INLINE const typename Traits::PayloadStorage& payloadStorageAt(
      uint8_t slot) const
    requires(Traits::kHasPayload && !std::is_void_v<RequestedPayload>)
  { __builtin_trap() /* STUB: not implemented */; }

  template <typename RequestedPayload = typename Traits::payload_type>
  FOLLY_ALWAYS_INLINE void storePayload(
      uint8_t slot, const RequestedPayload& payload)
    requires(Traits::kHasPayload && !std::is_void_v<RequestedPayload>)
  { __builtin_trap() /* STUB: not implemented */; }

  template <typename LookupKey>
  LeafSearchResult findLeafSlot(const LookupKey& k) const { __builtin_trap() /* STUB: not implemented */; }

  uint8_t splitKeys(
      BSkipNodeLeaf<Traits>* dest, uint8_t splitIndex, uint8_t destSlot) { __builtin_trap() /* STUB: not implemented */; }

  // Run under leaf mutex + seqlock write epoch; relaxed load.
  bool tombstoned(uint8_t slot) const { __builtin_trap() /* STUB: not implemented */; }
  // Run under leaf mutex + seqlock write epoch; relaxed store.
  void setTombstone(uint8_t slot) { __builtin_trap() /* STUB: not implemented */; }
  void clearTombstone(uint8_t slot) { __builtin_trap() /* STUB: not implemented */; }

  AdaptiveReadGuard<Traits> adaptiveRead() { __builtin_trap() /* STUB: not implemented */; }

  using PayloadPtr = typename Traits::PayloadPtr;

  // Insert key + payload + bump numElements. Caller must already be in a
  // seqlock write epoch (either via writeGuard or beginSplitSiblingWrite).
  void insertKeyAtSlotRaw(
      uint8_t slot, const T& key, PayloadPtr payload = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  void insertKeyAtSlotGuarded(
      uint8_t slot, const T& key, PayloadPtr payload = nullptr) { __builtin_trap() /* STUB: not implemented */; }

 private:
  FOLLY_BSKIP_FRIEND_LIST;

  void insertKeyAtSlot(uint8_t slot, const T& key) { __builtin_trap() /* STUB: not implemented */; }

  void copyElementTo(
      BSkipNodeLeaf<Traits>* dest, uint8_t srcSlot, uint8_t destSlot) const { __builtin_trap() /* STUB: not implemented */; }

  // Always writes (default-constructed if null) so insertKeyAtSlot doesn't
  // need to pre-clear — one store per epoch instead of two.
  void setPayload(uint8_t slot, PayloadPtr payload) { __builtin_trap() /* STUB: not implemented */; }

  folly::relaxed_atomic<typename Traits::TombstoneWord> tombstones_;
  LeafStorage<Traits> storage_{};
};

template <typename Traits>
class BSkipNodeInternal : public BSkipNode<Traits> {
  using typename BSkipNode<Traits>::T;
  using typename BSkipNode<Traits>::KeyStorage;

 public:
  using KeyArray = std::array<KeyStorage, Traits::kMaxKeys>;

  struct InternalSearchResult {
    // Child index to descend into. For inserts, the new key goes at slot + 1.
    uint8_t slot = 0;
    // Item at keys_[slot] equals the search key.
    bool found = false;
  };

  BSkipNodeInternal() { __builtin_trap() /* STUB: not implemented */; }

  [[nodiscard]] T minKey() const { __builtin_trap() /* STUB: not implemented */; }

  // Returns {child index to descend into, whether k was found as a routing
  // key}.
  template <typename LookupKey>
  InternalSearchResult findChild(const LookupKey& k) const { __builtin_trap() /* STUB: not implemented */; }

  void splitKeysAndChildren(
      BSkipNodeInternal<Traits>* dest, uint8_t splitIndex, uint8_t destSlot) { __builtin_trap() /* STUB: not implemented */; }

  void insertKeyAtSlot(uint8_t slot, const T& key) { __builtin_trap() /* STUB: not implemented */; }

  // Caller increments numElements_ after this returns; postInsertCount is the
  // shift range (current count + 1).
  void insertChildAtSlot(uint8_t insertionSlot, BSkipNode<Traits>* child) { __builtin_trap() /* STUB: not implemented */; }

 private:
  FOLLY_BSKIP_FRIEND_LIST;
  // B-tree internal node layout: keys_[i] is the separator between
  // children_[i-1] and children_[i]. keys_[0] is this node's minimum
  // routing key, set at creation. Search starts at keys_[1] because
  // target >= keys_[0] is guaranteed by the HOH descent from the parent.
  KeyArray keys_{};
  std::array<AtomicSlot<BSkipNode<Traits>*>, Traits::kMaxKeys> children_{};
};

#undef FOLLY_BSKIP_FRIEND_LIST

} // namespace folly::bskip_detail
