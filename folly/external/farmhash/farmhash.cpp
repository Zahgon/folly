// Copyright (c) 2014 Google, Inc.
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
// THE SOFTWARE.
//
// FarmHash, by Geoff Pike

// clang-format off

#include <folly/external/farmhash/farmhash.h>

#include <exception>

// FARMHASH ASSUMPTIONS: Modify as needed, or use -DFARMHASH_ASSUME_SSE42 etc.
// Note that if you use -DFARMHASH_ASSUME_SSE42 you likely need -msse42
// (or its equivalent for your compiler); if you use -DFARMHASH_ASSUME_AESNI
// you likely need -maes (or its equivalent for your compiler).

#ifdef FARMHASH_ASSUME_SSSE3
#undef FARMHASH_ASSUME_SSSE3
#define FARMHASH_ASSUME_SSSE3 1
#endif

#ifdef FARMHASH_ASSUME_SSE41
#undef FARMHASH_ASSUME_SSE41
#define FARMHASH_ASSUME_SSE41 1
#endif

#ifdef FARMHASH_ASSUME_SSE42
#undef FARMHASH_ASSUME_SSE42
#define FARMHASH_ASSUME_SSE42 1
#endif

#ifdef FARMHASH_ASSUME_AESNI
#undef FARMHASH_ASSUME_AESNI
#define FARMHASH_ASSUME_AESNI 1
#endif

#ifdef FARMHASH_ASSUME_AVX
#undef FARMHASH_ASSUME_AVX
#define FARMHASH_ASSUME_AVX 1
#endif

#if !defined(FARMHASH_CAN_USE_CXX11) && defined(LANG_CXX11)
#define FARMHASH_CAN_USE_CXX11 1
#else
#undef FARMHASH_CAN_USE_CXX11
#define FARMHASH_CAN_USE_CXX11 0
#endif

// FARMHASH PORTABILITY LAYER: Runtime error if misconfigured

#ifndef FARMHASH_DIE_IF_MISCONFIGURED
#define FARMHASH_DIE_IF_MISCONFIGURED      \
  do {                                     \
    if (test::returnZeroIfMisconfigured) { \
      return 0;                            \
    } else {                               \
      std::terminate();                    \
    }                                      \
  } while (0)
#endif

// FARMHASH PORTABILITY LAYER: "static inline" or similar

#ifndef STATIC_INLINE
#define STATIC_INLINE static inline
#endif

// FARMHASH PORTABILITY LAYER: LIKELY and UNLIKELY

#if !defined(LIKELY)
#if defined(FARMHASH_NO_BUILTIN_EXPECT) || (defined(FARMHASH_OPTIONAL_BUILTIN_EXPECT) && !defined(HAVE_BUILTIN_EXPECT)) || !defined(__GNUC__)
#define LIKELY(x) (x)
#else
#define LIKELY(x) (__builtin_expect(!!(x), 1))
#endif
#endif

#undef UNLIKELY
#define UNLIKELY(x) !LIKELY(!(x))

// FARMHASH PORTABILITY LAYER: endianness and byteswapping functions

#ifdef WORDS_BIGENDIAN
#undef FARMHASH_BIG_ENDIAN
#define FARMHASH_BIG_ENDIAN 1
#endif

#if defined(FARMHASH_LITTLE_ENDIAN) && defined(FARMHASH_BIG_ENDIAN)
#error
#endif

#if !defined(FARMHASH_LITTLE_ENDIAN) && !defined(FARMHASH_BIG_ENDIAN)
#define FARMHASH_UNKNOWN_ENDIAN 1
#endif

#if !defined(bswap_32) || !defined(bswap_64)
#undef bswap_32
#undef bswap_64

#if defined(HAVE_BUILTIN_BSWAP) || defined(__clang__) ||                \
  (defined(__GNUC__) && ((__GNUC__ == 4 && __GNUC_MINOR__ >= 8) ||      \
                         __GNUC__ >= 5))
// Easy case for bswap: no header file needed.
#define bswap_32(x) __builtin_bswap32(x)
#define bswap_64(x) __builtin_bswap64(x)
#endif

#endif

#if defined(FARMHASH_UNKNOWN_ENDIAN) || !defined(bswap_64)

#ifdef _MSC_VER

#undef bswap_32
#undef bswap_64
#define bswap_32(x) _byteswap_ulong(x)
#define bswap_64(x) _byteswap_uint64(x)

#elif defined(__APPLE__)

