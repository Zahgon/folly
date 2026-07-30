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

// Concurrent B-tree/skip-list hybrid: HOH writes; reads escalate optimistic
// leaf scan → OLC descent → locked HOH.
//
// Level 0 = leaves; higher levels = routing keys + children. B is per-node
// key capacity; P is the promotion denominator (see topLevelForKey).
//
// Requirements on T: specialize std::numeric_limits (min/max are reserved
// sentinels). Hash must be deterministic across the container's lifetime.
//
// Most users want the named aliases at the bottom: ConcurrentBSkipSet,
// ConcurrentBSkipMap, ConcurrentBSkipInlineMap.
//
// Locking:
//   - HOH always couples locks top-down; horizontal moves crab.
//   - growthLock_ never overlaps any HOH lock.
//   - remove() tombstones; nodes are never reclaimed.
//
// Thread-safe: add, remove, contains, find, updatePayload, addOrUpdate.
// Skipper is safe against concurrent list mutation; one Skipper per thread.
// Destructor is not thread-safe.

#pragma once

#include <array>
#include <atomic>
#include <cstdint>
#include <functional>
#include <limits>
#include <memory>
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <type_traits>
#include <utility>
#include <variant>

#include <glog/logging.h>
#include <folly/CPortability.h>
#include <folly/ConcurrentBSkipList-detail.h>
#include <folly/MicroLock.h>
#include <folly/Utility.h>
#include <folly/lang/Align.h>
#include <folly/lang/Assume.h>
#include <folly/small_vector.h>
#include <folly/synchronization/RWSpinLock.h>
#include <folly/synchronization/RelaxedAtomic.h>

namespace folly {
// add()/addOrUpdate() collapse this to bool via didInsert(); use directly
// to distinguish Updated from AlreadyPresent.
enum class BSkipInsertOutcome {
  // didInsert() == true:
  Inserted,
  Revived,
  // didInsert() == false:
  Updated,
  AlreadyPresent,
};

constexpr bool didInsert(BSkipInsertOutcome outcome) { return {}; }

namespace bskip_detail {
// Live exact-match handling: Add → AlreadyPresent; AddOrUpdate → fire updater.
enum class InsertSemantics { Add, AddOrUpdate };
} // namespace bskip_detail

// Two-layer config: per-axis template params (B, ReadPolicy, StoragePolicy)
// take their defaults from compile-time computation; Policy supplies the
// rest (Hash, Comp, NodeAlloc, kPromotionProbInverse, kMaxHeight). The named
// aliases at the bottom forward Policy::k* into the per-axis params.
// ConcurrentBSkipDefaultPolicy is defined at the bottom of this header.
template <
    typename T,
    typename PromotionHash = std::hash<T>,
    typename Compare = std::less<T>,
    typename Allocator = std::allocator<char>>
struct ConcurrentBSkipDefaultPolicy;

template <
    typename T,
    typename PayloadType = void,
    int B = 16,
    KeyReadPolicy ReadPolicy = bskip_detail::kDefaultReadPolicy<T>,
    LeafStoragePolicy StoragePolicy =
        LeafStoragePolicy::Separate, // accepts folly::LeafStoragePolicy values
    typename Policy = ConcurrentBSkipDefaultPolicy<T>>
// If you add a template parameter, also extend FOLLY_BSKIP_FRIEND_LIST in
// ConcurrentBSkipList-detail.h to match.
class ConcurrentBSkipList {
  using Comp = typename Policy::Comp;
  using Hash = typename Policy::Hash;
  using NodeAlloc = typename Policy::NodeAlloc;
  static constexpr uint8_t kPromotionProbInverse =
      Policy::kPromotionProbInverse;
  static constexpr uint8_t kMaxHeight = Policy::kMaxHeight;

  // Cross-parameter checks (T sentinels, payload triviality, etc.) live in
  // InternalTraits.
  static_assert(kMaxHeight > 0, "kMaxHeight must be > 0");
  static_assert(B <= 64, "B must be <= 64 (tombstone bitmap is uint64_t)");
  static_assert(
      kPromotionProbInverse > 1,
      "kPromotionProbInverse must be > 1 (height assignment uses log_P digits)");
  static_assert(
      (kPromotionProbInverse & (kPromotionProbInverse - 1)) == 0,
      "kPromotionProbInverse must be a power of 2");
  // Stateless Hash/Comp: promotion height is part of a key's structural
  // identity, so two instantiations must agree on Hash{}(k) and Comp.
  static_assert(std::is_empty_v<Hash>, "Hash must be stateless");
  static_assert(std::is_empty_v<Comp>, "Comp must be stateless");

  using Traits = bskip_detail::InternalTraits<
      T,
      Comp,
      B,
      kPromotionProbInverse,
      ReadPolicy,
      PayloadType,
      StoragePolicy>;
  using Node = bskip_detail::BSkipNode<Traits>;
  using LeafNode = bskip_detail::BSkipNodeLeaf<Traits>;
  using InternalNode = bskip_detail::BSkipNodeInternal<Traits>;

