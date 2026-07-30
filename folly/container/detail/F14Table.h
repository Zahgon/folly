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

#include <cstddef>
#include <cstdint>
#include <cstring>

#include <array>
#include <iterator>
#include <limits>
#include <memory>
#include <new>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#include <folly/Bits.h>
#include <folly/ConstexprMath.h>
#include <folly/Likely.h>
#include <folly/Memory.h>
#include <folly/Portability.h>
#include <folly/ScopeGuard.h>
#include <folly/Traits.h>
#include <folly/functional/Invoke.h>
#include <folly/lang/Align.h>
#include <folly/lang/Assume.h>
#include <folly/lang/Exception.h>
#include <folly/lang/Pretty.h>
#include <folly/lang/SafeAssert.h>
#include <folly/portability/Builtins.h>

#include <folly/container/HeterogeneousAccess.h>
#include <folly/container/detail/F14Defaults.h>
#include <folly/container/detail/F14IntrinsicsAvailability.h>
#include <folly/container/detail/F14Mask.h>

#if FOLLY_ARM_FEATURE_NEON_SVE_BRIDGE
#include <arm_neon_sve_bridge.h> // @manual
#include <arm_sve.h>
#endif

#if __has_include(<concepts>)
#include <concepts>
#endif

#if FOLLY_F14_VECTOR_INTRINSICS_AVAILABLE

#if FOLLY_F14_CRC_INTRINSIC_AVAILABLE
#if FOLLY_NEON
#include <arm_acle.h> // __crc32cd
#else
#include <nmmintrin.h> // _mm_crc32_u64
#endif
#else
#ifdef _WIN32
#include <intrin.h> // _mul128 in fallback bit mixer
#endif
#endif

#if FOLLY_NEON
#include <arm_neon.h> // uint8x16t intrinsics
#if FOLLY_ARM_FEATURE_NEON_SVE_BRIDGE
#include <arm_neon_sve_bridge.h> // @manual
#include <arm_sve.h>
#endif
#elif FOLLY_SSE >= 2 // SSE2
#include <emmintrin.h> // _mm_set1_epi8
#include <immintrin.h> // __m128i intrinsics
#include <xmmintrin.h> // _mm_prefetch
#endif

#ifndef FOLLY_F14_PERTURB_INSERTION_ORDER
#define FOLLY_F14_PERTURB_INSERTION_ORDER folly::kIsDebug
#endif

#else // FOLLY_F14_VECTOR_INTRINSICS_AVAILABLE

#ifndef FOLLY_F14_PERTURB_INSERTION_ORDER
#define FOLLY_F14_PERTURB_INSERTION_ORDER false
#endif

#endif // FOLLY_F14_VECTOR_INTRINSICS_AVAILABLE

namespace folly {

struct F14TableStats {
  char const* policy;
  std::size_t size{0};
  std::size_t valueSize{0};
  std::size_t bucketCount{0};
  std::size_t chunkCount{0};
  std::vector<std::size_t> chunkOccupancyHisto;
  std::vector<std::size_t> chunkOutboundOverflowHisto;
  std::vector<std::size_t> chunkHostedOverflowHisto;
  std::vector<std::size_t> keyProbeLengthHisto;
  std::vector<std::size_t> missProbeLengthHisto;
  std::size_t totalBytes{0};
  std::size_t overheadBytes{0};

 private:
  template <typename T>
  static auto computeHelper(T const* m) -> decltype(m->computeStats()) { __builtin_trap() /* STUB: not implemented */; }

  static F14TableStats computeHelper(...) { __builtin_trap() /* STUB: not implemented */; }

 public:
  template <typename T>
  static F14TableStats compute(T const& m) { __builtin_trap() /* STUB: not implemented */; }
};

namespace f14 {
namespace detail {

template <F14IntrinsicsMode>
struct F14LinkCheck {};

template <>
struct F14LinkCheck<getF14IntrinsicsMode()> {
  // The purpose of this method is to trigger a link failure if
  // compilation flags vary across compilation units.  The definition
  // is in F14Table.cpp, so only one of F14LinkCheck<None>::check,
  // F14LinkCheck<Simd>::check, or F14LinkCheck<SimdAndCrc>::check will
  // be available at link time.
  //
  // To cause a link failure the function must be invoked in code that
  // is not optimized away, so we call it on a couple of cold paths
  // (exception handling paths in copy construction and rehash).  LTO may
  // remove it entirely, but that's fine.
  static void check() noexcept;
};

bool tlsPendingSafeInserts(std::ptrdiff_t delta = 0);
std::size_t tlsMinstdRand(std::size_t n);

#if defined(_LIBCPP_VERSION)

template <typename K, typename V, typename H>
struct StdNodeReplica {
  void* next;
  std::size_t hash;
  V value;
};

#elif defined(__GLIBCXX__)

template <typename K, typename H>
constexpr bool kStdNodeContainsHash =
    !std::__is_fast_hash<H>::value || !is_nothrow_invocable_v<H, K const&>;

// mimic internal node of unordered containers in STL to estimate the size
template <typename K, typename V, typename H, typename Enable = void>
struct StdNodeReplica {
  void* next;
  V value;
};
template <typename K, typename V, typename H>
struct StdNodeReplica<K, V, H, std::enable_if_t<kStdNodeContainsHash<K, H>>> {
  void* next;
  V value;
  std::size_t hash;
};

#else

template <typename K, typename V, typename H>
struct StdNodeReplica {
  void* next;
  V value;
};

#endif

template <class Container, class Predicate>
typename Container::size_type erase_if_impl(
    Container& c, Predicate& predicate) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail
} // namespace f14

#if FOLLY_F14_VECTOR_INTRINSICS_AVAILABLE
namespace f14 {
namespace detail {
template <typename Policy>
class F14Table;
} // namespace detail
} // namespace f14

class F14HashToken final {
 public:
  constexpr F14HashToken() = default;

  friend constexpr bool operator==(
      F14HashToken const& a, F14HashToken const& b) noexcept { return {}; }
  friend constexpr bool operator!=(
      F14HashToken const& a, F14HashToken const& b) noexcept { return {}; }

 private:
  using HashPair = std::pair<std::size_t, std::size_t>;

  constexpr explicit F14HashToken(HashPair hp) noexcept : hp_(hp) { }
  constexpr explicit operator HashPair() const noexcept { return {}; }

  HashPair hp_;

  template <typename Policy>
  friend class f14::detail::F14Table;

  template <typename Key, typename Hasher, typename KeyEqual>
  friend class F14HashedKey;
};

#else
class F14HashToken final {
  friend constexpr bool operator==(
      F14HashToken const&, F14HashToken const&) noexcept { return {}; }
  friend constexpr bool operator!=(
      F14HashToken const&, F14HashToken const&) noexcept { return {}; }
};
#endif

#if defined(__cpp_concepts) && __cpp_concepts && __has_include(<concepts>)
static_assert(std::regular<F14HashToken>);
#endif

namespace f14 {
namespace detail {

// Detection for folly_assume_32bit_hash

template <typename Hasher, typename Void = void>
struct ShouldAssume32BitHash : std::bool_constant<!require_sizeof<Hasher>> {};

template <typename Hasher>
struct ShouldAssume32BitHash<
    Hasher,
    void_t<typename Hasher::folly_assume_32bit_hash>>
    : std::bool_constant<Hasher::folly_assume_32bit_hash::value> {};

//////// hash helpers

// Hash values are used to compute the desired position, which is the
// chunk index at which we would like to place a value (if there is no
// overflow), and the tag, which is an additional 7 bits of entropy.
//
// The standard's definition of hash function quality only refers to
// the probability of collisions of the entire hash value, not to the
// probability of collisions of the results of shifting or masking the
// hash value.  Some hash functions, however, provide this stronger
// guarantee (not quite the same as the definition of avalanching,
// but similar).
//
// If the user-supplied hasher is an avalanching one (each bit of the
// hash value has a 50% chance of being the same for differing hash
// inputs), then we can just take 7 bits of the hash value for the tag
// and the rest for the desired position.  Avalanching hashers also
// let us map hash value to array index position with just a bitmask
// without risking clumping.  (Many hash tables just accept the risk
// and do it regardless.)
//
// std::hash<std::string> avalanches in all implementations we've
// examined: libstdc++-v3 uses MurmurHash2, and libc++ uses CityHash
// or MurmurHash2.  The other std::hash specializations, however, do not
// have this property.  std::hash for integral and pointer values is the
// identity function on libstdc++-v3 and libc++, in particular.  In our
// experience it is also fairly common for user-defined specializations
// of std::hash to combine fields in an ad-hoc way that does not evenly
// distribute entropy among the bits of the result (a + 37 * b, for
// example, where a and b are integer fields).
//
// For hash functions we don't trust to avalanche, we repair things by
// applying a bit mixer to the user-supplied hash.

#if FOLLY_F14_VECTOR_INTRINSICS_AVAILABLE
#if FOLLY_X64 || FOLLY_AARCH64 || FOLLY_RISCV64 || FOLLY_WASM64
// 64-bit
template <typename Hasher, typename Key>
std::pair<std::size_t, std::size_t> splitHashImpl(std::size_t hash) { __builtin_trap() /* STUB: not implemented */; }
#else
// 32-bit
template <typename Hasher, typename Key>
std::pair<std::size_t, std::size_t> splitHashImpl(std::size_t hash) { __builtin_trap() /* STUB: not implemented */; }
#endif
#endif
} // namespace detail
} // namespace f14

template <
    typename TKeyType,
    typename Hasher = f14::DefaultHasher<TKeyType>,
    typename KeyEqual = f14::DefaultKeyEqual<TKeyType>>
class F14HashedKey final {
 private:
  template <typename K>
  using EligibleForHeterogeneousCompare =
      detail::EligibleForHeterogeneousFind<TKeyType, Hasher, KeyEqual, K>;

  template <typename K, typename T>
  using EnableHeterogeneousCompare =
      std::enable_if_t<EligibleForHeterogeneousCompare<K>::value, T>;

  static constexpr void checkTemplateParamContract() { }

 public:
#if FOLLY_F14_VECTOR_INTRINSICS_AVAILABLE
  template <typename... Args>
  explicit F14HashedKey(Args&&... args)
      : key_(std::forward<Args>(args)...),
        hash_(f14::detail::splitHashImpl<Hasher, TKeyType>(Hasher{}(key_))) { __builtin_trap() /* STUB: not implemented */; }
#else
  F14HashedKey() = delete;
#endif

  const TKeyType& getKey() const { __builtin_trap() /* STUB: not implemented */; }
  const F14HashToken& getHashToken() const { __builtin_trap() /* STUB: not implemented */; }
  // We want the conversion to the key to be implicit - the hashed key should
  // seamlessly behave as the key itself.
  /* implicit */ operator const TKeyType&() const { __builtin_trap() /* STUB: not implemented */; }
  explicit operator const F14HashToken&() const { __builtin_trap() /* STUB: not implemented */; }

  template <typename T>
  using IsRangeConvertible =
      std::enable_if_t<detail::TransparentlyConvertibleToRange<T>::value>;