// Mac OS X / Darwin features
#include <libkern/OSByteOrder.h>
#undef bswap_32
#undef bswap_64
#define bswap_32(x) OSSwapInt32(x)
#define bswap_64(x) OSSwapInt64(x)

#elif defined(__sun) || defined(sun)

#include <sys/byteorder.h>
#undef bswap_32
#undef bswap_64
#define bswap_32(x) BSWAP_32(x)
#define bswap_64(x) BSWAP_64(x)

#elif defined(__FreeBSD__)

#include <sys/endian.h>
#undef bswap_32
#undef bswap_64
#define bswap_32(x) bswap32(x)
#define bswap_64(x) bswap64(x)

#elif defined(__OpenBSD__)

#include <sys/types.h>
#undef bswap_32
#undef bswap_64
#define bswap_32(x) swap32(x)
#define bswap_64(x) swap64(x)

#elif defined(__NetBSD__)

#include <sys/types.h>
#include <machine/bswap.h>
#if defined(__BSWAP_RENAME) && !defined(__bswap_32)
#undef bswap_32
#undef bswap_64
#define bswap_32(x) bswap32(x)
#define bswap_64(x) bswap64(x)
#endif

#else

#undef bswap_32
#undef bswap_64
#include <byteswap.h>

#endif

#ifdef WORDS_BIGENDIAN
#define FARMHASH_BIG_ENDIAN 1
#endif

#endif

#ifdef FARMHASH_BIG_ENDIAN
#define uint32_in_expected_order(x) (bswap_32(x))
#define uint64_in_expected_order(x) (bswap_64(x))
#else
#define uint32_in_expected_order(x) (x)
#define uint64_in_expected_order(x) (x)
#endif

namespace folly {
namespace external {
namespace farmhash {

namespace test {
bool returnZeroIfMisconfigured = false;
}

STATIC_INLINE uint64_t Fetch64(const char *p) { __builtin_trap() /* STUB: not implemented */; }

STATIC_INLINE uint32_t Fetch32(const char *p) { __builtin_trap() /* STUB: not implemented */; }

STATIC_INLINE uint32_t Bswap32(uint32_t val) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE uint64_t Bswap64(uint64_t val) { __builtin_trap() /* STUB: not implemented */; }

// FARMHASH PORTABILITY LAYER: bitwise rot

STATIC_INLINE uint32_t BasicRotate32(uint32_t val, int shift) { __builtin_trap() /* STUB: not implemented */; }

STATIC_INLINE uint64_t BasicRotate64(uint64_t val, int shift) { __builtin_trap() /* STUB: not implemented */; }

#if defined(_MSC_VER) && defined(FARMHASH_ROTR)

STATIC_INLINE uint32_t Rotate32(uint32_t val, int shift) { __builtin_trap() /* STUB: not implemented */; }

STATIC_INLINE uint64_t Rotate64(uint64_t val, int shift) { __builtin_trap() /* STUB: not implemented */; }

#else

STATIC_INLINE uint32_t Rotate32(uint32_t val, int shift) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE uint64_t Rotate64(uint64_t val, int shift) { __builtin_trap() /* STUB: not implemented */; }

#endif

} // namespace farmhash
} // namespace external
} // namespace folly

// FARMHASH PORTABILITY LAYER: debug mode or max speed?
// One may use -DFARMHASH_DEBUG=1 or -DFARMHASH_DEBUG=0 to force the issue.

#if !defined(FARMHASH_DEBUG) && (!defined(NDEBUG) || defined(_DEBUG))
#define FARMHASH_DEBUG 1
#endif

#undef debug_mode
#if FARMHASH_DEBUG
#define debug_mode 1
#else
#define debug_mode 0
#endif

// PLATFORM-SPECIFIC FUNCTIONS AND MACROS

#undef x86_64
#if defined (__x86_64) || defined (__x86_64__)
#define x86_64 1
#else
#define x86_64 0
#endif

#undef x86
#if defined(__i386__) || defined(__i386) || defined(__X86__)
#define x86 1
#else
#define x86 x86_64
#endif

#if !defined(is_64bit)
#define is_64bit (x86_64 || (sizeof(void*) == 8))
#endif

#undef can_use_ssse3
#if defined(__SSSE3__) || defined(FARMHASH_ASSUME_SSSE3)

#include <immintrin.h>
#define can_use_ssse3 1
// Now we can use _mm_hsub_epi16 and so on.

#else
#define can_use_ssse3 0
#endif

#undef can_use_sse41
#if defined(__SSE4_1__) || defined(FARMHASH_ASSUME_SSE41)

