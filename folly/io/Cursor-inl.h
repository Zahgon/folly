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
namespace io {

/*
 * Helper classes for use with CursorBase::readWhile()
 */
class CursorStringAppender {
 public:
  void append(ByteRange bytes) { __builtin_trap() /* STUB: not implemented */; }
  std::string extractString() { __builtin_trap() /* STUB: not implemented */; }

 private:
  std::string str_;
};

class CursorNoopAppender {
 public:
  void append(ByteRange) { __builtin_trap() /* STUB: not implemented */; }
};

template <class Derived, class BufType>
std::string CursorBase<Derived, BufType>::readTerminatedString(
    char termChar, size_t maxLength) { __builtin_trap() /* STUB: not implemented */; }

template <class Derived, class BufType>
template <typename Predicate>
std::string CursorBase<Derived, BufType>::readWhile(
    const Predicate& predicate) { __builtin_trap() /* STUB: not implemented */; }

template <class Derived, class BufType>
template <typename Predicate, typename Output>
void CursorBase<Derived, BufType>::readWhile(
    const Predicate& predicate, Output& out) { __builtin_trap() /* STUB: not implemented */; }

template <class Derived, class BufType>
template <typename Predicate>
void CursorBase<Derived, BufType>::skipWhile(const Predicate& predicate) { __builtin_trap() /* STUB: not implemented */; }

} // namespace io
} // namespace folly