  template <typename T>
  using RangeT =
      Range<typename detail::ValueTypeForTransparentConversionToRange<
          T>::type const*>;

  template <typename K = TKeyType, typename Enable = IsRangeConvertible<K>>
  constexpr explicit operator RangeT<K>() const { return {}; }

  friend bool operator==(const F14HashedKey& a, const F14HashedKey& b) { __builtin_trap() /* STUB: not implemented */; }
  friend bool operator!=(const F14HashedKey& a, const F14HashedKey& b) { __builtin_trap() /* STUB: not implemented */; }
  friend bool operator==(const F14HashedKey& a, const TKeyType& b) { __builtin_trap() /* STUB: not implemented */; }
  friend bool operator!=(const F14HashedKey& a, const TKeyType& b) { __builtin_trap() /* STUB: not implemented */; }
  friend bool operator==(const TKeyType& a, const F14HashedKey& b) { __builtin_trap() /* STUB: not implemented */; }
  friend bool operator!=(const TKeyType& a, const F14HashedKey& b) { __builtin_trap() /* STUB: not implemented */; }
  template <typename K>
  friend EnableHeterogeneousCompare<K, bool> operator==(
      const F14HashedKey& a, const K& b) { __builtin_trap() /* STUB: not implemented */; }
  template <typename K>
  friend EnableHeterogeneousCompare<K, bool> operator!=(
      const F14HashedKey& a, const K& b) { __builtin_trap() /* STUB: not implemented */; }
  template <typename K>
  friend EnableHeterogeneousCompare<K, bool> operator==(
      const K& a, const F14HashedKey& b) { __builtin_trap() /* STUB: not implemented */; }
  template <typename K>
  friend EnableHeterogeneousCompare<K, bool> operator!=(
      const K& a, const F14HashedKey& b) { __builtin_trap() /* STUB: not implemented */; }

