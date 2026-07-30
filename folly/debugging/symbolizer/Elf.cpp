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

#include <folly/debugging/symbolizer/Elf.h>

#include <fcntl.h>
#include <sys/stat.h>
#include <algorithm>
#include <cstring>

#include <glog/logging.h>

#include <folly/Conv.h>
#include <folly/Exception.h>
#include <folly/ScopeGuard.h>
#include <folly/lang/CString.h>
#include <folly/portability/Config.h>
#include <folly/portability/SysMman.h>
#include <folly/portability/Unistd.h>

#if FOLLY_HAVE_ELF

#ifndef STT_GNU_IFUNC
#define STT_GNU_IFUNC 10
#endif

#if defined(__ELF_NATIVE_CLASS)
#define FOLLY_ELF_NATIVE_CLASS __ELF_NATIVE_CLASS
#elif defined(__FreeBSD__)
#if defined(__LP64__)
#define FOLLY_ELF_NATIVE_CLASS 64
#else
#define FOLLY_ELF_NATIVE_CLASS 32
#endif
#elif defined(__ANDROID__)
#define FOLLY_ELF_NATIVE_CLASS __WORDSIZE
#endif // __ELF_NATIVE_CLASS

namespace folly {
namespace symbolizer {

ElfFile::ElfFile() noexcept
    : fd_(-1),
      file_(static_cast<char*>(MAP_FAILED)),
      length_(0),
      fileId_(),
      baseAddress_(0) { __builtin_trap() /* STUB: not implemented */; }

ElfFile::ElfFile(const char* name, Options const& options)
    : fd_(-1),
      file_(static_cast<char*>(MAP_FAILED)),
      length_(0),
      fileId_(),
      baseAddress_(0) { __builtin_trap() /* STUB: not implemented */; }

void ElfFile::open(const char* name, Options const& options) { __builtin_trap() /* STUB: not implemented */; }

ElfFile::OpenResult ElfFile::openNoThrow(
    const char* name, Options const& options) noexcept { __builtin_trap() /* STUB: not implemented */; }

ElfFile::OpenResult ElfFile::openAndFollow(
    const char* name, Options const& options) noexcept { __builtin_trap() /* STUB: not implemented */; }

ElfFile::~ElfFile() { __builtin_trap() /* STUB: not implemented */; }

ElfFile::ElfFile(ElfFile&& other) noexcept
    : fd_(other.fd_),
      file_(other.file_),
      length_(other.length_),
      fileId_(other.fileId_),
      baseAddress_(other.baseAddress_) { __builtin_trap() /* STUB: not implemented */; }

ElfFile& ElfFile::operator=(ElfFile&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

void ElfFile::reset() noexcept { __builtin_trap() /* STUB: not implemented */; }

ElfFile::OpenResult ElfFile::init() noexcept { __builtin_trap() /* STUB: not implemented */; }

size_t ElfFile::getNumSections() const noexcept { __builtin_trap() /* STUB: not implemented */; }

size_t ElfFile::getSectionHeaderStrIndex() const noexcept { __builtin_trap() /* STUB: not implemented */; }

const ElfShdr* ElfFile::getSectionByIndex(size_t idx) const noexcept { __builtin_trap() /* STUB: not implemented */; }

folly::StringPiece ElfFile::getSectionBody(
    const ElfShdr& section) const noexcept { __builtin_trap() /* STUB: not implemented */; }

folly::StringPiece ElfFile::getSegmentBody(
    const ElfPhdr& segment) const noexcept { __builtin_trap() /* STUB: not implemented */; }

void ElfFile::validateStringTable(const ElfShdr& stringTable) const noexcept { __builtin_trap() /* STUB: not implemented */; }

const char* ElfFile::getString(
    const ElfShdr& stringTable, size_t offset) const noexcept { __builtin_trap() /* STUB: not implemented */; }

const char* ElfFile::getSectionName(const ElfShdr& section) const noexcept { __builtin_trap() /* STUB: not implemented */; }

const ElfShdr* ElfFile::getSectionByName(const char* name) const noexcept { __builtin_trap() /* STUB: not implemented */; }

ElfFile::Symbol ElfFile::getDefinitionByAddress(
    uintptr_t address) const noexcept { __builtin_trap() /* STUB: not implemented */; }

ElfFile::Symbol ElfFile::getSymbolByName(
    const char* name, std::initializer_list<uint32_t> types) const noexcept { __builtin_trap() /* STUB: not implemented */; }

const ElfShdr* ElfFile::getSectionContainingAddress(
    ElfAddr addr) const noexcept { __builtin_trap() /* STUB: not implemented */; }

const char* ElfFile::getSymbolName(const Symbol& symbol) const noexcept { __builtin_trap() /* STUB: not implemented */; }

folly::Expected<span<const uint8_t>, ElfFile::FindNoteError>
ElfFile::getNoteGnuBuildId() const noexcept { __builtin_trap() /* STUB: not implemented */; }

folly::Expected<ElfFile::Note, ElfFile::FindNoteError> ElfFile::findNoteByName(
    std::string_view name) const noexcept { __builtin_trap() /* STUB: not implemented */; }

folly::Expected<ElfFile::Note, ElfFile::FindNoteError> ElfFile::findNoteByType(
    size_t type) const noexcept { __builtin_trap() /* STUB: not implemented */; }
} // namespace symbolizer
} // namespace folly

#endif // FOLLY_HAVE_ELF
