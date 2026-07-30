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

#include <folly/memory/IoUringArena.h>

#include <folly/CPortability.h>
#include <folly/Conv.h>
#include <folly/lang/Align.h>
#include <folly/memory/Malloc.h>
#include <folly/portability/String.h>
#include <folly/portability/SysMman.h>
#include <folly/portability/Unistd.h>

#include <glog/logging.h>

#if defined(FOLLY_USE_JEMALLOC) && !defined(FOLLY_SANITIZE)
#define FOLLY_IO_URING_ARENA_SUPPORTED 1
#else
#define FOLLY_IO_URING_ARENA_SUPPORTED 0
#endif // defined(FOLLY_USE_JEMALLOC) && !FOLLY_SANITIZE

#if !FOLLY_IO_URING_ARENA_SUPPORTED
#undef MALLOCX_ARENA
#undef MALLOCX_TCACHE_NONE
#define MALLOCX_ARENA(x) 0
#define MALLOCX_TCACHE_NONE 0

#if !defined(JEMALLOC_VERSION_MAJOR) || (JEMALLOC_VERSION_MAJOR < 5)
using extent_hooks_t = struct extent_hooks_s;
using extent_alloc_t =
    void*(extent_hooks_t*, void*, size_t, size_t, bool*, bool*, unsigned int);
struct extent_hooks_s {
  extent_alloc_t* alloc;
};
#endif // JEMALLOC_VERSION_MAJOR

#endif // !FOLLY_IO_URING_ARENA_SUPPORTED

namespace folly {
namespace {

void printError(int err, const char* msg) { __builtin_trap() /* STUB: not implemented */; }

class Arena {
 public:
  int init(size_t size);

  void* reserve(size_t size, size_t alignment);

  bool addressInArena(void* address) { __builtin_trap() /* STUB: not implemented */; }

  void* base() { __builtin_trap() /* STUB: not implemented */; }

  size_t regionSize() { __builtin_trap() /* STUB: not implemented */; }

  size_t freeSpace() { __builtin_trap() /* STUB: not implemented */; }

  unsigned arenaIndex() { __builtin_trap() /* STUB: not implemented */; }

 private:
  static void* allocHook(
      extent_hooks_t* extent,
      void* new_addr,
      size_t size,
      size_t alignment,
      bool* zero,
      bool* commit,
      unsigned arena_ind);

  uintptr_t start_{0};
  uintptr_t end_{0};
  uintptr_t freePtr_{0};
  extent_alloc_t* originalAlloc_{nullptr};
  extent_hooks_t extentHooks_{};
  unsigned arenaIndex_{0};
};

Arena arena;

int Arena::init(size_t size) { __builtin_trap() /* STUB: not implemented */; }

void* Arena::reserve(size_t size, size_t alignment) { __builtin_trap() /* STUB: not implemented */; }

void* Arena::allocHook(
    extent_hooks_t* extent,
    void* new_addr,
    size_t size,
    size_t alignment,
    bool* zero,
    bool* commit,
    unsigned arena_ind) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

int IoUringArena::flags_{0};

bool IoUringArena::init(size_t size) { __builtin_trap() /* STUB: not implemented */; }

void* IoUringArena::allocate(size_t size) { __builtin_trap() /* STUB: not implemented */; }

void* IoUringArena::reallocate(void* p, size_t size) { __builtin_trap() /* STUB: not implemented */; }

void IoUringArena::deallocate(void* p, size_t) { __builtin_trap() /* STUB: not implemented */; }

bool IoUringArena::initialized() { __builtin_trap() /* STUB: not implemented */; }

bool IoUringArena::addressInArena(void* address) { __builtin_trap() /* STUB: not implemented */; }

void* IoUringArena::base() { __builtin_trap() /* STUB: not implemented */; }

size_t IoUringArena::regionSize() { __builtin_trap() /* STUB: not implemented */; }

size_t IoUringArena::freeSpace() { __builtin_trap() /* STUB: not implemented */; }

unsigned IoUringArena::arenaIndex() { __builtin_trap() /* STUB: not implemented */; }

int IoUringArena::flags() { __builtin_trap() /* STUB: not implemented */; }

bool IoUringArena::ioUringArenaSupported() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
