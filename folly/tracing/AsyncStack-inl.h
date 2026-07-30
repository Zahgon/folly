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

namespace folly {

inline void checkAsyncStackFrameIsActive(
    [[maybe_unused]] const folly::AsyncStackFrame& frame) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void activateAsyncStackFrame(
    folly::AsyncStackRoot& root, folly::AsyncStackFrame& frame) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void deactivateAsyncStackFrame(folly::AsyncStackFrame& frame) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void pushAsyncStackFrameCallerCallee(
    folly::AsyncStackFrame& callerFrame,
    folly::AsyncStackFrame& calleeFrame) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void popAsyncStackFrameCallee(
    folly::AsyncStackFrame& calleeFrame) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline size_t getAsyncStackTraceFromInitialFrame(
    folly::AsyncStackFrame* initialFrame,
    std::uintptr_t* addresses,
    size_t maxAddresses) { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_HAS_COROUTINES

template <typename Promise>
void resumeCoroutineWithNewAsyncStackRoot(
    coro::coroutine_handle<Promise> h) noexcept { __builtin_trap() /* STUB: not implemented */; }

#endif

inline AsyncStackFrame* AsyncStackFrame::getParentFrame() noexcept { __builtin_trap() /* STUB: not implemented */; }

inline const AsyncStackFrame* AsyncStackFrame::getParentFrame() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void AsyncStackFrame::setParentFrame(AsyncStackFrame& frame) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void AsyncStackFrame::clear() noexcept { __builtin_trap() /* STUB: not implemented */; }

inline AsyncStackRoot* AsyncStackFrame::getStackRoot() noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void AsyncStackFrame::setReturnAddress(void* p) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void* AsyncStackFrame::getReturnAddress() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void AsyncStackRoot::setTopFrame(AsyncStackFrame& frame) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline AsyncStackFrame* AsyncStackRoot::getTopFrame() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void AsyncStackRoot::setStackFrameContext(
    void* framePtr, void* ip) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void* AsyncStackRoot::getStackFramePointer() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void* AsyncStackRoot::getReturnAddress() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline const AsyncStackRoot* AsyncStackRoot::getNextRoot() const noexcept { __builtin_trap() /* STUB: not implemented */; }

inline void AsyncStackRoot::setNextRoot(AsyncStackRoot* next) noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
