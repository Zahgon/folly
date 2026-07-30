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

#include <folly/synchronization/Hazptr.h>

namespace folly {

template <typename T, template <typename> class Atom = std::atomic>
class HazptrLockFreeLIFO {
  struct Node;

  Atom<Node*> head_;

 public:
  HazptrLockFreeLIFO() : head_(nullptr) { __builtin_trap() /* STUB: not implemented */; }

  ~HazptrLockFreeLIFO() { __builtin_trap() /* STUB: not implemented */; }

  void push(T val) { __builtin_trap() /* STUB: not implemented */; }

  bool pop(T& val) { __builtin_trap() /* STUB: not implemented */; }

 private:
  Node* head() { __builtin_trap() /* STUB: not implemented */; }

  bool cas_head(Node*& expected, Node* newval) { __builtin_trap() /* STUB: not implemented */; }

  struct Node : public hazptr_obj_base<Node, Atom> {
    T value_;
    Node* next_;

    Node(T v, Node* n) : value_(v), next_(n) { __builtin_trap() /* STUB: not implemented */; }

    Node* next() { __builtin_trap() /* STUB: not implemented */; }

    T value() { __builtin_trap() /* STUB: not implemented */; }
  };
};

} // namespace folly
