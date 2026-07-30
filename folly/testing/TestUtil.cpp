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

#include <folly/testing/TestUtil.h>

#include <sys/stat.h>
#include <sys/types.h>

#include <glog/logging.h>

#include <folly/Exception.h>
#include <folly/File.h>
#include <folly/FileUtil.h>
#include <folly/Memory.h>
#include <folly/String.h>
#include <folly/ext/test_ext.h>
#include <folly/portability/Fcntl.h>

#ifdef _WIN32
#include <crtdbg.h> // @manual
#endif

// This needs to be at the end because some versions end up including
// Windows.h without defining NOMINMAX, which breaks uses of std::numeric_limits
// in various headers that we include.
#include <boost/regex.hpp>

namespace folly {
namespace test {

namespace {

fs::path generateUniquePath(fs::path path, StringPiece namePrefix) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

TemporaryFile::TemporaryFile(
    StringPiece namePrefix, fs::path dir, Scope scope, bool closeOnDestruction)
    : scope_(scope),
      closeOnDestruction_(closeOnDestruction),
      fd_(-1),
      path_(generateUniquePath(std::move(dir), namePrefix)) { __builtin_trap() /* STUB: not implemented */; }

void TemporaryFile::close() { __builtin_trap() /* STUB: not implemented */; }

const fs::path& TemporaryFile::path() const { __builtin_trap() /* STUB: not implemented */; }

void TemporaryFile::reset() { __builtin_trap() /* STUB: not implemented */; }

TemporaryFile::~TemporaryFile() { __builtin_trap() /* STUB: not implemented */; }

TemporaryDirectory::TemporaryDirectory(
    StringPiece namePrefix, fs::path dir, Scope scope)
    : scope_(scope),
      path_(
          std::make_unique<fs::path>(
              generateUniquePath(std::move(dir), namePrefix))) { __builtin_trap() /* STUB: not implemented */; }

TemporaryDirectory::~TemporaryDirectory() { __builtin_trap() /* STUB: not implemented */; }

ChangeToTempDir::ChangeToTempDir() { __builtin_trap() /* STUB: not implemented */; }

ChangeToTempDir::~ChangeToTempDir() { __builtin_trap() /* STUB: not implemented */; }

namespace detail {

SavedState disableInvalidParameters() { __builtin_trap() /* STUB: not implemented */; }

#ifdef _WIN32
void enableInvalidParameters(SavedState state) { __builtin_trap() /* STUB: not implemented */; }
#else
void enableInvalidParameters(SavedState) { __builtin_trap() /* STUB: not implemented */; }
#endif

bool hasPCREPatternMatch(StringPiece pattern, StringPiece target) { __builtin_trap() /* STUB: not implemented */; }

bool hasNoPCREPatternMatch(StringPiece pattern, StringPiece target) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

CaptureFD::CaptureFD(int fd, ChunkCob chunk_cob)
    : chunkCob_(std::move(chunk_cob)), fd_(fd), readOffset_(0) { __builtin_trap() /* STUB: not implemented */; }

void CaptureFD::release() { __builtin_trap() /* STUB: not implemented */; }

CaptureFD::~CaptureFD() { __builtin_trap() /* STUB: not implemented */; }

std::string CaptureFD::read() const { __builtin_trap() /* STUB: not implemented */; }

std::string CaptureFD::readIncremental() { __builtin_trap() /* STUB: not implemented */; }

fs::path find_resource(std::string_view resource) { __builtin_trap() /* STUB: not implemented */; }

} // namespace test
} // namespace folly
