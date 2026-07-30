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

#include <folly/debugging/exception_tracer/StackTrace.h>

#include <cassert>
#include <cstdlib>
#include <new>

#include <folly/debugging/symbolizer/StackTrace.h>

namespace folly {
namespace exception_tracer {

class StackTraceStack::Node : public StackTrace {
 public:
  static Node* allocate();
  void deallocate();

  Node* next;

 private:
  Node() : next(nullptr) { __builtin_trap() /* STUB: not implemented */; }
  ~Node() = default;
};

auto StackTraceStack::Node::allocate() -> Node* { __builtin_trap() /* STUB: not implemented */; }

void StackTraceStack::Node::deallocate() { __builtin_trap() /* STUB: not implemented */; }

bool StackTraceStack::pushCurrent() { __builtin_trap() /* STUB: not implemented */; }

bool StackTraceStack::pop() { __builtin_trap() /* STUB: not implemented */; }

bool StackTraceStack::moveTopFrom(StackTraceStack& other) { __builtin_trap() /* STUB: not implemented */; }

void StackTraceStack::clear() { __builtin_trap() /* STUB: not implemented */; }

StackTrace* StackTraceStack::top() { __builtin_trap() /* STUB: not implemented */; }

const StackTrace* StackTraceStack::top() const { __builtin_trap() /* STUB: not implemented */; }

StackTrace* StackTraceStack::next(StackTrace* p) { __builtin_trap() /* STUB: not implemented */; }

const StackTrace* StackTraceStack::next(const StackTrace* p) const { __builtin_trap() /* STUB: not implemented */; }
} // namespace exception_tracer
} // namespace folly