  template <typename LookupKey>
  static bool isSentinel(const LookupKey& k) { __builtin_trap() /* STUB: not implemented */; }

 public:
  using key_type = T;
  using payload_type = PayloadType;
  static constexpr bool kHasPayload = Traits::kHasPayload;
  static constexpr bool kInlinePayloadStorage = Traits::kInlinePayload;
  using leaf_node_type = LeafNode;
  static constexpr KeyReadPolicy kReadPolicy = ReadPolicy;

  using FindResult = std::conditional_t<
      kHasPayload,
      std::optional<std::pair<T, PayloadType>>,
      std::optional<T>>;

  ConcurrentBSkipList() : ConcurrentBSkipList(NodeAlloc{}) { __builtin_trap() /* STUB: not implemented */; }

  explicit ConcurrentBSkipList(const NodeAlloc& alloc) : alloc_(alloc) { __builtin_trap() /* STUB: not implemented */; }

  // Not thread-safe. Must outlive every Skipper instance — Skipper's OLC
  // path relies on nodes never being reclaimed under it.
  ~ConcurrentBSkipList() { __builtin_trap() /* STUB: not implemented */; }

  ConcurrentBSkipList(const ConcurrentBSkipList&) = delete;
  ConcurrentBSkipList& operator=(const ConcurrentBSkipList&) = delete;
  ConcurrentBSkipList(ConcurrentBSkipList&&) = delete;
  ConcurrentBSkipList& operator=(ConcurrentBSkipList&&) = delete;

  // Returns true on fresh insert or tombstone revive; false if already present.
  bool add(const T& key) { __builtin_trap() /* STUB: not implemented */; }

  // Existing live keys are not overwritten; use addOrUpdate for that.
  template <typename RequestedPayload = PayloadType>
  bool add(const T& key, const RequestedPayload& payload)
    requires(!std::is_void_v<RequestedPayload>)
  { __builtin_trap() /* STUB: not implemented */; }

  // Fused upsert. Updater runs under the leaf mutex + seqlock write epoch;
  // must not allocate, take other locks, or throw. Returns true on insert/
  // revive, false on update.
  // Updater:
  //   void payload:    void(const T&)
  //   payload-bearing: void(const T&, std::optional<PayloadType>& slot)
  //     - empty slot in / left empty out: default-constructed payload.
  //     - filled slot: caller's value is stored.
  template <typename Updater>
  bool addOrUpdate(const T& key, Updater&& updater) { __builtin_trap() /* STUB: not implemented */; }

  bool remove(const T& key) { __builtin_trap() /* STUB: not implemented */; }

  template <typename RequestedPayload = PayloadType>
  std::optional<RequestedPayload> removeAndGetPayload(const T& key)
    requires(!std::is_void_v<RequestedPayload>)
  { __builtin_trap() /* STUB: not implemented */; }

  // Updates the payload of a live (non-tombstoned) key. Returns false if the
  // key is absent or tombstoned; use add() + updatePayload() or addOrUpdate().
  // Updater runs under the leaf mutex + seqlock write epoch; bounded work only.
  template <typename Updater>
  bool updatePayload(const T& key, Updater&& updater)
    requires(kHasPayload)
  { __builtin_trap() /* STUB: not implemented */; }

  bool contains(const T& key) const { __builtin_trap() /* STUB: not implemented */; }
  size_t count(const T& key) const { __builtin_trap() /* STUB: not implemented */; }

  FindResult find(const T& key) const { __builtin_trap() /* STUB: not implemented */; }

  template <
      typename LookupKey,
      typename C = Comp,
      typename = typename C::is_transparent>
  bool contains(const LookupKey& key) const { __builtin_trap() /* STUB: not implemented */; }
  template <
      typename LookupKey,
      typename C = Comp,
      typename = typename C::is_transparent>
  size_t count(const LookupKey& key) const { __builtin_trap() /* STUB: not implemented */; }

  template <
      typename LookupKey,
      typename C = Comp,
      typename = typename C::is_transparent>
  FindResult find(const LookupKey& key) const { __builtin_trap() /* STUB: not implemented */; }

  // Live (non-tombstoned) count; eventually consistent with concurrent ops.
  size_t size() const { __builtin_trap() /* STUB: not implemented */; }

  bool empty() const { __builtin_trap() /* STUB: not implemented */; }
  size_t erase(const T& key) { __builtin_trap() /* STUB: not implemented */; }

  // Thread-safe full scan. `func` runs under the leaf's read guard, so it
  // must be bounded work with no re-entry. Each live key is emitted exactly
  // once (deduped against lastEmittedKey across retries and concurrent
  // splits). Per-slot consistency, not snapshot isolation.
  template <typename Func>
  size_t forEachElement(Func&& func) const { __builtin_trap() /* STUB: not implemented */; }

