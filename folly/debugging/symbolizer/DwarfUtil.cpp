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

#include <folly/debugging/symbolizer/DwarfUtil.h>

#include <array>
#include <type_traits>

#include <folly/Optional.h>
#include <folly/Range.h>
#include <folly/debugging/symbolizer/Elf.h>
#include <folly/portability/Config.h>
#include <folly/portability/Unistd.h>

#if FOLLY_HAVE_DWARF && FOLLY_HAVE_ELF

#include <dwarf.h> // @manual

// We need a single dwarf5 tag, but may not be building against
// a new enough libdwarf, so just define it ourselves.
#ifndef DW_TAG_skeleton_unit
#define DW_TAG_skeleton_unit 0x4a
#endif

namespace folly {
namespace symbolizer {

folly::StringPiece getElfSection(const ElfFile* elf, const char* name) { __builtin_trap() /* STUB: not implemented */; }

// Read (bitwise) an unsigned number of N bytes (N in 1, 2, 3, 4).
template <size_t N>
uint64_t readU64(folly::StringPiece& sp) { __builtin_trap() /* STUB: not implemented */; }

// Read ULEB (unsigned) varint value; algorithm from the DWARF spec
uint64_t readULEB(folly::StringPiece& sp, uint8_t& shift, uint8_t& val) { __builtin_trap() /* STUB: not implemented */; }

uint64_t readULEB(folly::StringPiece& sp) { __builtin_trap() /* STUB: not implemented */; }

// Read SLEB (signed) varint value; algorithm from the DWARF spec
int64_t readSLEB(folly::StringPiece& sp) { __builtin_trap() /* STUB: not implemented */; }

// Read a value of "section offset" type, which may be 4 or 8 bytes
uint64_t readOffset(folly::StringPiece& sp, bool is64Bit) { __builtin_trap() /* STUB: not implemented */; }

// Read "len" bytes
folly::StringPiece readBytes(folly::StringPiece& sp, uint64_t len) { __builtin_trap() /* STUB: not implemented */; }

// Read a null-terminated string
folly::StringPiece readNullTerminated(folly::StringPiece& sp) { __builtin_trap() /* STUB: not implemented */; }

folly::StringPiece getStringFromStringSection(
    folly::StringPiece str, uint64_t offset) { __builtin_trap() /* STUB: not implemented */; }

AttributeSpec readAttributeSpec(folly::StringPiece& sp) { __builtin_trap() /* STUB: not implemented */; }

// Reads an abbreviation from a StringPiece, return true if at end; advance sp
bool readAbbreviation(folly::StringPiece& section, DIEAbbreviation& abbr) { __builtin_trap() /* STUB: not implemented */; }

namespace {

DIEAbbreviation getAbbreviation(
    folly::StringPiece debugAbbrev, uint64_t code, uint64_t offset) { __builtin_trap() /* STUB: not implemented */; }

// Parse compilation unit info, abbrev and str_offsets offset from
// .debug_cu_index section.
bool findCompiliationOffset(
    folly::StringPiece debugCuIndex, uint64_t dwoId, CompilationUnit& cu) { __builtin_trap() /* STUB: not implemented */; }

bool parseCompilationUnitMetadata(CompilationUnit& cu, size_t offset) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

CompilationUnits getCompilationUnits(
    ElfCacheBase* elfCache,
    const DebugSections& debugSections,
    uint64_t offset,
    bool requireSplitDwarf) { __builtin_trap() /* STUB: not implemented */; }

Die getDieAtOffset(const CompilationUnit& cu, uint64_t offset) { __builtin_trap() /* STUB: not implemented */; }

Attribute readAttribute(
    const CompilationUnit& cu,
    const Die& die,
    AttributeSpec spec,
    folly::StringPiece& info) { __builtin_trap() /* STUB: not implemented */; }

/*
 * Iterate over all attributes of the given DIE, calling the given
 * callable for each. Iteration is stopped early if any of the calls
 * return false.
 */
size_t forEachAttribute(
    const CompilationUnit& cu,
    const Die& die,
    folly::FunctionRef<bool(const Attribute&)> f) { __builtin_trap() /* STUB: not implemented */; }

folly::StringPiece getFunctionNameFromDie(
    const CompilationUnit& srcu, const Die& die) { __builtin_trap() /* STUB: not implemented */; }

folly::StringPiece getFunctionName(
    const CompilationUnit& srcu, uint64_t dieOffset) { __builtin_trap() /* STUB: not implemented */; }

Die findDefinitionDie(const CompilationUnit& cu, const Die& die) { __builtin_trap() /* STUB: not implemented */; }

} // namespace symbolizer
} // namespace folly

#endif // FOLLY_HAVE_DWARF
