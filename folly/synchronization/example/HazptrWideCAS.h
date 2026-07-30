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

#include <string>

#include <folly/synchronization/Hazptr.h>

namespace folly {

/** Wide CAS.
 */
template <typename T, template <typename> class Atom = std::atomic>
class HazptrWideCAS {
  struct Node : public hazptr_obj_base<Node, Atom> {
    T val_;
    explicit Node(T v = {}) : val_(v) { __builtin_trap() /* STUB: not implemented */; }
  };

  Atom<Node*> node_;

 public:
  HazptrWideCAS() : node_(new Node()) { __builtin_trap() /* STUB: not implemented */; }

  ~HazptrWideCAS() { __builtin_trap() /* STUB: not implemented */; }

  bool cas(T& u, T& v) { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace folly