  // Forward-only cursor; safe against concurrent list mutation but not
  // itself synchronized (one Skipper per thread). skipTo(target) returns the
  // first element >= target via scanCurrentLeaf → rescanCurrentLeaf
  // → scanAdjacentLeaf → optimisticDescend → skipToLockedFromRoot.
  class Skipper;

 private:
  using PayloadPtr = typename Traits::PayloadPtr;

  // forEachElement helper. lastEmittedKey is bumped only after func returns,
  // so retries naturally skip already-emitted slots. Falls back to a locked
  // scan after kMaxOptimisticAttempts.
  template <typename Func>
  void scanLeafLiveAdaptive(
      LeafNode* leaf, T& lastEmittedKey, size_t& count, Func& func) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename Validator>
  FOLLY_ALWAYS_INLINE std::optional<T> loadLeafKeyValidated(
      LeafNode* leaf, uint8_t slot, Validator&& validate) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename Validator, typename RequestedPayload = PayloadType>
  FOLLY_ALWAYS_INLINE std::optional<RequestedPayload> loadLeafPayloadValidated(
      LeafNode* leaf, uint8_t slot, Validator&& validate) const
    requires(!std::is_void_v<RequestedPayload>)
  { __builtin_trap() /* STUB: not implemented */; }

  template <typename NodeType, typename Validator>
  FOLLY_ALWAYS_INLINE std::optional<T> loadNextMinKeyValidated(
      NodeType* node, Validator&& validate) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename LookupKey>
  FindResult findImpl(const LookupKey& key) const { __builtin_trap() /* STUB: not implemented */; }

  LeafNode* allocLeaf() { __builtin_trap() /* STUB: not implemented */; }
  InternalNode* allocInternal() { __builtin_trap() /* STUB: not implemented */; }
  void deallocLeaf(LeafNode* node) { __builtin_trap() /* STUB: not implemented */; }
  void deallocInternal(InternalNode* node) { __builtin_trap() /* STUB: not implemented */; }
  void deallocByLevel(Node* node) { __builtin_trap() /* STUB: not implemented */; }

  // ---------------------------------------------------------------------------
  // Lock and allocation guards
  // ---------------------------------------------------------------------------

  // CarriedParentLock carries the parent node's lock across HOH descent until
  // the child lock is acquired. Mode is statically known at every adopt site
  // (callers template on HeldNodeLockMode).
  struct CarriedParentLock : folly::NonCopyableNonMovable {
    CarriedParentLock() = default;
    CarriedParentLock(const CarriedParentLock&) = delete;
    CarriedParentLock(CarriedParentLock&&) = delete;
    ~CarriedParentLock() { __builtin_trap() /* STUB: not implemented */; }
    CarriedParentLock& operator=(const CarriedParentLock&) = delete;
    CarriedParentLock& operator=(CarriedParentLock&&) = delete;

    void adoptShared(folly::RWSpinLock& lock) { __builtin_trap() /* STUB: not implemented */; }

    void adoptExclusive(folly::RWSpinLock& lock) { __builtin_trap() /* STUB: not implemented */; }

    void release() { __builtin_trap() /* STUB: not implemented */; }

   private:
    folly::RWSpinLock* lock_ = nullptr;
    bool isExclusive_ = false;
  };

  // Pre-allocated outside HOH locks so insert stays alloc-free under them.
  // For topLevel >= 1: slots[0..topLevel-2] = InternalNode siblings (consumed
  // top-down), slots[topLevel-1] = LeafNode, slots[topLevel] = split sibling.
  // For topLevel == 0: slots[0] = LeafNode (split sibling only). The level_
  // set in allocateLockedSlot is just an Internal-vs-Leaf type tag for the
  // destructor; beginSplitSiblingWrite overwrites it at publish.
  struct PreallocatedNodes : folly::NonCopyableNonMovable {
    ConcurrentBSkipList& list;
    std::array<Node*, kMaxHeight> slots{};
    uint8_t slotCount = 0;
    uint8_t topLevel = 0;
    uint8_t nodesConsumed = 0;

    explicit PreallocatedNodes(ConcurrentBSkipList& l) : list(l) { __builtin_trap() /* STUB: not implemented */; }
    PreallocatedNodes(const PreallocatedNodes&) = delete;
    PreallocatedNodes(PreallocatedNodes&&) = delete;

    ~PreallocatedNodes() { __builtin_trap() /* STUB: not implemented */; }

    PreallocatedNodes& operator=(const PreallocatedNodes&) = delete;
    PreallocatedNodes& operator=(PreallocatedNodes&&) = delete;

    template <typename NodeType>
    NodeType* peekSlot(uint8_t slot) const { __builtin_trap() /* STUB: not implemented */; }

    template <typename NodeType>
    NodeType* takeSlot(uint8_t slot) { __builtin_trap() /* STUB: not implemented */; }

