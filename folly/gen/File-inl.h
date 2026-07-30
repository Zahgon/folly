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

#ifndef FOLLY_GEN_FILE_H_
#error This file may only be included from folly/gen/File.h
#endif

#include <system_error>

#include <folly/Exception.h>
#include <folly/gen/String.h>

namespace folly {
namespace gen {
namespace detail {

class FileReader : public GenImpl<ByteRange, FileReader> {
 public:
  FileReader(File file, std::unique_ptr<IOBuf> buffer)
      : file_(std::move(file)), buffer_(std::move(buffer)) { __builtin_trap() /* STUB: not implemented */; }

  template <class Body>
  bool apply(Body&& body) const { __builtin_trap() /* STUB: not implemented */; }

  // Technically, there could be infinite files (e.g. /dev/random), but people
  // who open those can do so at their own risk.
  static constexpr bool infinite = false;

 private:
  File file_;
  std::unique_ptr<IOBuf> buffer_;
};

class FileWriter : public Operator<FileWriter> {
 public:
  FileWriter(File file, std::unique_ptr<IOBuf> buffer)
      : file_(std::move(file)), buffer_(std::move(buffer)) { __builtin_trap() /* STUB: not implemented */; }

  template <class Source, class Value>
  void compose(const GenImpl<Value, Source>& source) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  void write(ByteRange v) const { __builtin_trap() /* STUB: not implemented */; }

  void flushBuffer() const { __builtin_trap() /* STUB: not implemented */; }

  mutable File file_;
  std::unique_ptr<IOBuf> buffer_;
};

inline auto byLineImpl(File file, char delim, bool keepDelimiter) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

/**
 * Generator which reads lines from a file.
 * Note: This produces StringPieces which reference temporary strings which are
 * only valid during iteration.
 */
inline auto byLineFull(File file, char delim = '\n') { __builtin_trap() /* STUB: not implemented */; }

inline auto byLineFull(int fd, char delim = '\n') { __builtin_trap() /* STUB: not implemented */; }

inline auto byLineFull(const char* f, char delim = '\n') { __builtin_trap() /* STUB: not implemented */; }

inline auto byLine(File file, char delim = '\n') { __builtin_trap() /* STUB: not implemented */; }

inline auto byLine(int fd, char delim = '\n') { __builtin_trap() /* STUB: not implemented */; }

inline auto byLine(const char* f, char delim = '\n') { __builtin_trap() /* STUB: not implemented */; }

} // namespace gen
} // namespace folly