#include <immintrin.h>
#define can_use_sse41 1
// Now we can use _mm_insert_epi64 and so on.

#else
#define can_use_sse41 0
#endif

#undef can_use_sse42
#if defined(__SSE4_2__) || defined(FARMHASH_ASSUME_SSE42)

#include <nmmintrin.h>
#define can_use_sse42 1
// Now we can use _mm_crc32_u{32,16,8}.  And on 64-bit platforms, _mm_crc32_u64.

#else
#define can_use_sse42 0
#endif

#undef can_use_aesni
#if defined(__AES__) || defined(FARMHASH_ASSUME_AESNI)

#include <wmmintrin.h>
#define can_use_aesni 1
// Now we can use _mm_aesimc_si128 and so on.

#else
#define can_use_aesni 0
#endif

#undef can_use_avx
#if defined(__AVX__) || defined(FARMHASH_ASSUME_AVX)

#include <immintrin.h>
#define can_use_avx 1

#else
#define can_use_avx 0
#endif

#if can_use_sse42 || (can_use_sse41 && x86_64)
STATIC_INLINE __m128i Fetch128(const char* s) { __builtin_trap() /* STUB: not implemented */; }
#endif
// Building blocks for hash functions

// std::swap() was in <algorithm> but is in <utility> from C++11 on.
#if !FARMHASH_CAN_USE_CXX11
#include <algorithm>
#endif

#undef PERMUTE3
#define PERMUTE3(a, b, c) do { std::swap(a, b); std::swap(a, c); } while (0)