    Node* allocateLockedSlot(uint8_t level) { __builtin_trap() /* STUB: not implemented */; }

    // Top-down tower build: each slot is reachable from above before its
    // own beginSplitSiblingWrite. Racing OLC readers bail via numElements_
    // == 0; locked fallback then blocks on the inserter's mutex. Don't
    // widen the seqlock to signal "provisional" — kReadSpins exhausts
    // quickly and readers fall back to a locked path.
    void preallocateInsertPath(uint8_t desiredTopLevel) { __builtin_trap() /* STUB: not implemented */; }

    // slots[0..topLevel-1] are the promoted tower nodes (consumed bottom-up).
    // slots[topLevel] is the split sibling.
    template <typename NodeType>
    NodeType* peekNext() const { __builtin_trap() /* STUB: not implemented */; }

    template <typename NodeType>
    NodeType* takeNext() { __builtin_trap() /* STUB: not implemented */; }

    template <typename NodeType>
    NodeType* peekSibling() const { __builtin_trap() /* STUB: not implemented */; }

    template <typename NodeType>
    NodeType* takeSibling() { __builtin_trap() /* STUB: not implemented */; }
  };

  // Caller holds node->mutex_ and has opened a seqlock write epoch.
  FOLLY_ALWAYS_INLINE void insertInternalEntry(
      InternalNode* node,
      uint8_t insertionSlot,
      const T& key,
      Node* promotedChild) { __builtin_trap() /* STUB: not implemented */; }

  // Three leaf-write helpers under leaf->mutex_ + seq_.writeGuard(), differing
  // in pre-state and updater signature:
  //   reviveLeafSlot       tombstoned -> live; updater (T, optional<P>&), may
  //                        be nullptr_t (Add with no initial value).
  //   updateLeafSlot       live; updater (T, P&). Caller: updatePayload.
  //   addOrUpdateLeafSlot  live; updater (T, optional<P>&) seeded w/ current
  //                        payload. Caller: addOrUpdate.
  template <typename Updater>
  FOLLY_ALWAYS_INLINE void reviveLeafSlot(
      LeafNode* leaf, uint8_t exactMatchSlot, const T& key, Updater& updater) { __builtin_trap() /* STUB: not implemented */; }

  // updatePayload signature: void(const T&, PayloadType&).
  template <typename Updater>
  FOLLY_ALWAYS_INLINE void updateLeafSlot(
      LeafNode* leaf, uint8_t exactMatchSlot, Updater updater) { __builtin_trap() /* STUB: not implemented */; }

  // addOrUpdate signature: void(const T&, std::optional<PayloadType>&).
  template <typename Updater>
  FOLLY_ALWAYS_INLINE void addOrUpdateLeafSlot(
      LeafNode* leaf, uint8_t exactMatchSlot, Updater updater) { __builtin_trap() /* STUB: not implemented */; }

  // ---------------------------------------------------------------------------
  // HOH locking and traversal
  // ---------------------------------------------------------------------------

  enum class HeldNodeLockMode { Shared, Exclusive };
  enum class NextEdge { AssertNonNull, AllowNull };

  template <HeldNodeLockMode mode>
  FOLLY_ALWAYS_INLINE void lockNode(Node* node) const { __builtin_trap() /* STUB: not implemented */; }

  template <HeldNodeLockMode mode>
  FOLLY_ALWAYS_INLINE void unlockNode(Node* node) const { __builtin_trap() /* STUB: not implemented */; }

  template <HeldNodeLockMode mode>
  using LeafGuard = std::conditional_t<
      mode == HeldNodeLockMode::Shared,
      std::shared_lock<folly::RWSpinLock>,
      std::unique_lock<folly::RWSpinLock>>;

  // Caller holds currNode->mutex_ in `mode`. Crabs right while `key >=
  // nextMinKey_`. AllowNull lets traversal stop at end-of-list (lookups);
  // AssertNonNull DCHECKs structural non-null next (inserts).
  template <HeldNodeLockMode mode, NextEdge edge, typename LookupKey>
  FOLLY_ALWAYS_INLINE Node* hohCrabRight(
      Node* currNode, const LookupKey& key) const { __builtin_trap() /* STUB: not implemented */; }

  template <
      HeldNodeLockMode mode,
      NextEdge edge = NextEdge::AssertNonNull,
      typename LookupKey>
  FOLLY_ALWAYS_INLINE Node* hohAcquireAndCrabRight(
      Node* currNode,
      const LookupKey& key,
      CarriedParentLock& parentLock) const { __builtin_trap() /* STUB: not implemented */; }

  // HOH descent to the candidate leaf. Caller owns the final leaf-level
  // rightward crab (lock mode depends on caller's intent).
  template <typename LookupKey>
  Node* hohDescendToLeaf(
      const LookupKey& k, CarriedParentLock& parentLock) const { __builtin_trap() /* STUB: not implemented */; }