 private:
  TKeyType key_;
  F14HashToken hash_;
};

#if FOLLY_F14_VECTOR_INTRINSICS_AVAILABLE
namespace f14 {
namespace detail {

//// Defaults should be selected using void
template <typename Arg, typename Default>
using VoidDefault =
    std::conditional_t<std::is_same<Arg, Default>::value, void, Arg>;

template <typename Arg, typename Default>
using Defaulted =
    std::conditional_t<std::is_same<Arg, void>::value, Default, Arg>;

////////////////

/// Prefetch the first cache line of the object at ptr.
template <typename T>
FOLLY_ALWAYS_INLINE static void prefetchAddr(T const* ptr) { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_NEON
using TagVector = uint8x16_t;
#elif FOLLY_SSE >= 2
using TagVector = __m128i;
#elif FOLLY_HAVE_INT128_T
using TagVector = __uint128_t;
#endif

// We could use unaligned loads to relax this requirement, but that
// would be both a performance penalty and require a bulkier packed
// ItemIter format
constexpr std::size_t kRequiredVectorAlignment =
    constexpr_max(std::size_t{16}, alignof(max_align_t));

struct alignas(kRequiredVectorAlignment) F14EmptyTagVector {
  std::array<uint8_t, 15> bytes_{};
  uint8_t marker_{255}; // coincides with outboundOverflowCount_
};

FOLLY_EXPORT inline F14EmptyTagVector& getF14EmptyTagVector() noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename ItemType>
struct alignas(constexpr_max(kRequiredVectorAlignment, alignof(ItemType)))
    F14Chunk {
  using Item = ItemType;

  // Alignment required for chunks, which must satisfy both the SIMD tag
  // vector alignment and the stored item alignment.
  static constexpr std::size_t kRequiredChunkAlignment =
      constexpr_max(kRequiredVectorAlignment, alignof(Item));

  // For our 16 byte vector alignment (and assuming alignof(Item) >=
  // 4) kCapacity of 14 is the most space efficient.  Slightly smaller
  // or larger capacities can help with cache alignment in a couple of
  // cases without wasting too much space, but once the items are larger
  // then we're unlikely to get much benefit anyway.  The only case we
  // optimize is using kCapacity of 12 for 4 byte items, which makes the
  // chunk take exactly 1 cache line, and adding 16 bytes of padding for
  // 16 byte items so that a chunk takes exactly 4 cache lines.
  static constexpr unsigned kCapacity = sizeof(Item) == 4 ? 12 : 14;

  static constexpr unsigned kDesiredCapacity = kCapacity - 2;

  static constexpr unsigned kAllocatedCapacity =
      kCapacity + (sizeof(Item) == 16 ? 1 : 0);

  // If kCapacity == 12 then we get 16 bits of capacityScale by using
  // tag 12 and 13, otherwise we only get 4 bits of control_
  static constexpr std::size_t kCapacityScaleBits = kCapacity == 12 ? 16 : 4;
  static constexpr std::size_t kCapacityScaleShift = kCapacityScaleBits - 4;

  static constexpr MaskType kFullMask = FullMask<kCapacity>::value;

  static constexpr std::uint8_t kOutboundOverflowMax = 254;
  static constexpr std::uint8_t kOutboundOverflowEmpty = 255;

  // Non-empty tags have their top bit set.  tags_ array might be bigger
  // than kCapacity to keep alignment of first item.
  std::array<uint8_t, 14> tags_;

  // Bits 0..3 of chunk 0 record the scaling factor between the number of
  // chunks and the max size without rehash.  Bits 4-7 in any chunk are a
  // 4-bit counter of the number of values in this chunk that were placed
  // because they overflowed their desired chunk (hostedOverflowCount).
  uint8_t control_;

  // The number of values that would have been placed into this chunk if
  // there had been space, including values that also overflowed previous
  // full chunks.  This value saturates; once it becomes 254 it no longer
  // increases nor decreases.
  uint8_t outboundOverflowCount_;

  // Items are stored at a fixed byte offset from the start of the chunk,
  // accessed via pointer arithmetic rather than a member array.  This keeps
  // sizeof(F14Chunk) small (header only), which satisfies UBSAN's
  // object-size check even for single-chunk tables that allocate fewer
  // than kAllocatedCapacity items.  The offset is the chunk alignment to
  // ensure items are properly aligned.
  static constexpr std::size_t kItemsOffset = kRequiredChunkAlignment;

  // Stride between consecutive chunks in a multi-chunk allocation.
  // This equals the header (sizeof(F14Chunk)) + items, rounded up
  // to alignment.
  static constexpr std::size_t kChunkStride = align_ceil(
      kItemsOffset + kAllocatedCapacity * sizeof(Item),
      kRequiredChunkAlignment);

  // Navigate between chunks using kChunkStride instead of sizeof(F14Chunk).
 private:
  template <typename ChunkType>
  static ChunkType* chunkRawAtImpl(ChunkType* base, std::size_t i) { __builtin_trap() /* STUB: not implemented */; }

  template <typename ChunkType>
  static ChunkType* chunkRawOffsetImpl(ChunkType* c, std::ptrdiff_t delta) { __builtin_trap() /* STUB: not implemented */; }

 public:
  static F14Chunk* chunkRawAt(F14Chunk* base, std::size_t i) { __builtin_trap() /* STUB: not implemented */; }
  static F14Chunk const* chunkRawAt(F14Chunk const* base, std::size_t i) { __builtin_trap() /* STUB: not implemented */; }

  static F14Chunk* prevChunkRaw(F14Chunk* c) { __builtin_trap() /* STUB: not implemented */; }
  static F14Chunk const* prevChunkRaw(F14Chunk const* c) { __builtin_trap() /* STUB: not implemented */; }

  static F14Chunk* nextChunkRaw(F14Chunk* c) { __builtin_trap() /* STUB: not implemented */; }
  static F14Chunk const* nextChunkRaw(F14Chunk const* c) { __builtin_trap() /* STUB: not implemented */; }

  static std::size_t chunkRawIndex(
      F14Chunk const* base, F14Chunk const* target) { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_EXPORT static F14Chunk* getSomeEmptyInstance() noexcept { __builtin_trap() /* STUB: not implemented */; }

  static bool isEmptyInstance(F14Chunk const* const chunk) noexcept { __builtin_trap() /* STUB: not implemented */; }

  void clear() { __builtin_trap() /* STUB: not implemented */; }

  void copyOverflowInfoFrom(F14Chunk const& rhs) { __builtin_trap() /* STUB: not implemented */; }

  unsigned hostedOverflowCount() const { __builtin_trap() /* STUB: not implemented */; }

  static constexpr uint8_t kIncrHostedOverflowCount = 0x10;
  static constexpr uint8_t kDecrHostedOverflowCount =
      static_cast<uint8_t>(-0x10);

  void adjustHostedOverflowCount(uint8_t op) { __builtin_trap() /* STUB: not implemented */; }

  bool eof() const { __builtin_trap() /* STUB: not implemented */; }

  static std::size_t capacityScale(F14Chunk const* const chunk) { __builtin_trap() /* STUB: not implemented */; }

  void setCapacityScale(std::size_t scale) { __builtin_trap() /* STUB: not implemented */; }

  void markEof(std::size_t scale) { __builtin_trap() /* STUB: not implemented */; }

  unsigned outboundOverflowCount() const { __builtin_trap() /* STUB: not implemented */; }

  void incrOutboundOverflowCount() { __builtin_trap() /* STUB: not implemented */; }

  void decrOutboundOverflowCount() { __builtin_trap() /* STUB: not implemented */; }

  std::size_t tag(std::size_t index) const { __builtin_trap() /* STUB: not implemented */; }

  void setTag(std::size_t index, std::size_t tag) { __builtin_trap() /* STUB: not implemented */; }

  void clearTag(std::size_t index) { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_NEON

  ////////
  // Tag filtering using NEON/SVE intrinsics

#if FOLLY_ARM_FEATURE_NEON_SVE_BRIDGE

  SparseMaskIter tagMatchIter(
      uint8x16_t needleV, svbool_t inPred, svbool_t& outPred) const { __builtin_trap() /* STUB: not implemented */; }

#else

  SparseMaskIter tagMatchIter(uint8x16_t needleV) const { __builtin_trap() /* STUB: not implemented */; }

#endif

  MaskType occupiedMask() const { __builtin_trap() /* STUB: not implemented */; }
#elif FOLLY_SSE >= 2
  ////////
  // Tag filtering using SSE2 intrinsics

  TagVector const* tagVector() const { __builtin_trap() /* STUB: not implemented */; }

  auto tagMatchIter(__m128i needleV) const { __builtin_trap() /* STUB: not implemented */; }

  MaskType occupiedMask() const { __builtin_trap() /* STUB: not implemented */; }
#elif FOLLY_HAVE_INT128_T
  ////////
  // Tag filtering using plain C/C++

  SparseMaskIter tagMatchIter(std::size_t needle) const { __builtin_trap() /* STUB: not implemented */; }

  MaskType occupiedMask() const { __builtin_trap() /* STUB: not implemented */; }
#endif

  auto occupiedIter() const { __builtin_trap() /* STUB: not implemented */; }
  MaskRangeIter occupiedRangeIter() const { __builtin_trap() /* STUB: not implemented */; }

  LastOccupiedInMask lastOccupied() const { __builtin_trap() /* STUB: not implemented */; }

  FirstEmptyInMask firstEmpty() const { __builtin_trap() /* STUB: not implemented */; }

  bool occupied(std::size_t index) const { __builtin_trap() /* STUB: not implemented */; }

  /// Permitted to return a wild pointer, which is allowed for prefetching on
  /// every architecture. This behavior is technically undefined (forbidden) in
  /// C and C++, but we violate the rule in order to avoid extra cost in the
  /// prefetch paths. The wild pointer that may be returned is whatever follows
  /// any empty-instance global in the memory of any DSO.
  Item* itemAddr(std::size_t i) const { __builtin_trap() /* STUB: not implemented */; }

  Item& item(std::size_t i) { __builtin_trap() /* STUB: not implemented */; }

  Item const& citem(std::size_t i) const { __builtin_trap() /* STUB: not implemented */; }

  static F14Chunk& owner(Item& item, std::size_t index) { __builtin_trap() /* STUB: not implemented */; }
};

////////////////

// PackedChunkItemPtr points to an Item in an F14Chunk, allowing both the
// Item& and its index to be recovered.  It sorts by the address of the
// item, and it only works for items that are in a properly-aligned chunk.

// generic form, not actually packed
template <typename Ptr>
class PackedChunkItemPtr {
 public:
  PackedChunkItemPtr(Ptr p, std::size_t i) noexcept : ptr_{p}, index_{i} { __builtin_trap() /* STUB: not implemented */; }

  Ptr ptr() const { __builtin_trap() /* STUB: not implemented */; }

  std::size_t index() const { __builtin_trap() /* STUB: not implemented */; }

  bool operator<(PackedChunkItemPtr const& rhs) const { __builtin_trap() /* STUB: not implemented */; }

  bool operator==(PackedChunkItemPtr const& rhs) const { __builtin_trap() /* STUB: not implemented */; }

  bool operator!=(PackedChunkItemPtr const& rhs) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  Ptr ptr_;
  std::size_t index_;
};

// Bare pointer form, packed into a uintptr_t.  Uses only bits wasted by
// alignment, so it works on 32-bit and 64-bit platforms
template <typename T>
class PackedChunkItemPtr<T*> {
  static_assert((alignof(F14Chunk<T>) % 16) == 0);

  // Chunks are 16-byte aligned, so we can maintain a packed pointer to a
  // chunk item by packing the 4-bit item index into the least significant
  // bits of a pointer to the chunk itself.  This makes ItemIter::pack
  // more expensive, however, since it has to compute the chunk address.
  //
  // Chunk items have varying alignment constraints, so it would seem
  // to be that we can't do a similar trick while using only bit masking
  // operations on the Item* itself.  It happens to be, however, that if
  // sizeof(Item) is not a multiple of 16 then we can recover a portion
  // of the index bits from the knowledge that the Item-s are stored in
  // an array that is itself 16-byte aligned.
  //
  // If kAlignBits is the number of trailing zero bits in sizeof(Item)
  // (up to 4), then we can borrow those bits to store kAlignBits of the
  // index directly.  We can recover (4 - kAlignBits) bits of the index
  // from the item pointer itself, by defining/observing that
  //
  // A = kAlignBits                  (A <= 4)
  //
  // S = (sizeof(Item) % 16) >> A    (shifted-away bits are all zero)
  //
  // R = (itemPtr % 16) >> A         (shifted-away bits are all zero)
  //
  // M = 16 >> A
  //
  // itemPtr % 16   = (index * sizeof(Item)) % 16
  //
  // (R * 2^A) % 16 = (index * (sizeof(Item) % 16)) % 16
  //
  // (R * 2^A) % 16 = (index * 2^A * S) % 16
  //
  // R % M          = (index * S) % M
  //
  // S is relatively prime with M, so a multiplicative inverse is easy
  // to compute
  //
  // Sinv = S^(M - 1) % M
  //
  // (R * Sinv) % M = index % M
  //
  // This lets us recover the bottom bits of the index.  When sizeof(T)
  // is 8-byte aligned kSizeInverse will always be 1.  When sizeof(T)
  // is 4-byte aligned kSizeInverse will be either 1 or 3.

  // returns pow(x, y) % m
  static constexpr uintptr_t powerMod(uintptr_t x, uintptr_t y, uintptr_t m) { return {}; }

  static constexpr uintptr_t kIndexBits = 4;
  static constexpr uintptr_t kIndexMask = (uintptr_t{1} << kIndexBits) - 1;

  static constexpr uintptr_t kAlignBits = constexpr_min(
      uintptr_t{4}, constexpr_find_first_set(uintptr_t{sizeof(T)}) - 1);

  static constexpr uintptr_t kAlignMask = (uintptr_t{1} << kAlignBits) - 1;

  static constexpr uintptr_t kModulus = uintptr_t{1}
      << (kIndexBits - kAlignBits);
  static constexpr uintptr_t kSizeInverse =
      powerMod(sizeof(T) >> kAlignBits, kModulus - 1, kModulus);

 public:
  PackedChunkItemPtr(T* p, std::size_t i) noexcept { __builtin_trap() /* STUB: not implemented */; }

  T* ptr() const { __builtin_trap() /* STUB: not implemented */; }

  std::size_t index() const { __builtin_trap() /* STUB: not implemented */; }

  bool operator<(PackedChunkItemPtr const& rhs) const { __builtin_trap() /* STUB: not implemented */; }
  bool operator==(PackedChunkItemPtr const& rhs) const { __builtin_trap() /* STUB: not implemented */; }
  bool operator!=(PackedChunkItemPtr const& rhs) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  uintptr_t raw_;
};

template <typename ChunkPtr>
class F14ItemIter {
 private:
  using Chunk = typename std::pointer_traits<ChunkPtr>::element_type;

 public:
  using Item = typename Chunk::Item;
  using ItemPtr = typename std::pointer_traits<ChunkPtr>::template rebind<Item>;
  using ItemConstPtr =
      typename std::pointer_traits<ChunkPtr>::template rebind<Item const>;

  using Packed = PackedChunkItemPtr<ItemPtr>;

  //// PUBLIC

  F14ItemIter() noexcept : itemPtr_{nullptr}, index_{0} { __builtin_trap() /* STUB: not implemented */; }

  // default copy and move constructors and assignment operators are correct

  explicit F14ItemIter(Packed const& packed)
      : itemPtr_{packed.ptr()}, index_{packed.index()} { __builtin_trap() /* STUB: not implemented */; }

  F14ItemIter(ChunkPtr chunk, std::size_t index)
      : itemPtr_{std::pointer_traits<ItemPtr>::pointer_to(chunk->item(index))},
        index_{index} { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE void advanceImpl(bool checkEof, bool likelyDead) { __builtin_trap() /* STUB: not implemented */; }

  void precheckedAdvance() { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE void advance() { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE void advanceLikelyDead() { __builtin_trap() /* STUB: not implemented */; }

  ChunkPtr chunk() const { __builtin_trap() /* STUB: not implemented */; }

  std::size_t index() const { __builtin_trap() /* STUB: not implemented */; }

  Item* itemAddr() const { __builtin_trap() /* STUB: not implemented */; }
  Item& item() const { __builtin_trap() /* STUB: not implemented */; }
  Item const& citem() const { __builtin_trap() /* STUB: not implemented */; }

  bool atEnd() const { __builtin_trap() /* STUB: not implemented */; }

  Packed pack() const { __builtin_trap() /* STUB: not implemented */; }

  bool operator==(F14ItemIter const& rhs) const { __builtin_trap() /* STUB: not implemented */; }

  bool operator!=(F14ItemIter const& rhs) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  ItemPtr itemPtr_;
  std::size_t index_;
};

////////////////

struct PackedSizeAndChunkShift {
 private:
  // F14Table's chunk count is a power of 2 that is at least 1 and at
  // most 1 << 63. In order to encode it efficiently, we store its base 2
  // logarithm `n`, so that (1UL << n) is the chunkCount. Despite
  // needing only 6 bits to encode the shift, we reserve 8 bits to
  // avoid extra masking, leaving 56 bits for the size, which is
  // plenty.

  // We use the least significant bits of
  // packedSizeAndChunkShift_ for the shift so that size access
  // is just a single shift and shift access is a normal 8-bit load.
  static constexpr uint32_t kSizeShift = 8;
  static constexpr uint32_t kChunkCountShiftMask = (1 << kSizeShift) - 1;
  uint64_t packedSizeAndChunkShift_{0};

 public:
  // subtract 1 because we can't represent 1 << 64, triggering UBSAN.
  static constexpr uint8_t kMaxSupportedChunkShift =
      std::numeric_limits<uint64_t>::digits - 1;

  static constexpr std::size_t kMaxSize =
      (size_t(1) << (std::numeric_limits<std::size_t>::digits - kSizeShift)) -
      1;

  uint64_t size() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  uint8_t chunkShift() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  std::size_t chunkCount() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  void setSize(std::size_t sz) noexcept { __builtin_trap() /* STUB: not implemented */; }

  void setChunkCount(std::size_t newCount) { __builtin_trap() /* STUB: not implemented */; }

  void swap(PackedSizeAndChunkShift& rhs) noexcept { __builtin_trap() /* STUB: not implemented */; }
};

struct UnpackedSizeAndChunkShift {
 private:
  // Simple implementation for 32-bit systems: just use two words.
  std::size_t size_ = 0;
  uint8_t chunkShift_ = 0;

 public:
  // subtract 1 because we can't represent 1 << 32, triggering UBSAN.
  static constexpr uint8_t kMaxSupportedChunkShift =
      std::numeric_limits<std::size_t>::digits - 1;

  static constexpr std::size_t kMaxSize =
      std::numeric_limits<std::size_t>::max();

  uint64_t size() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  uint8_t chunkShift() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  std::size_t chunkCount() const noexcept { __builtin_trap() /* STUB: not implemented */; }

  void setSize(std::size_t sz) noexcept { __builtin_trap() /* STUB: not implemented */; }

  void setChunkCount(std::size_t newCount) { __builtin_trap() /* STUB: not implemented */; }

  void swap(UnpackedSizeAndChunkShift& rhs) noexcept { __builtin_trap() /* STUB: not implemented */; }
};

using SizeAndChunkShift = std::conditional_t<
    sizeof(uint64_t) == sizeof(std::size_t),
    PackedSizeAndChunkShift,
    UnpackedSizeAndChunkShift>;

template <typename ItemIter, bool EnablePackedItemIter>
struct SizeAndChunkShiftAndPackedBegin {
 private:
  SizeAndChunkShift sizeAndChunkShift_;

  typename ItemIter::Packed packedBegin_{ItemIter{}.pack()};

 public:
  auto size() const { __builtin_trap() /* STUB: not implemented */; }

  auto chunkShift() const { __builtin_trap() /* STUB: not implemented */; }

  auto chunkCount() const { __builtin_trap() /* STUB: not implemented */; }

  void setSize(uint64_t sz) { __builtin_trap() /* STUB: not implemented */; }

  void incrementSize() { __builtin_trap() /* STUB: not implemented */; }

  void decrementSize() { __builtin_trap() /* STUB: not implemented */; }

  void setChunkCount(std::size_t count) { __builtin_trap() /* STUB: not implemented */; }

  typename ItemIter::Packed& packedBegin() { __builtin_trap() /* STUB: not implemented */; }

  typename ItemIter::Packed const& packedBegin() const { __builtin_trap() /* STUB: not implemented */; }

  void swap(SizeAndChunkShiftAndPackedBegin& rhs) noexcept { __builtin_trap() /* STUB: not implemented */; }
};

template <typename ItemIter>
struct SizeAndChunkShiftAndPackedBegin<ItemIter, false> {
 private:
  SizeAndChunkShift sizeAndChunkShift_;

 public:
  auto size() const { __builtin_trap() /* STUB: not implemented */; }

  auto chunkShift() const { __builtin_trap() /* STUB: not implemented */; }

  auto chunkCount() const { __builtin_trap() /* STUB: not implemented */; }

  void setSize(uint64_t sz) { __builtin_trap() /* STUB: not implemented */; }

  void incrementSize() { __builtin_trap() /* STUB: not implemented */; }

  void decrementSize() { __builtin_trap() /* STUB: not implemented */; }

  void setChunkCount(std::size_t count) { __builtin_trap() /* STUB: not implemented */; }

  [[noreturn]] typename ItemIter::Packed& packedBegin() { __builtin_trap() /* STUB: not implemented */; }

  [[noreturn]] typename ItemIter::Packed const& packedBegin() const { __builtin_trap() /* STUB: not implemented */; }
};

template <typename Policy>
class F14Table : public Policy {
 public:
  using Item = typename Policy::Item;

  using value_type = typename Policy::Value;
  using allocator_type = typename Policy::Alloc;

 private:
  using Alloc = typename Policy::Alloc;
  using AllocTraits = typename Policy::AllocTraits;
  using Hasher = typename Policy::Hasher;
  using InternalSizeType = typename Policy::InternalSizeType;
  using KeyEqual = typename Policy::KeyEqual;

  using Policy::kAllocIsAlwaysEqual;
  using Policy::kContinuousCapacity;
  using Policy::kDefaultConstructIsNoexcept;
  using Policy::kEnableItemIteration;
  using Policy::kSwapIsNoexcept;

  using Policy::destroyItemOnClear;
  using Policy::isAvalanchingHasher;
  using Policy::prefetchBeforeCopy;
  using Policy::prefetchBeforeDestroy;
  using Policy::prefetchBeforeRehash;
  using Policy::shouldAssume32BitHash;

  using ByteAlloc = typename AllocTraits::template rebind_alloc<uint8_t>;
  using BytePtr = typename std::allocator_traits<ByteAlloc>::pointer;

  using Chunk = F14Chunk<Item>;
  using ChunkPtr =
      typename std::pointer_traits<BytePtr>::template rebind<Chunk>;

  using HashPair = typename F14HashToken::HashPair;

 public:
  using ItemIter = F14ItemIter<ChunkPtr>;

 private:
  //////// begin fields

  ChunkPtr chunks_{Chunk::getSomeEmptyInstance()};
  SizeAndChunkShiftAndPackedBegin<ItemIter, kEnableItemIteration>
      sizeAndChunkShiftAndPackedBegin_;

  //////// end fields

  auto chunkShift() const {
    return sizeAndChunkShiftAndPackedBegin_.chunkShift();
  }

  auto chunkCount() const {
    return sizeAndChunkShiftAndPackedBegin_.chunkCount();
  }

  std::size_t moduloByChunkCount(std::size_t index) const {
#ifdef __BMI2__
    // TODO: remove once the compiler selects BZHI on its own.
    // see codegen for: codeSize_find_F14value, defined in:
    // folly/container/test/F14SmallOverheads.cpp
    return _bzhi_u64(index, chunkShift());
#else
    return index & ((std::size_t(1) << chunkShift()) - 1);
#endif
  }

  ChunkPtr chunkAt(std::size_t i) const {
    return std::pointer_traits<ChunkPtr>::pointer_to(
        *Chunk::chunkRawAt(access::to_address(chunks_), i));
  }

  std::size_t chunkIndex(Chunk const* chunk) const {
    return Chunk::chunkRawIndex(access::to_address(chunks_), chunk);
  }

  void swapContents(F14Table& rhs) noexcept {
    using std::swap;
    swap(chunks_, rhs.chunks_);
    swap(
        sizeAndChunkShiftAndPackedBegin_, rhs.sizeAndChunkShiftAndPackedBegin_);
  }

 public:
  // Equivalent to F14Table(0, ...), but implemented separately to avoid forcing
  // a reserve() instantiation in the common case.
  F14Table() noexcept(Policy::kDefaultConstructIsNoexcept)
      : Policy{Hasher{}, KeyEqual{}, Alloc{}} {}

  F14Table(
      std::size_t initialCapacity,
      Hasher const& hasher,
      KeyEqual const& keyEqual,
      Alloc const& alloc)
      : Policy{hasher, keyEqual, alloc} {
    debugModeOnReserve(initialCapacity);
    initialReserve(initialCapacity);
  }

  F14Table(F14Table const& rhs) : Policy{rhs} { buildFromF14Table(rhs); }

  F14Table(F14Table const& rhs, Alloc const& alloc) : Policy{rhs, alloc} {
    buildFromF14Table(rhs);
  }

  F14Table(F14Table&& rhs) noexcept(
      std::is_nothrow_move_constructible<Hasher>::value &&
      std::is_nothrow_move_constructible<KeyEqual>::value &&
      std::is_nothrow_move_constructible<Alloc>::value)
      : Policy{std::move(rhs)} {
    swapContents(rhs);
  }

  F14Table(F14Table&& rhs, Alloc const& alloc) noexcept(kAllocIsAlwaysEqual)
      : Policy{std::move(rhs), alloc} {
    // if-constexpr allows avoiding dependence on usable Hasher etc.
    if constexpr (kAllocIsAlwaysEqual) {
      // move storage (common case)
      swapContents(rhs);
    } else if (this->alloc() == rhs.alloc()) {
      // move storage (common case)
      swapContents(rhs);
    } else {
      // new storage because allocators unequal, move values (rare case)
      buildFromF14Table(std::move(rhs));
    }
  }

  F14Table& operator=(F14Table const& rhs) {
    if (this != &rhs) {
      reset();
      static_cast<Policy&>(*this) = rhs;
      buildFromF14Table(rhs);
    }
    return *this;
  }

  F14Table& operator=(F14Table&& rhs) noexcept(
      std::is_nothrow_move_assignable<Hasher>::value &&
      std::is_nothrow_move_assignable<KeyEqual>::value &&
      (kAllocIsAlwaysEqual ||
       (AllocTraits::propagate_on_container_move_assignment::value &&
        std::is_nothrow_move_assignable<Alloc>::value))) {
    if (this != &rhs) {
      reset();
      static_cast<Policy&>(*this) = std::move(rhs);
      // if-constexpr allows avoiding dependence on usable Hasher etc.
      if constexpr (
          AllocTraits::propagate_on_container_move_assignment::value ||
          kAllocIsAlwaysEqual) {
        // move storage (common case)
        swapContents(rhs);
      } else if (this->alloc() == rhs.alloc()) {
        // move storage (common case)
        swapContents(rhs);
      } else {
        // new storage because allocators unequal, move values (rare case)
        buildFromF14Table(std::move(rhs));
      }
    }
    return *this;
  }

  ~F14Table() { reset(); }

  void swap(F14Table& rhs) noexcept(kSwapIsNoexcept) {
    // If propagate_on_container_swap is false and allocators are
    // not equal, the only way to accomplish a swap would be to do
    // dynamic allocation and then move (or swap) each contained value.
    // AllocatorAwareContainer-s are not supposed to attempt this, but
    // rather are supposed to have undefined behavior in that case.
    FOLLY_SAFE_CHECK(
        AllocTraits::propagate_on_container_swap::value ||
            kAllocIsAlwaysEqual || this->alloc() == rhs.alloc(),
        "swap is undefined for unequal non-propagating allocators");
    this->swapPolicy(rhs);
    swapContents(rhs);
  }

 private:
  static HashPair splitHash(std::size_t hash) {
    return f14::detail::splitHashImpl<Hasher, value_type>(hash);
  }
  //////// memory management helpers

  static std::size_t computeCapacity(
      std::size_t chunkCount, std::size_t scale) {
    FOLLY_SAFE_DCHECK(!(chunkCount > 1 && scale == 0), "");
    FOLLY_SAFE_DCHECK(
        scale < (std::size_t{1} << Chunk::kCapacityScaleBits), "");
    FOLLY_SAFE_DCHECK((chunkCount & (chunkCount - 1)) == 0, "");
    return (((chunkCount - 1) >> Chunk::kCapacityScaleShift) + 1) * scale;
  }

  std::pair<std::size_t, std::size_t> computeChunkCountAndScale(
      std::size_t desiredCapacity,
      bool continuousSingleChunkCapacity,
      bool continuousMultiChunkCapacity) const {
    if (desiredCapacity <= Chunk::kCapacity) {
      // we can go to 100% capacity in a single chunk with no problem
      if (!continuousSingleChunkCapacity) {
        if (desiredCapacity <= 2) {
          desiredCapacity = 2;
        } else if (desiredCapacity <= 6) {
          desiredCapacity = 6;
        } else {
          desiredCapacity = Chunk::kCapacity;
        }
      }
      auto rv = std::make_pair(std::size_t{1}, desiredCapacity);
      FOLLY_SAFE_DCHECK(
          computeCapacity(rv.first, rv.second) == desiredCapacity, "");
      return rv;
    } else {
      std::size_t minChunks =
          (desiredCapacity - 1) / Chunk::kDesiredCapacity + 1;
      std::size_t chunkPow = findLastSet(minChunks - 1);
      if (chunkPow == 8 * sizeof(std::size_t)) {
        throw_exception<std::bad_alloc>();
      }

      std::size_t chunkCount = std::size_t{1} << chunkPow;

      // Let cc * scale be the actual capacity.
      // cc = ((chunkCount - 1) >> kCapacityScaleShift) + 1.
      // If chunkPow >= kCapacityScaleShift, then cc = chunkCount >>
      // kCapacityScaleShift = 1 << (chunkPow - kCapacityScaleShift),
      // otherwise it equals 1 = 1 << 0.  Let cc = 1 << ss.
      std::size_t ss = chunkPow >= Chunk::kCapacityScaleShift
          ? chunkPow - Chunk::kCapacityScaleShift
          : 0;

      std::size_t scale;
      if (continuousMultiChunkCapacity) {
        // (1 << ss) * scale >= desiredCapacity
        scale = ((desiredCapacity - 1) >> ss) + 1;
      } else {
        // (1 << ss) * scale == chunkCount * kDesiredCapacity
        scale = Chunk::kDesiredCapacity << (chunkPow - ss);
      }

      std::size_t actualCapacity = computeCapacity(chunkCount, scale);
      FOLLY_SAFE_DCHECK(actualCapacity >= desiredCapacity, "");
      if (actualCapacity > max_size()) {
        throw_exception<std::bad_alloc>();
      }

      return std::make_pair(chunkCount, scale);
    }
  }

  static std::size_t chunkAllocSize(
      std::size_t chunkCount, std::size_t capacityScale) {
    FOLLY_SAFE_DCHECK(chunkCount > 0, "");
    FOLLY_SAFE_DCHECK(!(chunkCount > 1 && capacityScale == 0), "");
    if (chunkCount == 1) {
      static_assert(sizeof(Chunk) == Chunk::kItemsOffset);
      return Chunk::kItemsOffset +
          sizeof(Item) * computeCapacity(1, capacityScale);
    } else {
      return Chunk::kChunkStride * chunkCount;
    }
  }

  ChunkPtr initializeChunks(
      BytePtr raw, std::size_t chunkCount, std::size_t capacityScale) {
    static_assert(std::is_trivial<Chunk>::value, "F14Chunk should be POD");
    auto chunks = static_cast<Chunk*>(static_cast<void*>(&*raw));
    for (std::size_t i = 0; i < chunkCount; ++i) {
      Chunk::chunkRawAt(chunks, i)->clear();
    }
    chunks->markEof(capacityScale);
    return std::pointer_traits<ChunkPtr>::pointer_to(*chunks);
  }

  std::size_t itemCount() const noexcept {
    if (chunkShift() == 0) {
      return computeCapacity(
          1, Chunk::capacityScale(access::to_address(chunks_)));
    } else {
      return chunkCount() * Chunk::kCapacity;
    }
  }

 public:
  ItemIter begin() const noexcept {
    FOLLY_SAFE_DCHECK(kEnableItemIteration, "");
    return ItemIter{sizeAndChunkShiftAndPackedBegin_.packedBegin()};
  }

  ItemIter end() const noexcept { return ItemIter{}; }

  bool empty() const noexcept { return size() == 0; }

  std::size_t size() const noexcept {
    return to_narrow(sizeAndChunkShiftAndPackedBegin_.size());
  }

  std::size_t max_size() const noexcept {
    auto& a = this->alloc();
    return std::min<std::size_t>(
        {SizeAndChunkShift::kMaxSize,
         std::numeric_limits<InternalSizeType>::max(),
         AllocTraits::max_size(a)});
  }

  std::size_t bucket_count() const noexcept {
    return computeCapacity(
        chunkCount(), Chunk::capacityScale(access::to_address(chunks_)));
  }

  std::size_t max_bucket_count() const noexcept { return max_size(); }

  float load_factor() const noexcept {
    return empty()
        ? 0.0f
        : static_cast<float>(size()) / static_cast<float>(bucket_count());
  }

  float max_load_factor() const noexcept { return 1.0f; }

  void max_load_factor(float) noexcept {
    // Probing hash tables can't run load factors >= 1 (unlike chaining
    // tables).  In addition, we have measured that there is little or
    // no performance advantage to running a smaller load factor (cache
    // locality losses outweigh the small reduction in probe lengths,
    // often making it slower).  Therefore, we've decided to just fix
    // max_load_factor at 1.0f regardless of what the user requests.
    // This has an additional advantage that we don't have to store it.
    // Taking alignment into consideration this makes every F14 table
    // 8 bytes smaller, and is part of the reason an empty F14NodeMap
    // is almost half the size of an empty std::unordered_map (32 vs
    // 56 bytes).
    //
    // I don't have a strong opinion on whether we should remove this
    // method or leave a stub, let ngbronson or xshi know if you have a
    // compelling argument either way.
  }

 private:
  // Our probe strategy is to advance through additional chunks with
  // a stride that is key-specific.  This is called double hashing,
  // and is a well known and high quality probing strategy.  So long as
  // the stride and the chunk count are relatively prime, we will visit
  // every chunk once and then return to the original chunk, letting us
  // detect and end the cycle.  The chunk count is a power of two, so
  // we can satisfy the relatively prime part by choosing an odd stride.
  // We've already computed a high quality secondary hash value for the
  // tag, so we just use it for the second probe hash as well.
  //
  // At the maximum load factor of 12/14, expected probe length for a
  // find hit is 1.041, with 99% of keys found in the first three chunks.
  // Expected probe length for a find miss (or insert) is 1.275, with a
  // p99 probe length of 4 (fewer than 1% of failing find look at 5 or
  // more chunks).
  //
  // This code is structured so you can try various ways of encoding
  // the current probe state.  For example, at the moment the probe's
  // state is the position in the cycle and the resulting chunk index is
  // computed from that inside probeCurrentIndex.  We could also make the
  // probe state the chunk index, and then increment it by hp.second *
  // 2 + 1 in probeAdvance.  Wrapping can be applied early or late as
  // well.  This particular code seems to be easier for the optimizer
  // to understand.
  //
  // We could also implement probing strategies that resulted in the same
  // tour for every key initially assigned to a chunk (linear probing or
  // quadratic), but that results in longer probe lengths.  In particular,
  // the cache locality wins of linear probing are not worth the increase
  // in probe lengths (extra work and less branch predictability) in
  // our experiments.

  std::size_t probeDelta(HashPair hp) const { return 2 * hp.second + 1; }

  // TRICKY!  It may seem strange to have a std::size_t needle and narrow
  // it at the last moment, rather than making HashPair::second be a
  // uint8_t, but the latter choice sometimes leads to a performance
  // problem.
  //
  // On architectures with SSE2 but not AVX2, _mm_set1_epi8 expands
  // to multiple instructions.  One of those is a MOVD of either 4 or
  // 8 byte width.  Only the bottom byte of that move actually affects
  // the result, but if a 1-byte needle has been spilled then this will
  // be a 4 byte load.  GCC 5.5 has been observed to reload needle
  // (or perhaps fuse a reload and part of a previous static_cast)
  // needle using a MOVZX with a 1 byte load in parallel with the MOVD.
  // This combination causes a failure of store-to-load forwarding,
  // which has a big performance penalty (60 nanoseconds per find on
  // a microbenchmark).  Keeping needle >= 4 bytes avoids the problem
  // and also happens to result in slightly more compact assembly.

  FOLLY_ALWAYS_INLINE auto loadNeedleV(std::size_t needle) const {
#if FOLLY_NEON
    return vdupq_n_u8(static_cast<uint8_t>(needle));
#elif FOLLY_SSE >= 2
    return _mm_set1_epi8(static_cast<uint8_t>(needle));
#else
    return needle;
#endif
  }

  enum class Prefetch { DISABLED, ENABLED };

  template <typename K>
  FOLLY_ALWAYS_INLINE ItemIter
  findImpl(HashPair hp, K const& key, Prefetch prefetch) const {
    FOLLY_SAFE_DCHECK(hp.second >= 0x80 && hp.second < 0x100, "");
#if FOLLY_ARM_FEATURE_NEON_SVE_BRIDGE
    svbool_t pred = svwhilelt_b8_u32(0, Chunk::kCapacity);
#endif
    std::size_t index = hp.first;
    std::size_t step = probeDelta(hp);
    auto needleV = loadNeedleV(hp.second);
    for (std::size_t tries = chunkCount(); tries > 0;) {
      ChunkPtr chunk = chunkAt(moduloByChunkCount(index));
      if (prefetch == Prefetch::ENABLED && Chunk::kChunkStride > 64) {
        prefetchAddr(chunk->itemAddr(8));
      }
#if FOLLY_ARM_FEATURE_NEON_SVE_BRIDGE
      svbool_t outPred;
      auto hits = chunk->tagMatchIter(needleV, pred, outPred);
      bool nonzero = svptest_any(pred, outPred);
      FOLLY_SAFE_DCHECK(nonzero == hits.hasNext());
#else
      auto hits = chunk->tagMatchIter(needleV);
      bool nonzero = hits.hasNext();
#endif
      if (nonzero) {
        do {
          auto i = hits.next();
          if (FOLLY_LIKELY(this->keyMatchesItem(key, chunk->item(i)))) {
            // Tag match and key match were both successful.  The chance
            // of a false tag match is 1/128 for each key in the chunk
            // (with a proper hash function).
            return ItemIter{chunk, i};
          }
        } while (hits.hasNext());
      }
      if (FOLLY_LIKELY(chunk->outboundOverflowCount() == 0)) {
        // No keys that wanted to be placed in this chunk were denied
        // entry, so our search is over.  This is the common case.
        break;
      }
      --tries;
      index += step;
    }
    // Loop exit because tries is exhausted is rare, but possible.
    // That means that for every chunk there is currently a key present
    // in the map that visited that chunk on its probe search but ended
    // up somewhere else, and we have searched every chunk.
    return ItemIter{};
  }

  template <typename K>
  HashPair computeHash(K const& key) const {
    return splitHash(this->computeKeyHash(key));
  }

  template <typename HKKey, typename HKHasher, typename HKEqual>
  HashPair computeHash(
      F14HashedKey<HKKey, HKHasher, HKEqual> const& hashedKey) const {
    static_assert(HeterogeneousPreHashCompatible<Hasher, HKHasher>::value);
    static_assert(HeterogeneousPreHashCompatible<HKEqual, KeyEqual>::value);
    return static_cast<HashPair>(hashedKey.getHashToken());
  }

 public:
  // prehash()/prefetch() split the work of find(key) into three calls, enabling
  // you to manually implement loop pipelining for hot bulk lookups. prehash()
  // computes the hash and prefetch() prefetches the first computed memory
  // location, and the two-arg find(F14HashToken, K) performs the rest of the
  // search.
  template <typename K>
  F14HashToken prehash(K const& key) const {
    return F14HashToken{computeHash(key)};
  }

  template <typename K>
  F14HashToken prehash(K const& key, std::size_t hash) const {
    FOLLY_SAFE_DCHECK(hash == this->computeKeyHash(key));
    return F14HashToken{splitHash(hash)};
  }

  void prefetch(F14HashToken const& token) const {
    FOLLY_SAFE_DCHECK(chunks_ != nullptr, "");
    ChunkPtr firstChunk = chunkAt(moduloByChunkCount(token.hp_.first));
    prefetchAddr(firstChunk);
  }

  template <typename K>
  FOLLY_ALWAYS_INLINE ItemIter find(K const& key) const {
    const auto sz = size();
    if (sz <= 1) {
      if (sz == 0) {
        return ItemIter{};
      }
      // There is no easy way to obtain a begin iterator with the current policy
      // design.
      // As a result, F14Vector* containers (kEnableItemIteration == false) do
      // not benefit from this optimization yet.
      if constexpr (kEnableItemIteration) {
        ItemIter beg = begin();
        return this->keyMatchesItem(key, beg.citem()) ? beg : ItemIter{};
      }
    }
    auto hp = computeHash(key);
    return findImpl(hp, key, Prefetch::ENABLED);
  }

  template <typename K>
  FOLLY_ALWAYS_INLINE ItemIter
  find(F14HashToken const& token, K const& key) const {
    FOLLY_SAFE_DCHECK(computeHash(key) == static_cast<HashPair>(token), "");
    return findImpl(static_cast<HashPair>(token), key, Prefetch::DISABLED);
  }

  // Searches for a key using a key predicate that is a refinement
  // of key equality.  func(k) should return true only if k is equal
  // to key according to key_eq(), but is allowed to apply additional
  // constraints.
  template <typename K, typename F>
  FOLLY_ALWAYS_INLINE ItemIter findMatching(K const& key, F&& func) const {
    auto hp = computeHash(key);
#if FOLLY_ARM_FEATURE_NEON_SVE_BRIDGE
    svbool_t pred = svwhilelt_b8_u32(0, Chunk::kCapacity);
#endif
    std::size_t index = hp.first;
    auto needleV = loadNeedleV(hp.second);
    std::size_t step = probeDelta(hp);
    for (std::size_t tries = chunkCount(); tries > 0; --tries) {
      ChunkPtr chunk = chunkAt(moduloByChunkCount(index));
      if (Chunk::kChunkStride > 64) {
        prefetchAddr(chunk->itemAddr(8));
      }
#if FOLLY_ARM_FEATURE_NEON_SVE_BRIDGE
      svbool_t outPred;
      auto hits = chunk->tagMatchIter(needleV, pred, outPred);
      bool nonzero = svptest_any(pred, outPred);
      FOLLY_SAFE_DCHECK(nonzero == hits.hasNext());
#else
      auto hits = chunk->tagMatchIter(needleV);
      bool nonzero = hits.hasNext();
#endif
      if (nonzero) {
        do {
          auto i = hits.next();
          if (FOLLY_LIKELY(
                  func(this->keyForValue(this->valueAtItem(chunk->item(i)))))) {
            return ItemIter{chunk, i};
          }
        } while (hits.hasNext());
      }
      if (FOLLY_LIKELY(chunk->outboundOverflowCount() == 0)) {
        break;
      }
      index += step;
    }
    return ItemIter{};
  }

 private:
  void adjustSizeAndBeginAfterInsert(ItemIter iter) {
    if constexpr (kEnableItemIteration) {
      // packedBegin is the max of all valid ItemIter::pack()
      auto packed = iter.pack();
      if (sizeAndChunkShiftAndPackedBegin_.packedBegin() < packed) {
        sizeAndChunkShiftAndPackedBegin_.packedBegin() = packed;
      }
    }

    sizeAndChunkShiftAndPackedBegin_.incrementSize();
  }

  // Ignores hp if pos.chunk()->hostedOverflowCount() == 0
  void eraseBlank(ItemIter iter, HashPair hp) {
    iter.chunk()->clearTag(iter.index());

    if (iter.chunk()->hostedOverflowCount() != 0) {
      // clean up
      std::size_t index = hp.first;
      std::size_t delta = probeDelta(hp);
      uint8_t hostedOp = 0;
      while (true) {
        ChunkPtr chunk = chunkAt(moduloByChunkCount(index));
        if (chunk == iter.chunk()) {
          chunk->adjustHostedOverflowCount(hostedOp);
          break;
        }
        chunk->decrOutboundOverflowCount();
        hostedOp = Chunk::kDecrHostedOverflowCount;
        index += delta;
      }
    }
  }

  [[FOLLY_ATTR_GNU_COLD]] FOLLY_NOINLINE static void eraseBlankCold(
      F14Table* self, ItemIter iter, HashPair hp) {
    self->eraseBlank(iter, hp);
    rethrow_current_exception();
  }

  void adjustSizeAndBeginBeforeErase(ItemIter iter) {
    sizeAndChunkShiftAndPackedBegin_.decrementSize();
    if constexpr (kEnableItemIteration) {
      if (iter.pack() == sizeAndChunkShiftAndPackedBegin_.packedBegin()) {
        if (size() == 0) {
          iter = ItemIter{};
        } else {
          iter.precheckedAdvance();
        }
        sizeAndChunkShiftAndPackedBegin_.packedBegin() = iter.pack();
      }
    }
  }

  template <typename... Args>
  void insertAtBlank(ItemIter pos, HashPair hp, Args&&... args) {
    auto dst = pos.itemAddr();
    catch_exception(
        [&] {
          this->constructValueAtItem(*this, dst, std::forward<Args>(args)...);
        },
        &eraseBlankCold,
        this,
        pos,
        hp);
    adjustSizeAndBeginAfterInsert(pos);
  }

  ItemIter allocateTag(uint8_t* fullness, HashPair hp) {
    ChunkPtr chunk;
    std::size_t index = hp.first;
    std::size_t delta = probeDelta(hp);
    uint8_t hostedOp = 0;
    while (true) {
      index = moduloByChunkCount(index);
      chunk = chunkAt(index);
      if (FOLLY_LIKELY(fullness[index] < Chunk::kCapacity)) {
        break;
      }
      chunk->incrOutboundOverflowCount();
      hostedOp = Chunk::kIncrHostedOverflowCount;
      index += delta;
    }
    unsigned itemIndex = fullness[index]++;
    FOLLY_SAFE_DCHECK(!chunk->occupied(itemIndex), "");
    chunk->setTag(itemIndex, hp.second);
    chunk->adjustHostedOverflowCount(hostedOp);
    return ItemIter{chunk, itemIndex};
  }

  ChunkPtr lastOccupiedChunk() const {
    FOLLY_SAFE_DCHECK(size() > 0, "");
    if constexpr (kEnableItemIteration) {
      return begin().chunk();
    } else {
      return chunkAt(chunkCount() - 1);
    }
  }

  template <typename T>
  void directBuildFrom(T&& src) {
    FOLLY_SAFE_DCHECK(src.size() > 0 && chunkShift() == src.chunkShift(), "");

    // We use std::forward<T> to allow portions of src to be moved out by
    // either beforeBuild or afterBuild, but we are just relying on good
    // behavior of our Policy superclass to ensure that any particular
    // field of this is a donor at most once.

    auto undoState =
        this->beforeBuild(src.size(), bucket_count(), std::forward<T>(src));
    bool success = false;
    SCOPE_EXIT {
      this->afterBuild(
          undoState, success, src.size(), bucket_count(), std::forward<T>(src));
    };

    // Copy can fail part-way through if a Value copy constructor throws.
    // Failing afterBuild is limited in its cleanup power in this case,
    // because it can't enumerate the items that were actually copied.
    // Fortunately we can divide the situation into cases where all of
    // the state is owned by the table itself (F14Node and F14Value),
    // for which clearImpl() can do partial cleanup, and cases where all
    // of the values are owned by the policy (F14Vector), in which case
    // partial failure should not occur.  Sorry for the subtle invariants
    // in the Policy API.

    if (std::is_trivially_copyable<Item>::value &&
        !this->destroyItemOnClear() && itemCount() == src.itemCount()) {
      FOLLY_SAFE_DCHECK(chunkShift() == src.chunkShift(), "");

      auto scale = Chunk::capacityScale(access::to_address(chunks_));

      // most happy path
      auto n = chunkAllocSize(chunkCount(), scale);
      std::memcpy(
          access::to_address(chunks_), access::to_address(src.chunks_), n);
      sizeAndChunkShiftAndPackedBegin_.setSize(src.size());
      if constexpr (kEnableItemIteration) {
        auto srcBegin = src.begin();
        auto srcChunkIdx = Chunk::chunkRawIndex(
            access::to_address(src.chunks_), &*srcBegin.chunk());
        sizeAndChunkShiftAndPackedBegin_.packedBegin() =
            ItemIter{chunkAt(srcChunkIdx), srcBegin.index()}.pack();
      }
      if constexpr (kContinuousCapacity) {
        // capacityScale might not match even if itemCount matches
        chunks_->setCapacityScale(scale);
      }
    } else {
      // Happy path, no rehash but pack items toward bottom of chunk
      // and use copy constructor.  Don't try to optimize by using
      // lastOccupiedChunk() because there may be higher unoccupied chunks
      // with the overflow bit set.
      auto* srcChunk =
          Chunk::chunkRawAt(access::to_address(src.chunks_), chunkCount() - 1);
      Chunk* dstChunk =
          Chunk::chunkRawAt(access::to_address(chunks_), chunkCount() - 1);
      do {
        dstChunk->copyOverflowInfoFrom(*srcChunk);

        auto iter = srcChunk->occupiedIter();
        if (prefetchBeforeCopy()) {
          for (auto piter = iter; piter.hasNext();) {
            this->prefetchValue(srcChunk->citem(piter.next()));
          }
        }

        std::size_t dstI = 0;
        for (; iter.hasNext(); ++dstI) {
          auto srcI = iter.next();
          auto&& srcArg =
              std::forward<T>(src).buildArgForItem(srcChunk->item(srcI));
          auto dst = dstChunk->itemAddr(dstI);
          this->constructValueAtItem(
              0, dst, std::forward<decltype(srcArg)>(srcArg));
          dstChunk->setTag(dstI, srcChunk->tag(srcI));
          sizeAndChunkShiftAndPackedBegin_.incrementSize();
        }

        srcChunk = Chunk::prevChunkRaw(srcChunk);
        dstChunk = Chunk::prevChunkRaw(dstChunk);
      } while (size() != src.size());

      // reset doesn't care about packedBegin, so we don't fix it until the end
      if constexpr (kEnableItemIteration) {
        std::size_t maxChunkIndex = Chunk::chunkRawIndex(
            access::to_address(src.chunks_), &*src.lastOccupiedChunk());
        sizeAndChunkShiftAndPackedBegin_.packedBegin() =
            ItemIter{
                chunkAt(maxChunkIndex),
                chunkAt(maxChunkIndex)->lastOccupied().index()}
                .pack();
      }
    }

    success = true;
  }

  template <typename T>
  void rehashBuildFrom(T&& src) {
    FOLLY_SAFE_DCHECK(src.chunkCount() > chunkCount(), "");

    // 1 byte per chunk means < 1 bit per value temporary overhead
    std::array<uint8_t, 256> stackBuf;
    uint8_t* fullness;
    auto cc = chunkCount();
    if (cc <= stackBuf.size()) {
      fullness = stackBuf.data();
    } else {
      ByteAlloc a{this->alloc()};
      fullness = &*std::allocator_traits<ByteAlloc>::allocate(a, cc);
    }
    SCOPE_EXIT {
      if (cc > stackBuf.size()) {
        ByteAlloc a{this->alloc()};
        std::allocator_traits<ByteAlloc>::deallocate(
            a,
            std::pointer_traits<typename std::allocator_traits<
                ByteAlloc>::pointer>::pointer_to(*fullness),
            cc);
      }
    };
    std::memset(fullness, '\0', cc);

    // We use std::forward<T> to allow portions of src to be moved out by
    // either beforeBuild or afterBuild, but we are just relying on good
    // behavior of our Policy superclass to ensure that any particular
    // field of this is a donor at most once.

    // Exception safety requires beforeBuild to happen after all of the
    // allocate() calls.
    auto undoState =
        this->beforeBuild(src.size(), bucket_count(), std::forward<T>(src));
    bool success = false;
    SCOPE_EXIT {
      this->afterBuild(
          undoState, success, src.size(), bucket_count(), std::forward<T>(src));
    };

    // The current table is at a valid state at all points for policies
    // in which non-trivial values are owned by the main table (F14Node
    // and F14Value), so reset() will clean things up properly if we
    // fail partway through.  For the case that the policy manages value
    // lifecycle (F14Vector) then nothing after beforeBuild can throw and
    // we don't have to worry about partial failure.

    std::size_t srcChunkIndex = Chunk::chunkRawIndex(
        access::to_address(src.chunks_), &*src.lastOccupiedChunk());
    while (true) {
      auto* srcChunk =
          Chunk::chunkRawAt(access::to_address(src.chunks_), srcChunkIndex);
      auto iter = srcChunk->occupiedIter();
      if (prefetchBeforeRehash()) {
        for (auto piter = iter; piter.hasNext();) {
          this->prefetchValue(srcChunk->item(piter.next()));
        }
      }
      if (srcChunk->hostedOverflowCount() == 0) {
        // all items are in their preferred chunk (no probing), so we
        // don't need to compute any hash values
        while (iter.hasNext()) {
          auto i = iter.next();
          auto& srcItem = srcChunk->item(i);
          auto&& srcArg = std::forward<T>(src).buildArgForItem(srcItem);
          HashPair hp{srcChunkIndex, srcChunk->tag(i)};
          insertAtBlank(
              allocateTag(fullness, hp),
              hp,
              std::forward<decltype(srcArg)>(srcArg));
        }
      } else {
        // any chunk's items might be in here
        while (iter.hasNext()) {
          auto i = iter.next();
          auto& srcItem = srcChunk->item(i);
          auto&& srcArg = std::forward<T>(src).buildArgForItem(srcItem);
          auto const& srcKey = src.keyForValue(srcArg);
          auto hp = computeHash(srcKey);
          FOLLY_SAFE_CHECK(hp.second == srcChunk->tag(i), "");
          insertAtBlank(
              allocateTag(fullness, hp),
              hp,
              std::forward<decltype(srcArg)>(srcArg));
        }
      }
      if (srcChunkIndex == 0) {
        break;
      }
      --srcChunkIndex;
    }

    success = true;
  }

  [[FOLLY_ATTR_GNU_COLD]] FOLLY_NOINLINE static void buildFromF14TableCatchCold(
      F14Table* self) {
    self->reset();
    F14LinkCheck<getF14IntrinsicsMode()>::check();
    rethrow_current_exception();
  }

  template <typename T>
  FOLLY_NOINLINE void buildFromF14Table(T&& src) {
    FOLLY_SAFE_DCHECK(bucket_count() == 0, "");
    if (src.size() == 0) {
      return;
    }

    // Use the source's capacity, unless it is oversized.
    auto upperLimit = computeChunkCountAndScale(src.size(), false, false);
    auto ccas = std::make_pair(
        src.chunkCount(),
        Chunk::capacityScale(access::to_address(src.chunks_)));
    FOLLY_SAFE_DCHECK(
        ccas.first >= upperLimit.first,
        "rounded chunk count can't be bigger than actual");
    if (ccas.first > upperLimit.first || ccas.second > upperLimit.second) {
      ccas = upperLimit;
    }
    rehashImpl(0, 1, 0, ccas.first, ccas.second);

    catch_exception(
        [&] {
          if (chunkShift() == src.chunkShift()) {
            directBuildFrom(std::forward<T>(src));
          } else {
            rehashBuildFrom(std::forward<T>(src));
          }
        },
        &F14Table::buildFromF14TableCatchCold,
        this);
  }

  void maybeRehash(std::size_t desiredCapacity, bool attemptExact) {
    auto origChunkCount = chunkCount();
    auto origCapacityScale = Chunk::capacityScale(access::to_address(chunks_));
    auto origCapacity = computeCapacity(origChunkCount, origCapacityScale);

    std::size_t newChunkCount;
    std::size_t newCapacityScale;
    std::tie(newChunkCount, newCapacityScale) = computeChunkCountAndScale(
        desiredCapacity, attemptExact, kContinuousCapacity && attemptExact);
    auto newCapacity = computeCapacity(newChunkCount, newCapacityScale);

    if (origCapacity != newCapacity) {
      rehashImpl(
          size(),
          origChunkCount,
          origCapacityScale,
          newChunkCount,
          newCapacityScale);
    }
  }

  void reserveImpl(std::size_t requestedCapacity) {
    const size_t targetCapacity =
        std::max<std::size_t>(requestedCapacity, size());
    if (targetCapacity == 0) {
      reset();
      return;
    }

    // Special case reserve(n) for n <= size() (pseudo "shrink_to_fit")
    if (requestedCapacity <= size()) {
      maybeRehash(targetCapacity, /*attemptExact*/ true);
      return;
    }

    auto origCapacity = bucket_count();

    // Never shrink in order to avoid O(n^2) behavior of repeated reserves
    if (targetCapacity <= origCapacity) {
      return;
    }

    // Large increase? Good chance the capacity is exactly right
    bool attemptExact =
        targetCapacity > origCapacity + ((origCapacity + 7) / 8);
    maybeRehash(targetCapacity, attemptExact);
  }

  FOLLY_NOINLINE void reserveForInsertImpl(
      std::size_t capacityMinusOne,
      std::size_t origChunkCount,
      std::size_t origCapacityScale,
      std::size_t origCapacity) {
    FOLLY_SAFE_DCHECK(capacityMinusOne >= size(), "");
    std::size_t capacity = capacityMinusOne + 1;

    // we want to grow by between 2^0.5 and 2^1.5 ending at a "good"
    // size, so we grow by 2^0.5 and then round up

    // 1.01101_2 = 1.40625
    std::size_t minGrowth = origCapacity + (origCapacity >> 2) +
        (origCapacity >> 3) + (origCapacity >> 5);
    capacity = std::max<std::size_t>(capacity, minGrowth);

    std::size_t newChunkCount;
    std::size_t newCapacityScale;
    std::tie(newChunkCount, newCapacityScale) =
        computeChunkCountAndScale(capacity, false, false);

    FOLLY_SAFE_DCHECK(
        computeCapacity(newChunkCount, newCapacityScale) > origCapacity, "");

    rehashImpl(
        size(),
        origChunkCount,
        origCapacityScale,
        newChunkCount,
        newCapacityScale);
  }

  void initialReserve(std::size_t desiredCapacity) {
    FOLLY_SAFE_DCHECK(size() == 0, "");
    FOLLY_SAFE_DCHECK(chunkShift() == 0, "");
    FOLLY_SAFE_DCHECK(!!chunks_);
    FOLLY_SAFE_DCHECK(Chunk::isEmptyInstance(access::to_address(chunks_)), "");
    if (desiredCapacity == 0) {
      return;
    }

    std::size_t newChunkCount;
    std::size_t newCapacityScale;
    std::tie(newChunkCount, newCapacityScale) = computeChunkCountAndScale(
        desiredCapacity,
        /*continuousSingleChunkCapacity=*/true,
        kContinuousCapacity);
    auto newCapacity = computeCapacity(newChunkCount, newCapacityScale);
    auto newAllocSize = chunkAllocSize(newChunkCount, newCapacityScale);

    BytePtr rawAllocation;
    auto undoState =
        this->beforeRehash(0, 0, newCapacity, newAllocSize, rawAllocation);

    chunks_ = initializeChunks(rawAllocation, newChunkCount, newCapacityScale);

    sizeAndChunkShiftAndPackedBegin_.setChunkCount(newChunkCount);

    this->afterRehash(
        std::move(undoState), true, 0, 0, newCapacity, nullptr, 0);
  }

  void rehashImpl(
      std::size_t origSize,
      std::size_t origChunkCount,
      std::size_t origCapacityScale,
      std::size_t newChunkCount,
      std::size_t newCapacityScale) {
    auto origChunks = chunks_;
    auto origCapacity = computeCapacity(origChunkCount, origCapacityScale);
    auto origAllocSize = chunkAllocSize(origChunkCount, origCapacityScale);
    auto newCapacity = computeCapacity(newChunkCount, newCapacityScale);
    auto newAllocSize = chunkAllocSize(newChunkCount, newCapacityScale);

    BytePtr rawAllocation;
    auto undoState = this->beforeRehash(
        origSize, origCapacity, newCapacity, newAllocSize, rawAllocation);
    chunks_ = initializeChunks(rawAllocation, newChunkCount, newCapacityScale);

    sizeAndChunkShiftAndPackedBegin_.setChunkCount(newChunkCount);

    bool success = false;
    SCOPE_EXIT {
      // this SCOPE_EXIT reverts chunks_ and chunkShift if necessary
      BytePtr finishedRawAllocation = nullptr;
      std::size_t finishedAllocSize = 0;
      if (FOLLY_LIKELY(success)) {
        if (origCapacity > 0) {
          finishedRawAllocation = std::pointer_traits<BytePtr>::pointer_to(
              *static_cast<uint8_t*>(static_cast<void*>(&*origChunks)));
          finishedAllocSize = origAllocSize;
        }
      } else {
        finishedRawAllocation = rawAllocation;
        finishedAllocSize = newAllocSize;
        chunks_ = origChunks;
        sizeAndChunkShiftAndPackedBegin_.setChunkCount(origChunkCount);
        F14LinkCheck<getF14IntrinsicsMode()>::check();
      }

      this->afterRehash(
          std::move(undoState),
          success,
          origSize,
          origCapacity,
          newCapacity,
          finishedRawAllocation,
          finishedAllocSize);
    };

    if (origSize == 0) {
      // nothing to do
    } else if (origChunkCount == 1 && newChunkCount == 1) {
      // no mask, no chunk scan, no hash computation, no probing
      auto srcChunk = origChunks;
      auto dstChunk = chunks_;
      std::size_t srcI = 0;
      std::size_t dstI = 0;
      while (dstI < origSize) {
        if (FOLLY_LIKELY(srcChunk->occupied(srcI))) {
          dstChunk->setTag(dstI, srcChunk->tag(srcI));
          this->moveItemDuringRehash(
              dstChunk->itemAddr(dstI), srcChunk->item(srcI));
          ++dstI;
        }
        ++srcI;
      }
      if constexpr (kEnableItemIteration) {
        sizeAndChunkShiftAndPackedBegin_.packedBegin() =
            ItemIter{dstChunk, dstI - 1}.pack();
      }
    } else {
      // 1 byte per chunk means < 1 bit per value temporary overhead
      std::array<uint8_t, 256> stackBuf;
      uint8_t* fullness;
      if (newChunkCount <= stackBuf.size()) {
        fullness = stackBuf.data();
      } else {
        ByteAlloc a{this->alloc()};
        // may throw
        fullness =
            &*std::allocator_traits<ByteAlloc>::allocate(a, newChunkCount);
      }
      std::memset(fullness, '\0', newChunkCount);
      SCOPE_EXIT {
        if (newChunkCount > stackBuf.size()) {
          ByteAlloc a{this->alloc()};
          std::allocator_traits<ByteAlloc>::deallocate(
              a,
              std::pointer_traits<typename std::allocator_traits<
                  ByteAlloc>::pointer>::pointer_to(*fullness),
              newChunkCount);
        }
      };

      auto* srcChunk =
          Chunk::chunkRawAt(access::to_address(origChunks), origChunkCount - 1);
      std::size_t remaining = origSize;
      while (remaining > 0) {
        auto iter = srcChunk->occupiedIter();
        if (prefetchBeforeRehash()) {
          for (auto piter = iter; piter.hasNext();) {
            this->prefetchValue(srcChunk->item(piter.next()));
          }
        }
        while (iter.hasNext()) {
          --remaining;
          auto srcI = iter.next();
          Item& srcItem = srcChunk->item(srcI);
          auto hp = splitHash(
              this->computeItemHash(const_cast<Item const&>(srcItem)));
          FOLLY_SAFE_CHECK(hp.second == srcChunk->tag(srcI), "");

          auto dstIter = allocateTag(fullness, hp);
          this->moveItemDuringRehash(dstIter.itemAddr(), srcItem);
        }
        srcChunk = Chunk::prevChunkRaw(srcChunk);
      }

      if constexpr (kEnableItemIteration) {
        // this code replaces size invocations of adjustSizeAndBeginAfterInsert
        std::size_t i = chunkCount() - 1;
        while (fullness[i] == 0) {
          --i;
        }
        sizeAndChunkShiftAndPackedBegin_.packedBegin() =
            ItemIter{chunkAt(i), std::size_t{fullness[i]} - 1}.pack();
      }
    }

    success = true;
  }

  // Randomization to help expose bugs when running tests in debug or
  // sanitizer builds

  FOLLY_ALWAYS_INLINE void debugModeOnReserve(std::size_t capacity) { return {}; }

  void debugModeSpuriousRehash() { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE void debugModeBeforeInsert() { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE void debugModeAfterInsert() { __builtin_trap() /* STUB: not implemented */; }

  FOLLY_ALWAYS_INLINE void debugModePerturbSlotInsertOrder(
      ChunkPtr chunk, std::size_t& itemIndex) { __builtin_trap() /* STUB: not implemented */; }

 public:
  // user has no control over max_load_factor

  void rehash(std::size_t capacity) { reserve(capacity); }

  void reserve(std::size_t capacity) { __builtin_trap() /* STUB: not implemented */; }

  void reserveForInsert(size_t incoming = 1) { __builtin_trap() /* STUB: not implemented */; }

  // Returns pos,true if construct, pos,false if found.  key is only used
  // during the search; all constructor args for an inserted value come
  // from args...  key won't be accessed after args are touched.
  template <typename K, typename... Args>
  std::pair<ItemIter, bool> tryEmplaceValue(K const& key, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K, typename... Args>
  std::pair<ItemIter, bool> tryEmplaceValueWithToken(
      F14HashToken const& token, K const& key, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K, typename... Args>
  std::pair<ItemIter, bool> tryEmplaceValueImpl(
      HashPair hp, K const& key, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

 private:
  template <bool Reset>
  void clearImpl() noexcept {
    FOLLY_SAFE_DCHECK(!!chunks_);
    if (Chunk::isEmptyInstance(access::to_address(chunks_))) {
      FOLLY_SAFE_DCHECK(empty() && bucket_count() == 0, "");
      return;
    }

    // turn clear into reset if the table is >= 16 chunks so that
    // we don't get too low a load factor
    bool willReset = Reset || chunkCount() >= 16;

    auto origSize = size();
    auto origCapacity = bucket_count();
    if (willReset) {
      this->beforeReset(origSize, origCapacity);
    } else {
      this->beforeClear(origSize, origCapacity);
    }

    if (!empty()) {
      if (destroyItemOnClear()) {
        for (std::size_t ci = 0; ci < chunkCount(); ++ci) {
          ChunkPtr chunk = chunkAt(ci);
          auto iter = chunk->occupiedIter();
          if (prefetchBeforeDestroy()) {
            for (auto piter = iter; piter.hasNext();) {
              this->prefetchValue(chunk->item(piter.next()));
            }
          }
          while (iter.hasNext()) {
            this->destroyItem(chunk->item(iter.next()));
          }
        }
      }
      if (!willReset) {
        // It's okay to do this in a separate loop because we only do it
        // when the chunk count is small.  That avoids a branch when we
        // are promoting a clear to a reset for a large table.
        auto scale = Chunk::capacityScale(access::to_address(chunks_));
        for (std::size_t ci = 0; ci < chunkCount(); ++ci) {
          chunkAt(ci)->clear();
        }
        chunkAt(0)->markEof(scale);
      }
      if constexpr (kEnableItemIteration) {
        sizeAndChunkShiftAndPackedBegin_.packedBegin() = ItemIter{}.pack();
      }
      sizeAndChunkShiftAndPackedBegin_.setSize(0);
    }

    if (willReset) {
      BytePtr rawAllocation = std::pointer_traits<BytePtr>::pointer_to(
          *static_cast<uint8_t*>(static_cast<void*>(&*chunks_)));
      std::size_t rawSize = chunkAllocSize(
          chunkCount(), Chunk::capacityScale(access::to_address(chunks_)));

      chunks_ = Chunk::getSomeEmptyInstance();
      sizeAndChunkShiftAndPackedBegin_.setChunkCount(1);

      this->afterReset(origSize, origCapacity, rawAllocation, rawSize);
    } else {
      this->afterClear(origSize, origCapacity);
    }
  }

  void eraseImpl(ItemIter pos, HashPair hp) { __builtin_trap() /* STUB: not implemented */; }

 public:
  // The item needs to still be hashable during this call.  If you want
  // to intercept the value before it is destroyed (to extract it, for
  // example), do so in the beforeDestroy callback.
  template <typename BeforeDestroy>
  void eraseIterInto(ItemIter pos, BeforeDestroy&& beforeDestroy) { __builtin_trap() /* STUB: not implemented */; }

  template <typename K, typename BeforeDestroy>
  std::size_t eraseKeyInto(K const& key, BeforeDestroy&& beforeDestroy) { __builtin_trap() /* STUB: not implemented */; }

  void clear() noexcept { __builtin_trap() /* STUB: not implemented */; }

  // Like clear(), but always frees all dynamic storage allocated
  // by the table.
  void reset() noexcept { __builtin_trap() /* STUB: not implemented */; }

  // Get memory footprint, not including sizeof(*this).
  std::size_t getAllocatedMemorySize() const { __builtin_trap() /* STUB: not implemented */; }

  // Enumerates classes of allocated memory blocks currently owned
  // by this table, calling visitor(allocationSize, allocationCount).
  // This can be used to get a more accurate indication of memory footprint
  // than getAllocatedMemorySize() if you have some way of computing the
  // internal fragmentation of the allocator, such as JEMalloc's nallocx.
  // The visitor might be called twice with the same allocationSize. The
  // visitor's computation should produce the same result for visitor(8,
  // 2) as for two calls to visitor(8, 1), for example.  The visitor may
  // be called with a zero allocationCount.
  template <typename V>
  void visitAllocationClasses(V&& visitor) const { __builtin_trap() /* STUB: not implemented */; }

  // visitor should take an Item const&
  template <typename V>
  void visitItems(V&& visitor) const { __builtin_trap() /* STUB: not implemented */; }

  // visitor should take two Item const*
  template <typename V>
  void visitContiguousItemRanges(V&& visitor) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  static std::size_t& histoAt(
      std::vector<std::size_t>& histo, std::size_t index) {
    if (histo.size() <= index) {
      histo.resize(index + 1);
    }
    return histo.at(index);
  }

 public:
  // Expensive
  F14TableStats computeStats() const {
    F14TableStats stats;

    if constexpr (kIsDebug && kEnableItemIteration) {
      // validate iteration
      std::size_t n = 0;
      ItemIter prev;
      for (auto iter = begin(); iter != end(); iter.advance()) {
        FOLLY_SAFE_DCHECK(n == 0 || iter.pack() < prev.pack(), "");
        ++n;
        prev = iter;
      }
      FOLLY_SAFE_DCHECK(n == size(), "");
    }

    FOLLY_SAFE_DCHECK(
        (Chunk::isEmptyInstance(access::to_address(chunks_))) ==
            (bucket_count() == 0),
        "");

    std::size_t n1 = 0;
    std::size_t n2 = 0;
    auto cc = bucket_count() == 0 ? 0 : chunkCount();
    for (std::size_t ci = 0; ci < cc; ++ci) {
      ChunkPtr chunk = chunkAt(ci);
      FOLLY_SAFE_DCHECK(chunk->eof() == (ci == 0), "");

      auto iter = chunk->occupiedIter();

      std::size_t chunkOccupied = 0;
      for (auto piter = iter; piter.hasNext(); piter.next()) {
        ++chunkOccupied;
      }
      n1 += chunkOccupied;

      histoAt(stats.chunkOccupancyHisto, chunkOccupied)++;
      histoAt(
          stats.chunkOutboundOverflowHisto, chunk->outboundOverflowCount())++;
      histoAt(stats.chunkHostedOverflowHisto, chunk->hostedOverflowCount())++;

      while (iter.hasNext()) {
        auto ii = iter.next();
        ++n2;

        {
          auto& item = chunk->citem(ii);
          auto hp = splitHash(this->computeItemHash(item));
          FOLLY_SAFE_DCHECK(chunk->tag(ii) == hp.second, "");

          std::size_t dist = 1;
          std::size_t index = hp.first;
          std::size_t delta = probeDelta(hp);
          while (moduloByChunkCount(index) != ci) {
            index += delta;
            ++dist;
          }

          histoAt(stats.keyProbeLengthHisto, dist)++;
        }

        // misses could have any tag, so we do the dumb but accurate
        // thing and just try them all
        for (std::size_t ti = 0; ti < 256; ++ti) {
          uint8_t tag = static_cast<uint8_t>(ti == 0 ? 1 : 0);
          HashPair hp{ci, tag};

          std::size_t dist = 1;
          std::size_t index = hp.first;
          std::size_t delta = probeDelta(hp);
          for (std::size_t tries = 0; tries >> chunkShift() == 0 &&
               chunkAt(moduloByChunkCount(index))->outboundOverflowCount() != 0;
               ++tries) {
            index += delta;
            ++dist;
          }

          histoAt(stats.missProbeLengthHisto, dist)++;
        }
      }
    }

    FOLLY_SAFE_DCHECK(n1 == size(), "");
    FOLLY_SAFE_DCHECK(n2 == size(), "");

    stats.policy = pretty_name<Policy>();
    stats.size = size();
    stats.valueSize = sizeof(value_type);
    stats.bucketCount = bucket_count();
    stats.chunkCount = cc;

    stats.totalBytes = sizeof(*this) + getAllocatedMemorySize();
    stats.overheadBytes = stats.totalBytes - size() * sizeof(value_type);

    return stats;
  }
};
} // namespace detail
} // namespace f14

#endif // FOLLY_F14_VECTOR_INTRINSICS_AVAILABLE

namespace f14 {
namespace test {
inline void disableInsertOrderRandomization() { __builtin_trap() /* STUB: not implemented */; }
} // namespace test
} // namespace f14
} // namespace folly