namespace folly {
namespace external {
namespace farmhash {

// Some primes between 2^63 and 2^64 for various uses.
static const uint64_t k0 = 0xc3a5c85c97cb3127ULL;
static const uint64_t k1 = 0xb492b66fbe98f273ULL;
static const uint64_t k2 = 0x9ae16a3b2f90404fULL;

// Magic numbers for 32-bit hashing.  Copied from Murmur3.
static const uint32_t c1 = 0xcc9e2d51;
static const uint32_t c2 = 0x1b873593;

// A 32-bit to 32-bit integer hash copied from Murmur3.
STATIC_INLINE uint32_t fmix(uint32_t h)
{ __builtin_trap() /* STUB: not implemented */; }

STATIC_INLINE uint32_t Mur(uint32_t a, uint32_t h) { __builtin_trap() /* STUB: not implemented */; }

template <typename T> STATIC_INLINE T DebugTweak(T x) { __builtin_trap() /* STUB: not implemented */; }

template <> uint128_t DebugTweak(uint128_t x) { __builtin_trap() /* STUB: not implemented */; }

using namespace std;

namespace farmhashna {
#undef Fetch
#define Fetch Fetch64

#undef Rotate
#define Rotate Rotate64

#undef Bswap
#define Bswap Bswap64

STATIC_INLINE uint64_t ShiftMix(uint64_t val) { __builtin_trap() /* STUB: not implemented */; }

STATIC_INLINE uint64_t HashLen16(uint64_t u, uint64_t v) { __builtin_trap() /* STUB: not implemented */; }

STATIC_INLINE uint64_t HashLen16(uint64_t u, uint64_t v, uint64_t mul) { __builtin_trap() /* STUB: not implemented */; }

STATIC_INLINE uint64_t HashLen0to16(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

// This probably works well for 16-byte strings as well, but it may be overkill
// in that case.
STATIC_INLINE uint64_t HashLen17to32(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

// Return a 16-byte hash for 48 bytes.  Quick and dirty.
// Callers do best to use "random-looking" values for a and b.
STATIC_INLINE pair<uint64_t, uint64_t> WeakHashLen32WithSeeds(
    uint64_t w, uint64_t x, uint64_t y, uint64_t z, uint64_t a, uint64_t b) { __builtin_trap() /* STUB: not implemented */; }

// Return a 16-byte hash for s[0] ... s[31], a, and b.  Quick and dirty.
STATIC_INLINE pair<uint64_t, uint64_t> WeakHashLen32WithSeeds(
    const char* s, uint64_t a, uint64_t b) { __builtin_trap() /* STUB: not implemented */; }

// Return an 8-byte hash for 33 to 64 bytes.
STATIC_INLINE uint64_t HashLen33to64(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

uint64_t Hash64(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

uint64_t Hash64WithSeeds(const char *s, size_t len, uint64_t seed0, uint64_t seed1);

uint64_t Hash64WithSeed(const char *s, size_t len, uint64_t seed) { __builtin_trap() /* STUB: not implemented */; }

uint64_t Hash64WithSeeds(const char *s, size_t len, uint64_t seed0, uint64_t seed1) { __builtin_trap() /* STUB: not implemented */; }
}  // namespace farmhashna
namespace farmhashuo {
#undef Fetch
#define Fetch Fetch64

#undef Rotate
#define Rotate Rotate64

STATIC_INLINE uint64_t H(uint64_t x, uint64_t y, uint64_t mul, int r) { __builtin_trap() /* STUB: not implemented */; }

uint64_t Hash64WithSeeds(const char *s, size_t len,
                         uint64_t seed0, uint64_t seed1) { __builtin_trap() /* STUB: not implemented */; }

uint64_t Hash64WithSeed(const char *s, size_t len, uint64_t seed) { __builtin_trap() /* STUB: not implemented */; }

uint64_t Hash64(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }
}  // namespace farmhashuo
namespace farmhashxo {
#undef Fetch
#define Fetch Fetch64

#undef Rotate
#define Rotate Rotate64

STATIC_INLINE uint64_t H32(const char *s, size_t len, uint64_t mul,
                           uint64_t seed0 = 0, uint64_t seed1 = 0) {
  uint64_t a = Fetch(s) * k1;
  uint64_t b = Fetch(s + 8);
  uint64_t c = Fetch(s + len - 8) * mul;
  uint64_t d = Fetch(s + len - 16) * k2;
  uint64_t u = Rotate(a + b, 43) + Rotate(c, 30) + d + seed0;
  uint64_t v = a + Rotate(b + k2, 18) + c + seed1;
  a = farmhashna::ShiftMix((u ^ v) * mul);
  b = farmhashna::ShiftMix((v ^ a) * mul);
  return b;
}

// Return an 8-byte hash for 33 to 64 bytes.
STATIC_INLINE uint64_t HashLen33to64(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

// Return an 8-byte hash for 65 to 96 bytes.
STATIC_INLINE uint64_t HashLen65to96(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

uint64_t Hash64(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

uint64_t Hash64WithSeeds(const char *s, size_t len, uint64_t seed0, uint64_t seed1) { __builtin_trap() /* STUB: not implemented */; }

uint64_t Hash64WithSeed(const char *s, size_t len, uint64_t seed) { __builtin_trap() /* STUB: not implemented */; }
}  // namespace farmhashxo
namespace farmhashte {
#if !can_use_sse41 || !x86_64

uint64_t Hash64(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

uint64_t Hash64WithSeed(const char *s, size_t len, uint64_t seed) { __builtin_trap() /* STUB: not implemented */; }

uint64_t Hash64WithSeeds(const char *s, size_t len,
                         uint64_t seed0, uint64_t seed1) { __builtin_trap() /* STUB: not implemented */; }

#else

#undef Fetch
#define Fetch Fetch64

#undef Rotate
#define Rotate Rotate64

#undef Bswap
#define Bswap Bswap64

// Helpers for data-parallel operations (1x 128 bits or 2x 64 or 4x 32).
STATIC_INLINE __m128i Add(__m128i x, __m128i y) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE __m128i Xor(__m128i x, __m128i y) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE __m128i Mul(__m128i x, __m128i y) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE __m128i Shuf(__m128i x, __m128i y) { __builtin_trap() /* STUB: not implemented */; }

// Requires n >= 256.  Requires SSE4.1. Should be slightly faster if the
// compiler uses AVX instructions (e.g., use the -mavx flag with GCC).
STATIC_INLINE uint64_t Hash64Long(const char* s, size_t n,
                                  uint64_t seed0, uint64_t seed1) { __builtin_trap() /* STUB: not implemented */; }

uint64_t Hash64(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

uint64_t Hash64WithSeed(const char *s, size_t len, uint64_t seed) { __builtin_trap() /* STUB: not implemented */; }

uint64_t Hash64WithSeeds(const char *s, size_t len, uint64_t seed0, uint64_t seed1) { __builtin_trap() /* STUB: not implemented */; }

#endif
}  // namespace farmhashte
namespace farmhashnt {
#if !can_use_sse41 || !x86_64

uint32_t Hash32(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

uint32_t Hash32WithSeed(const char *s, size_t len, uint32_t seed) { __builtin_trap() /* STUB: not implemented */; }

#else

uint32_t Hash32(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

uint32_t Hash32WithSeed(const char *s, size_t len, uint32_t seed) { __builtin_trap() /* STUB: not implemented */; }

#endif
}  // namespace farmhashnt
namespace farmhashmk {
#undef Fetch
#define Fetch Fetch32

#undef Rotate
#define Rotate Rotate32

#undef Bswap
#define Bswap Bswap32

STATIC_INLINE uint32_t Hash32Len13to24(const char *s, size_t len, uint32_t seed = 0) { __builtin_trap() /* STUB: not implemented */; }

STATIC_INLINE uint32_t Hash32Len0to4(const char *s, size_t len, uint32_t seed = 0) { __builtin_trap() /* STUB: not implemented */; }

STATIC_INLINE uint32_t Hash32Len5to12(const char *s, size_t len, uint32_t seed = 0) { __builtin_trap() /* STUB: not implemented */; }

uint32_t Hash32(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

uint32_t Hash32WithSeed(const char *s, size_t len, uint32_t seed) { __builtin_trap() /* STUB: not implemented */; }
}  // namespace farmhashmk
namespace farmhashsu {
#if !can_use_sse42 || !can_use_aesni

uint32_t Hash32(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

uint32_t Hash32WithSeed(const char *s, size_t len, uint32_t seed) { __builtin_trap() /* STUB: not implemented */; }

#else

#undef Fetch
#define Fetch Fetch32

#undef Rotate
#define Rotate Rotate32

#undef Bswap
#define Bswap Bswap32

// Helpers for data-parallel operations (4x 32-bits).
STATIC_INLINE __m128i Add(__m128i x, __m128i y) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE __m128i Xor(__m128i x, __m128i y) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE __m128i Or(__m128i x, __m128i y) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE __m128i Mul(__m128i x, __m128i y) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE __m128i Mul5(__m128i x) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE __m128i RotateLeft(__m128i x, int c) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE __m128i Rol17(__m128i x) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE __m128i Rol19(__m128i x) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE __m128i Shuffle0321(__m128i x) { __builtin_trap() /* STUB: not implemented */; }

uint32_t Hash32(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

#undef Chunk
#undef Murk
#undef Mulc2
#undef Mulc1

uint32_t Hash32WithSeed(const char *s, size_t len, uint32_t seed) { __builtin_trap() /* STUB: not implemented */; }

#endif
}  // namespace farmhashsu
namespace farmhashsa {
#if !can_use_sse42

uint32_t Hash32(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

uint32_t Hash32WithSeed(const char *s, size_t len, uint32_t seed) { __builtin_trap() /* STUB: not implemented */; }

#else

#undef Fetch
#define Fetch Fetch32

#undef Rotate
#define Rotate Rotate32

#undef Bswap
#define Bswap Bswap32

// Helpers for data-parallel operations (4x 32-bits).
STATIC_INLINE __m128i Add(__m128i x, __m128i y) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE __m128i Xor(__m128i x, __m128i y) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE __m128i Or(__m128i x, __m128i y) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE __m128i Mul(__m128i x, __m128i y) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE __m128i Mul5(__m128i x) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE __m128i Rotate(__m128i x, int c) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE __m128i Rot17(__m128i x) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE __m128i Rot19(__m128i x) { __builtin_trap() /* STUB: not implemented */; }
STATIC_INLINE __m128i Shuffle0321(__m128i x) { __builtin_trap() /* STUB: not implemented */; }

uint32_t Hash32(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

#undef Chunk
#undef Murk
#undef Mulc2
#undef Mulc1

uint32_t Hash32WithSeed(const char *s, size_t len, uint32_t seed) { __builtin_trap() /* STUB: not implemented */; }

#endif
}  // namespace farmhashsa
namespace farmhashcc {
// This file provides a 32-bit hash equivalent to CityHash32 (v1.1.1)
// and a 128-bit hash equivalent to CityHash128 (v1.1.1).  It also provides
// a seeded 32-bit hash function similar to CityHash32.

#undef Fetch
#define Fetch Fetch32

#undef Rotate
#define Rotate Rotate32

#undef Bswap
#define Bswap Bswap32

STATIC_INLINE uint32_t Hash32Len13to24(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

STATIC_INLINE uint32_t Hash32Len0to4(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

STATIC_INLINE uint32_t Hash32Len5to12(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

uint32_t Hash32(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

uint32_t Hash32WithSeed(const char *s, size_t len, uint32_t seed) { __builtin_trap() /* STUB: not implemented */; }

#undef Fetch
#define Fetch Fetch64

#undef Rotate
#define Rotate Rotate64

#undef Bswap
#define Bswap Bswap64

STATIC_INLINE uint64_t ShiftMix(uint64_t val) { __builtin_trap() /* STUB: not implemented */; }

STATIC_INLINE uint64_t HashLen16(uint64_t u, uint64_t v) { __builtin_trap() /* STUB: not implemented */; }

STATIC_INLINE uint64_t HashLen16(uint64_t u, uint64_t v, uint64_t mul) { __builtin_trap() /* STUB: not implemented */; }

STATIC_INLINE uint64_t HashLen0to16(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

// Return a 16-byte hash for 48 bytes.  Quick and dirty.
// Callers do best to use "random-looking" values for a and b.
STATIC_INLINE pair<uint64_t, uint64_t> WeakHashLen32WithSeeds(
    uint64_t w, uint64_t x, uint64_t y, uint64_t z, uint64_t a, uint64_t b) { __builtin_trap() /* STUB: not implemented */; }

// Return a 16-byte hash for s[0] ... s[31], a, and b.  Quick and dirty.
STATIC_INLINE pair<uint64_t, uint64_t> WeakHashLen32WithSeeds(
    const char* s, uint64_t a, uint64_t b) { __builtin_trap() /* STUB: not implemented */; }



// A subroutine for CityHash128().  Returns a decent 128-bit hash for strings
// of any length representable in signed long.  Based on City and Murmur.
STATIC_INLINE uint128_t CityMurmur(const char *s, size_t len, uint128_t seed) { __builtin_trap() /* STUB: not implemented */; }

uint128_t CityHash128WithSeed(const char *s, size_t len, uint128_t seed) { __builtin_trap() /* STUB: not implemented */; }

STATIC_INLINE uint128_t CityHash128(const char *s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

uint128_t Fingerprint128(const char* s, size_t len) { __builtin_trap() /* STUB: not implemented */; }
}  // namespace farmhashcc

// BASIC STRING HASHING

// Hash function for a byte array.  See also Hash(), below.
// May change from time to time, may differ on different platforms, may differ
// depending on NDEBUG.
uint32_t Hash32(const char* s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

// Hash function for a byte array.  For convenience, a 32-bit seed is also
// hashed into the result.
// May change from time to time, may differ on different platforms, may differ
// depending on NDEBUG.
uint32_t Hash32WithSeed(const char* s, size_t len, uint32_t seed) { __builtin_trap() /* STUB: not implemented */; }

// Hash function for a byte array.  For convenience, a 64-bit seed is also
// hashed into the result.  See also Hash(), below.
// May change from time to time, may differ on different platforms, may differ
// depending on NDEBUG.
uint64_t Hash64(const char* s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

// Hash function for a byte array.
// May change from time to time, may differ on different platforms, may differ
// depending on NDEBUG.
size_t Hash(const char* s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

// Hash function for a byte array.  For convenience, a 64-bit seed is also
// hashed into the result.
// May change from time to time, may differ on different platforms, may differ
// depending on NDEBUG.
uint64_t Hash64WithSeed(const char* s, size_t len, uint64_t seed) { __builtin_trap() /* STUB: not implemented */; }

// Hash function for a byte array.  For convenience, two seeds are also
// hashed into the result.
// May change from time to time, may differ on different platforms, may differ
// depending on NDEBUG.
uint64_t Hash64WithSeeds(const char* s, size_t len, uint64_t seed0, uint64_t seed1) { __builtin_trap() /* STUB: not implemented */; }

// Hash function for a byte array.
// May change from time to time, may differ on different platforms, may differ
// depending on NDEBUG.
uint128_t Hash128(const char* s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

// Hash function for a byte array.  For convenience, a 128-bit seed is also
// hashed into the result.
// May change from time to time, may differ on different platforms, may differ
// depending on NDEBUG.
uint128_t Hash128WithSeed(const char* s, size_t len, uint128_t seed) { __builtin_trap() /* STUB: not implemented */; }

// BASIC NON-STRING HASHING

// FINGERPRINTING (i.e., good, portable, forever-fixed hash functions)

// Fingerprint function for a byte array.  Most useful in 32-bit binaries.
uint32_t Fingerprint32(const char* s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

// Fingerprint function for a byte array.
uint64_t Fingerprint64(const char* s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

// Fingerprint function for a byte array.
uint128_t Fingerprint128(const char* s, size_t len) { __builtin_trap() /* STUB: not implemented */; }

// Older and still available but perhaps not as fast as the above:
//   farmhashns::Hash32{,WithSeed}()

} // namespace farmhash
} // namespace external
} // namespace folly