  // visitor(leaf, slot) for an exact match (may be tombstoned — visitor's
  // call).
  template <
      HeldNodeLockMode mode,
      typename LookupKey,
      typename LeafVisitor,
      typename NotFound>
  auto traverseHohLeaf(
      const LookupKey& k, LeafVisitor visitor, NotFound notFound) const { __builtin_trap() /* STUB: not implemented */; }

  // ---------------------------------------------------------------------------
  // Insert path
  // ---------------------------------------------------------------------------

  template <
      bskip_detail::InsertSemantics kSemantics =
          bskip_detail::InsertSemantics::Add,
      typename Updater = std::nullptr_t>
  BSkipInsertOutcome insertImpl(const T& key, Updater updater = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  // Lock currNode in the mode required for `level` (exclusive iff this level
  // will hold the new key, shared otherwise) and crab right past any node
  // whose nextMinKey_ <= key.
  FOLLY_ALWAYS_INLINE Node* acquireAndCrabRightForInsert(
      Node* currNode, uint8_t level, uint8_t topLevel, const T& key) { __builtin_trap() /* STUB: not implemented */; }

  // Internal-level body of insertImpl. Returns nullopt to continue descending;
  // returns an outcome if the key matched a routing key.
  template <
      bskip_detail::InsertSemantics kSemantics,
      typename Updater = std::nullptr_t>
  FOLLY_ALWAYS_INLINE std::optional<BSkipInsertOutcome> insertAtInternalLevel(
      Node*& currNode,
      uint8_t level,
      const T& key,
      uint8_t topLevel,
      PreallocatedNodes& preallocatedNodes,
      CarriedParentLock& parentLock,
      Updater updater) { __builtin_trap() /* STUB: not implemented */; }

  // Promote-and-insert into an existing top-level node that still has room.
  FOLLY_ALWAYS_INLINE Node* appendPromotedAtTopLevel(
      InternalNode* currInternal,
      uint8_t predecessorSlot,
      const T& key,
      PreallocatedNodes& preallocatedNodes,
      CarriedParentLock& parentLock) { __builtin_trap() /* STUB: not implemented */; }

  // Promoted-tower protocol below the top level: always create a new sibling
  // (NOT overflow handling).
  FOLLY_ALWAYS_INLINE Node* splitOffPromotedSibling(
      InternalNode* currInternal,
      uint8_t predecessorSlot,
      const T& key,
      PreallocatedNodes& preallocatedNodes,
      CarriedParentLock& parentLock) { __builtin_trap() /* STUB: not implemented */; }

  // Leaf-level body of insertImpl. Always terminal — returns the outcome.
  // size_ bump runs under the inserted leaf's lock so readers see the entry
  // and the counter consistently.
  template <
      bskip_detail::InsertSemantics kSemantics,
      typename Updater = std::nullptr_t>
  FOLLY_ALWAYS_INLINE BSkipInsertOutcome insertAtLeafLevel(
      Node* currNode,
      const T& key,
      uint8_t topLevel,
      PreallocatedNodes& preallocatedNodes,
      Updater updater) { __builtin_trap() /* STUB: not implemented */; }

  static constexpr uint8_t topLevelForKey(const T& k) { return {}; }

  template <
      bskip_detail::InsertSemantics kSemantics,
      typename Updater = std::nullptr_t>
  BSkipInsertOutcome insertOrUpdateAtLeaf(
      LeafNode* leaf, uint8_t exactMatchSlot, const T& key, Updater updater) { __builtin_trap() /* STUB: not implemented */; }

  // The search key matched a routing key at this internal level. The matching
  // leaf is at children_[slot]→...→slot 0. Descend directly to it.
  template <
      bskip_detail::InsertSemantics kSemantics,
      typename Updater = std::nullptr_t>
  BSkipInsertOutcome insertOrUpdatePromoted(
      Node* currNode,
      uint8_t level,
      uint8_t slot,
      const T& key,
      uint8_t topLevel,
      Updater updater = nullptr) { __builtin_trap() /* STUB: not implemented */; }

  // After the firstSlot pick, follows child 0 down to the leaf (where
  // the matching key sits in slot 0). Returned leaf is exclusive-locked.
  template <HeldNodeLockMode firstNodeLockMode>
  LeafNode* descendPromotedToLeaf(Node* currNode, uint8_t firstSlot) { __builtin_trap() /* STUB: not implemented */; }

  // ---------------------------------------------------------------------------
  // Split, publish, and height growth
  // ---------------------------------------------------------------------------

  template <typename NodeType>
  FOLLY_ALWAYS_INLINE void beginSplitSiblingWrite(
      NodeType* currNode, NodeType* newNode) { __builtin_trap() /* STUB: not implemented */; }

  // Both mutexes held, both write epochs open, newNode fully initialized.
  // Order: close newNode → fence → store nextMinKey_ → release-store next_
  // → close currNode. Reader pairs acquire-load(next_) with the release
  // store; the fence orders nextMinKey_ before next_ on weak memory.
  template <typename NodeType>
  FOLLY_ALWAYS_INLINE void publishSplitSibling(
      NodeType* currNode, NodeType* newNode) { __builtin_trap() /* STUB: not implemented */; }

  // splitOp(current, newNode, splitIndex) performs the type-specific key/child
  // movement. Returns leftSizeAfterSplit (= splitIndex, since splitKeys sets
  // current->numElements_ to splitIndex).
  template <typename NodeType, typename SplitOp>
  FOLLY_ALWAYS_INLINE uint8_t
  splitKeysAndPublish(NodeType* current, NodeType* newNode, SplitOp splitOp) { __builtin_trap() /* STUB: not implemented */; }

  // FOLLY_NOINLINE: cold full-node split; keeps insertImpl's hot path slim.
  // Adopts the keyRecipient's lock into parentLock; returns the descent
  // continuation node (predecessor child of the new key's slot in the
  // keyRecipient).
  FOLLY_NOINLINE Node* splitAndInsertInternal(
      InternalNode* currInternal,
      uint8_t slot,
      const T& key,
      PreallocatedNodes& preallocatedNodes,
      CarriedParentLock& parentLock) { __builtin_trap() /* STUB: not implemented */; }

  // FOLLY_NOINLINE: same icache rationale as splitAndInsertInternal above.
  template <typename Updater>
  FOLLY_NOINLINE LeafNode* splitAndInsertLeaf(
      LeafNode* currLeaf,
      uint8_t predecessorSlot,
      const T& key,
      PreallocatedNodes& preallocatedNodes,
      Updater& updater) { __builtin_trap() /* STUB: not implemented */; }

  // Caller holds currNode->mutex_ exclusive; newNode->mutex_ is held from
  // preallocateInsertPath. Opens seqlock write epochs on both nodes.
  template <typename NodeType, typename InitNewSibling, typename SplitCurrent>
  FOLLY_ALWAYS_INLINE void insertPromotedSibling(
      NodeType* currNode,
      NodeType* newNode,
      InitNewSibling initNewSibling,
      SplitCurrent splitCurrent) { __builtin_trap() /* STUB: not implemented */; }

  void ensureHeightAbove(uint8_t level) { __builtin_trap() /* STUB: not implemented */; }

  // Write-once per level: each slot is set by ensureHeightAbove, then
  // immutable.
  std::array<std::atomic<Node*>, kMaxHeight> headers_{};
  std::atomic<uint8_t> height_{1};
  // MicroLock (1B): growth is rare; a parking mutex would be overkill.
  folly::MicroLock growthLock_;
  // Inline sentinel avoids a jemalloc per empty container.
  LeafNode beginLeaf_;
  [[no_unique_address]] bskip_detail::BSkipAllocator<NodeAlloc> alloc_;
  folly::relaxed_atomic<size_t> size_;
};

} // namespace folly

namespace folly {

// ---------------------------------------------------------------------------
// Skipper — forward-only cursor for ConcurrentBSkipList. Defined out-of-line
// because it depends on the full ConcurrentBSkipList class above.
// ---------------------------------------------------------------------------

template <
    typename T,
    typename PayloadType,
    int B,
    KeyReadPolicy ReadPolicy,
    LeafStoragePolicy StoragePolicy,
    typename Policy>
class ConcurrentBSkipList<
    T,
    PayloadType,
    B,
    ReadPolicy,
    StoragePolicy,
    Policy>::Skipper {
  using List =
      ConcurrentBSkipList<T, PayloadType, B, ReadPolicy, StoragePolicy, Policy>;
  using Traits = typename List::Traits;
  using Node = typename List::Node;
  using LeafNode = typename List::LeafNode;
  using InternalNode = typename List::InternalNode;
  using CarriedParentLock = typename List::CarriedParentLock;
  using HeldNodeLockMode = typename List::HeldNodeLockMode;
  using NextEdge = typename List::NextEdge;
  static constexpr uint8_t kMaxHeight = Policy::kMaxHeight;

 public:
  explicit Skipper(const List& list) : list_(list) { __builtin_trap() /* STUB: not implemented */; }

  // Copying a skipper copies its current position and advisory descent cache.
  // The copied node pointers are safe because nodes live with the list; every
  // optimistic use still revalidates and falls back to locked descent if stale.
  Skipper(const Skipper&) = default;
  Skipper(Skipper&&) = default;
  ~Skipper() = default;
  Skipper& operator=(const Skipper&) = delete;
  Skipper& operator=(Skipper&&) = delete;

  FOLLY_ALWAYS_INLINE bool good() const { __builtin_trap() /* STUB: not implemented */; }

  // LookupKey allows heterogeneous lookup without materializing T.
  template <typename LookupKey>
  std::optional<T> skipTo(const LookupKey& target) { __builtin_trap() /* STUB: not implemented */; }

  std::optional<T> advance() { __builtin_trap() /* STUB: not implemented */; }

  std::optional<T> current() const { __builtin_trap() /* STUB: not implemented */; }

  const auto& currPayload() const
    requires(List::kHasPayload)
  { __builtin_trap() /* STUB: not implemented */; }

  PayloadType peekCurrentPayload() const
    requires(List::kHasPayload)
  { __builtin_trap() /* STUB: not implemented */; }

  LeafNode* currentLeaf() const { __builtin_trap() /* STUB: not implemented */; }
  uint8_t currentSlot() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  // skipTo escalation order (each step falls through on failure):
  //   1. scanCurrentLeaf        — scan from current position (hot path)
  //   2. rescanCurrentLeaf      — re-check leaf range, retry scan
  //   3. scanAdjacentLeaf       — try the next sibling leaf
  //   4. optimisticDescend      — descend from cached internal nodes
  //   5. skipToLockedFromRoot   — full locked descent (always succeeds)
  //
  // Steps 1-4 are lock-free and may bail on concurrent writes.
  // Step 5 guarantees progress by taking shared locks.

  // scanAdjacentLeaf outcome.
  struct AdjacentProbeResult {
    enum class Kind { Hit, Miss, FallbackToLocked };
    Kind kind;
    std::optional<T> hit;
  };

  struct LeafHit {
    uint8_t slot = 0;
    T key{};
    [[no_unique_address]]
    std::conditional_t<List::kHasPayload, PayloadType, bskip_detail::Empty>
        payload{};
  };

  // Used both as in-flight OLC descent state and as cachedPath_ entries.
  // version=kInvalidVersion means "node is seeded but version was not
  // captured under a fresh readBegin()" — guaranteed to fail validate()
  // because Seqlock's beginWrite DCHECKs version_ never reaches UINT32_MAX.
  static constexpr uint32_t kInvalidVersion =
      std::numeric_limits<uint32_t>::max();
  struct SeqlockedNode {
    Node* node = nullptr;
    uint32_t version = kInvalidVersion;
    T nextMinKey{};
  };

  void initCursor(LeafNode* leaf) { __builtin_trap() /* STUB: not implemented */; }

  // Scan helpers; never mutate cursor state. Locked variants require
  // the caller to hold the shared lock. Lower-bound callers pass
  // `[&](const T& key) { return !Traits::less(key, target); }`.
  template <typename Match>
  std::optional<LeafHit> scanLeafOptimistic(
      LeafNode* leaf, uint8_t startSlot, const Match& match, int attempts = 1)
      const { __builtin_trap() /* STUB: not implemented */; }

  // Single publication point for cursor-visible state. Monotonic: lastKey_
  // never decreases.
  FOLLY_ALWAYS_INLINE void cacheLeafHit(LeafNode* leaf, LeafHit&& hit) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE Node* loadNextPointer(
      Node* node, bskip_detail::BSkipTestHookEvent event) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename LookupKey>
  FOLLY_ALWAYS_INLINE std::optional<T> scanCurrentLeaf(
      LeafNode* leaf, const LookupKey& target) { __builtin_trap() /* STUB: not implemented */; }

  // FOLLY_NOINLINE: cold retry path; keeps skipTo()'s icache footprint small.
  template <typename LookupKey>
  FOLLY_NOINLINE std::optional<T> rescanCurrentLeaf(
      LeafNode* leaf, const LookupKey& target) { __builtin_trap() /* STUB: not implemented */; }

  // path[] is filled as a side effect; caller revalidates via
  // path validation.
  template <typename LookupKey>
  LeafNode* optimisticDescendOnce(
      const LookupKey& target,
      uint8_t startLevel,
      std::array<SeqlockedNode, kMaxHeight>& path) const { __builtin_trap() /* STUB: not implemented */; }

  // Subsequent good()/current()/advance()/skipTo() observe nullopt.
  void markExhausted() { __builtin_trap() /* STUB: not implemented */; }

  // Caller passes leaf locked shared; ownership transferred — leaf is unlocked
  // on every exit path. Hit publishes cursor; exhaustion calls markExhausted.
  template <typename Match>
  std::optional<T> scanLockedLeafChain(
      LeafNode* leaf, uint8_t startSlot, Match&& match) { __builtin_trap() /* STUB: not implemented */; }

  // Probe only the immediate sibling. Publishing requires both leaves AND
  // leaf->next to stay valid until publish. NOINLINE: cold path.
  template <typename LookupKey>
  FOLLY_NOINLINE AdjacentProbeResult
  scanAdjacentLeaf(LeafNode* leaf, const LookupKey& target) { __builtin_trap() /* STUB: not implemented */; }

  // scanAdjacentLeaf → optimisticDescend → skipToLockedFromRoot; called when
  // the leaf-range heuristic says the target is past the current leaf so the
  // current-leaf scan/retry would be wasted.
  template <typename LookupKey>
  FOLLY_NOINLINE std::optional<T> scanNextLeafOrDescend(
      LeafNode* leaf, const LookupKey& target) { __builtin_trap() /* STUB: not implemented */; }

  // FOLLY_NOINLINE: cold OLC fallback.
  template <typename LookupKey>
  FOLLY_NOINLINE std::optional<T> optimisticDescend(
      const LookupKey& target, uint8_t startLevel) { __builtin_trap() /* STUB: not implemented */; }

  // Guaranteed-progress fallback: full HOH descent with shared locks.
  // Used when optimistic attempts exhaust their retry budget or when a
  // concurrent split invalidates the cached path. Taking the shared lock
  // is cheaper than infinite spinning on a contended seqlock (profiled).
  template <typename LookupKey>
  std::optional<T> skipToLockedFromRoot(const LookupKey& target) { __builtin_trap() /* STUB: not implemented */; }

  // Optimistic; nullopt on stale reads. Uses bare static_cast + manual
  // validate (vs loadValidated) because the bracketing loop needs to inspect
  // each loaded key, and the validation is batched.
  template <typename LookupKey>
  FOLLY_ALWAYS_INLINE std::optional<uint8_t> findChildLockfree(
      const InternalNode* internal,
      const LookupKey& target,
      uint32_t version) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename LookupKey>
  uint8_t highestValidCacheLevel(const LookupKey& target) const { __builtin_trap() /* STUB: not implemented */; }

  // Caller holds shared lock; no seqlock validation needed.
  template <typename LookupKey>
  FOLLY_ALWAYS_INLINE uint8_t
  findChildLocked(const InternalNode* internal, const LookupKey& target) const { __builtin_trap() /* STUB: not implemented */; }

  std::optional<T> advanceLocked() { __builtin_trap() /* STUB: not implemented */; }

  static_assert(kMaxHeight <= 255, "cachedHeight_ is uint8_t");

  const List& list_;
  // currentLeaf_ = level-0 cursor; null = exhausted.
  // cachedPath_[level>=1] = last validated OLC descent state for cheap reuse.
  LeafNode* currentLeaf_{nullptr};
  std::array<SeqlockedNode, kMaxHeight> cachedPath_{};
  // Captured at construction; never refreshed (perf cap, not correctness).
  uint8_t cachedHeight_{0};
  uint8_t leafSlot_{0};
  // currentLeaf_'s upper bound, snapshotted at cacheLeafHit. Stale-but-safe:
  // skipTo's leaf-range heuristic only chooses which traversal to attempt.
  T cachedNextMinKey_{};
  bool cachedNextMinKeyValid_{false};
  T lastKey_{Traits::kMinSentinel};
  // optional<> for payload-bearing; Empty (zero-byte) for void payload.
  [[no_unique_address]] std::conditional_t<
      List::kHasPayload,
      std::optional<PayloadType>,
      bskip_detail::Empty> lastPayload_{};
};

template <
    typename T,
    typename PromotionHash,
    typename Compare,
    typename Allocator>
struct ConcurrentBSkipDefaultPolicy {
  using Hash = PromotionHash;
  using Comp = Compare;
  using NodeAlloc = Allocator;

