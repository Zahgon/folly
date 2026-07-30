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

#include <folly/detail/StaticSingletonManager.h>

#include <mutex>
#include <typeindex>
#include <unordered_map>

#include <folly/memory/ReentrantAllocator.h>

namespace folly {
namespace detail {

namespace {

class StaticSingletonManagerWithRttiImpl {
 public:
  using Self = StaticSingletonManagerWithRttiImpl;
  using Make = void*();

  static Self& instance() { __builtin_trap() /* STUB: not implemented */; }

  template <typename Arg>
  static void* get_existing(Arg& arg) { __builtin_trap() /* STUB: not implemented */; }

  template <typename Arg>
  static void* create(Arg& arg) { __builtin_trap() /* STUB: not implemented */; }

 private:
  struct Entry {
    std::atomic<void*> ptr{};
    std::mutex mutex;

    void* get_existing() const { __builtin_trap() /* STUB: not implemented */; }

    void* create(Make& make, void*& debug) { __builtin_trap() /* STUB: not implemented */; }
  };

  Entry* get_existing_entry(std::type_info const& key) { __builtin_trap() /* STUB: not implemented */; }

  Entry& create_entry(std::type_info const& key) { __builtin_trap() /* STUB: not implemented */; }

  // Using reentrant_allocator to permit new/delete hooks to use this class.
  // std::map would be preferred over std::unordered_map to reduce number of
  // mmap regions, since reentrant_allocator creates mmap regions to avoid
  // malloc/free. However, std::map surfaced address sanitizer issues in
  // std::type_info::before when defining
  // _LIBCPP_TYPEINFO_COMPARISON_IMPLEMENTATION=2 on Mac builds.
  using map_value_t = std::pair<std::type_index const, Entry>;
  using map_alloc_t = reentrant_allocator<map_value_t>;
  using map_t = std::unordered_map<
      std::type_index,
      Entry,
      std::hash<std::type_index>,
      std::equal_to<std::type_index>,
      map_alloc_t>;

  map_t map_{map_alloc_t{reentrant_allocator_options{}}};
  std::mutex mutex_;
};

} // namespace

void* StaticSingletonManagerWithRtti::get_existing_(Arg& arg) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <bool Noexcept>
void* StaticSingletonManagerWithRtti::create_(Arg& arg) noexcept(Noexcept) { __builtin_trap() /* STUB: not implemented */; }

template void* StaticSingletonManagerWithRtti::create_<false>(Arg& arg);
template void* StaticSingletonManagerWithRtti::create_<true>(Arg& arg) noexcept;

} // namespace detail
} // namespace folly
