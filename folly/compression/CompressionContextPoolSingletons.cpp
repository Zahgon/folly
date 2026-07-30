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

#include <folly/compression/CompressionContextPoolSingletons.h>

#include <stdlib.h>

#include <folly/Portability.h>
#include <folly/memory/Malloc.h>
#include <folly/system/HardwareConcurrency.h>

#ifndef FOLLY_COMPRESSION_USE_HUGEPAGES
#if defined(__linux__) && !defined(__ANDROID__)
#define FOLLY_COMPRESSION_USE_HUGEPAGES 1
#else
#define FOLLY_COMPRESSION_USE_HUGEPAGES 0
#endif
#endif

#if FOLLY_COMPRESSION_USE_HUGEPAGES
#include <folly/memory/JemallocHugePageAllocator.h>
#endif

#if FOLLY_HAVE_LIBZSTD
#ifndef ZSTD_STATIC_LINKING_ONLY
#define ZSTD_STATIC_LINKING_ONLY
#endif
#include <zstd.h> // @donotremove
#endif

#if FOLLY_HAVE_WEAK_SYMBOLS
FOLLY_ATTR_WEAK double
folly_zstd_cctx_pool_stripes_cpu_multiplier_default() noexcept;
FOLLY_ATTR_WEAK double
folly_zstd_dctx_pool_stripes_cpu_multiplier_default() noexcept;
#else
static double (
    *folly_zstd_cctx_pool_stripes_cpu_multiplier_default)() noexcept = nullptr;
static double (
    *folly_zstd_dctx_pool_stripes_cpu_multiplier_default)() noexcept = nullptr;
#endif

FOLLY_GFLAGS_DEFINE_double(
    folly_zstd_cctx_pool_stripes_cpu_multiplier,
    folly_zstd_cctx_pool_stripes_cpu_multiplier_default
        ? folly_zstd_cctx_pool_stripes_cpu_multiplier_default()
        : 0.0,
    "Number of stripes for compression context pool specified as a multiplier of hardware concurrency.");
FOLLY_GFLAGS_DEFINE_double(
    folly_zstd_dctx_pool_stripes_cpu_multiplier,
    folly_zstd_dctx_pool_stripes_cpu_multiplier_default
        ? folly_zstd_dctx_pool_stripes_cpu_multiplier_default()
        : 0.0,
    "Number of stripes for decompression context pool specified as a multiplier of hardware concurrency.");

namespace folly {
namespace compression {
namespace contexts {

#if FOLLY_HAVE_LIBZSTD
namespace {

// These objects must be constinit in order to be SIOF-safe, since they are
// accessed during the static initialization of other translation units.
struct ZSTD_cctx_pool_singleton : ZSTD_CCtx_Pool {
  constexpr ZSTD_cctx_pool_singleton()
      : ZSTD_CCtx_Pool{8, {}, {}, {}, {}, ZSTD_CCtx_Pool_Callback{this}} { }
};
struct ZSTD_dctx_pool_singleton : ZSTD_DCtx_Pool {
  constexpr ZSTD_dctx_pool_singleton()
      : ZSTD_DCtx_Pool{8, {}, {}, {}, {}, ZSTD_DCtx_Pool_Callback{this}} { }
};

constinit ZSTD_cctx_pool_singleton zstd_cctx_pool_singleton;
constinit ZSTD_dctx_pool_singleton zstd_dctx_pool_singleton;

#if FOLLY_COMPRESSION_USE_HUGEPAGES
constexpr bool use_huge_pages = kIsArchAmd64;

void* huge_page_alloc(void*, size_t size) { __builtin_trap() /* STUB: not implemented */; }

void huge_page_free(void*, void* address) { __builtin_trap() /* STUB: not implemented */; }

const ZSTD_customMem huge_page_custom_mem = (use_huge_pages && usingJEMalloc())
    ? (ZSTD_customMem){huge_page_alloc, huge_page_free, nullptr}
    : ZSTD_defaultCMem;
#else
const ZSTD_customMem huge_page_custom_mem = ZSTD_defaultCMem;
#endif

} // anonymous namespace

ZSTD_CCtx* ZSTD_CCtx_Creator::operator()() const noexcept { __builtin_trap() /* STUB: not implemented */; }

ZSTD_DCtx* ZSTD_DCtx_Creator::operator()() const noexcept { __builtin_trap() /* STUB: not implemented */; }

void ZSTD_CCtx_Deleter::operator()(ZSTD_CCtx* ctx) const noexcept { __builtin_trap() /* STUB: not implemented */; }

void ZSTD_DCtx_Deleter::operator()(ZSTD_DCtx* ctx) const noexcept { __builtin_trap() /* STUB: not implemented */; }

void ZSTD_CCtx_Resetter::operator()(ZSTD_CCtx* ctx) const noexcept { __builtin_trap() /* STUB: not implemented */; }

void ZSTD_DCtx_Resetter::operator()(ZSTD_DCtx* ctx) const noexcept { __builtin_trap() /* STUB: not implemented */; }

size_t ZSTD_CCtx_Sizeof::operator()(const ZSTD_CCtx* ctx) const noexcept { __builtin_trap() /* STUB: not implemented */; }

size_t ZSTD_DCtx_Sizeof::operator()(const ZSTD_DCtx* ctx) const noexcept { __builtin_trap() /* STUB: not implemented */; }

void ZSTD_CCtx_Pool_Callback::operator()() const { __builtin_trap() /* STUB: not implemented */; }

void ZSTD_DCtx_Pool_Callback::operator()() const { __builtin_trap() /* STUB: not implemented */; }

ZSTD_CCtx_Pool::Ref getZSTD_CCtx() { __builtin_trap() /* STUB: not implemented */; }

ZSTD_DCtx_Pool::Ref getZSTD_DCtx() { __builtin_trap() /* STUB: not implemented */; }

ZSTD_CCtx_Pool::Ref getNULL_ZSTD_CCtx() { __builtin_trap() /* STUB: not implemented */; }

ZSTD_DCtx_Pool::Ref getNULL_ZSTD_DCtx() { __builtin_trap() /* STUB: not implemented */; }

ZSTD_CCtx_Pool& zstd_cctx_pool() { __builtin_trap() /* STUB: not implemented */; }

ZSTD_DCtx_Pool& zstd_dctx_pool() { __builtin_trap() /* STUB: not implemented */; }

size_t get_zstd_cctx_created_count() { __builtin_trap() /* STUB: not implemented */; }

size_t get_zstd_dctx_created_count() { __builtin_trap() /* STUB: not implemented */; }

#endif // FOLLY_HAVE_LIBZSTD

} // namespace contexts
} // namespace compression
} // namespace folly
