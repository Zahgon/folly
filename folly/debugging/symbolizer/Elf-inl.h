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

#include <span>

namespace folly {
namespace symbolizer {

template <class Fn>
const ElfPhdr* ElfFile::iterateProgramHeaders(Fn fn) const
    noexcept(is_nothrow_invocable_v<Fn&, ElfPhdr const&>) { __builtin_trap() /* STUB: not implemented */; }

template <class Fn>
const ElfShdr* ElfFile::iterateSections(Fn fn) const
    noexcept(is_nothrow_invocable_v<Fn&, ElfShdr const&>) { __builtin_trap() /* STUB: not implemented */; }

template <class Fn>
const ElfShdr* ElfFile::iterateSectionsWithType(uint32_t type, Fn fn) const
    noexcept(is_nothrow_invocable_v<Fn&, ElfShdr const&>) { __builtin_trap() /* STUB: not implemented */; }

template <class Fn>
const ElfShdr* ElfFile::iterateSectionsWithTypes(
    std::initializer_list<uint32_t> types, Fn fn) const
    noexcept(is_nothrow_invocable_v<Fn&, ElfShdr const&>) { __builtin_trap() /* STUB: not implemented */; }

template <class Fn>
const char* ElfFile::iterateStrings(const ElfShdr& stringTable, Fn fn) const
    noexcept(is_nothrow_invocable_v<Fn&, const char*>) { __builtin_trap() /* STUB: not implemented */; }

template <typename E, class Fn>
const E* ElfFile::iterateSectionEntries(const ElfShdr& section, Fn&& fn) const

    noexcept(is_nothrow_invocable_v<E const&>) { __builtin_trap() /* STUB: not implemented */; }

template <class Fn>
const ElfSym* ElfFile::iterateSymbols(const ElfShdr& section, Fn fn) const
    noexcept(is_nothrow_invocable_v<Fn&, ElfSym const&>) { __builtin_trap() /* STUB: not implemented */; }

template <class Fn>
const ElfSym* ElfFile::iterateSymbolsWithType(
    const ElfShdr& section, uint32_t type, Fn fn) const
    noexcept(is_nothrow_invocable_v<Fn&, ElfSym const&>) { __builtin_trap() /* STUB: not implemented */; }

template <uint32_t... Types, class Fn>
const ElfSym* ElfFile::iterateSymbolsWithTypes(const ElfShdr& section, Fn fn)
    const noexcept(is_nothrow_invocable_v<Fn&, ElfSym const&>) { __builtin_trap() /* STUB: not implemented */; }

template <class Fn>
folly::Expected<ElfFile::Note, ElfFile::FindNoteError>
ElfFile::iterateNotesInBodyHelper(folly::StringPiece body, Fn& fn) const
    noexcept(is_nothrow_invocable_v<Fn&, const Note&>) { __builtin_trap() /* STUB: not implemented */; }

template <class Fn>
folly::Expected<ElfFile::Note, ElfFile::FindNoteError>
ElfFile::iterateNotesInSections(const ElfShdr* section, Fn fn) const
    noexcept(is_nothrow_invocable_v<Fn&, const Note&>) { __builtin_trap() /* STUB: not implemented */; }

template <class Fn>
folly::Expected<ElfFile::Note, ElfFile::FindNoteError>
ElfFile::iterateNotesInSegments(const ElfPhdr* segment, Fn fn) const
    noexcept(is_nothrow_invocable_v<Fn&, const Note&>) { __builtin_trap() /* STUB: not implemented */; }

} // namespace symbolizer
} // namespace folly
