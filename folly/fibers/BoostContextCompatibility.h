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

#include <boost/context/detail/fcontext.hpp>
#include <glog/logging.h>

/**
 * Wrappers for different versions of boost::context library
 * API reference for different versions
 * Boost 1.61:
 * https://github.com/boostorg/context/blob/boost-1.61.0/include/boost/context/detail/fcontext.hpp
 */

#include <folly/Function.h>

#if defined(__clang__)
#define FOLLY_DETAIL_DISABLE_TAIL_CALLS __attribute__((disable_tail_calls))
#define FOLLY_DETAIL_TAIL_CALLS_CAN_BE_DISABLED 1
#elif defined(__GNUC__)
#define FOLLY_DETAIL_DISABLE_TAIL_CALLS \
  __attribute__((optimize("no-optimize-sibling-calls")))
#define FOLLY_DETAIL_TAIL_CALLS_CAN_BE_DISABLED 1
#else
#define FOLLY_DETAIL_DISABLE_TAIL_CALLS
#define FOLLY_DETAIL_TAIL_CALLS_CAN_BE_DISABLED 0
#endif

namespace folly {
namespace fibers {

class FiberImpl {
  using FiberContext = boost::context::detail::fcontext_t;

  using MainContext = boost::context::detail::fcontext_t;

 public:
  FiberImpl(
      folly::Function<void()> func, unsigned char* stackLimit, size_t stackSize)
      : func_(std::move(func)) { __builtin_trap() /* STUB: not implemented */; }

  void activate() { __builtin_trap() /* STUB: not implemented */; }

  void deactivate() { __builtin_trap() /* STUB: not implemented */; }

  void* getStackPointer() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  static FOLLY_NOINLINE FOLLY_DETAIL_DISABLE_TAIL_CALLS void fiberFunc(
      boost::context::detail::transfer_t transfer) { __builtin_trap() /* STUB: not implemented */; }

  void fixStackUnwinding() { __builtin_trap() /* STUB: not implemented */; }

  void* entryFrameBase_;
  folly::Function<void()> func_;
  FiberContext fiberContext_;
  MainContext mainContext_;
};
} // namespace fibers
} // namespace folly

#undef FOLLY_DETAIL_TAIL_CALLS_CAN_BE_DISABLED
#undef FOLLY_DETAIL_DISABLE_TAIL_CALLS