  static constexpr uint8_t kLeafSlots = 16;
  static constexpr uint8_t kPromotionProbInverse = 16;
  static constexpr uint8_t kMaxHeight = 5;
  static constexpr KeyReadPolicy kReadPolicy =
      bskip_detail::kDefaultReadPolicy<T>;
  static constexpr LeafStoragePolicy kStoragePolicy =
      LeafStoragePolicy::Separate;
};

// Aliases forward Policy::k* into the per-axis params; pass a custom Policy
// to override Hash/Comp/Allocator/kMaxHeight/kPromotionProbInverse.
template <typename T, typename Policy = ConcurrentBSkipDefaultPolicy<T>>
using ConcurrentBSkipSet = ConcurrentBSkipList<
    T,
    void,
    Policy::kLeafSlots,
    Policy::kReadPolicy,
    LeafStoragePolicy::Separate,
    Policy>;

template <
    typename T,
    typename PayloadType,
    typename Policy = ConcurrentBSkipDefaultPolicy<T>>
using ConcurrentBSkipMap = ConcurrentBSkipList<
    T,
    PayloadType,
    Policy::kLeafSlots,
    Policy::kReadPolicy,
    LeafStoragePolicy::Separate,
    Policy>;

template <
    typename T,
    typename PayloadType,
    typename Policy = ConcurrentBSkipDefaultPolicy<T>>
using ConcurrentBSkipInlineMap = ConcurrentBSkipList<
    T,
    PayloadType,
    Policy::kLeafSlots,
    Policy::kReadPolicy,
    LeafStoragePolicy::Inline,
    Policy>;

} // namespace folly
