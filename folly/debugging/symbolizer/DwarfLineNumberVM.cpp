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

#include <folly/debugging/symbolizer/DwarfLineNumberVM.h>

#include <folly/Optional.h>
#include <folly/debugging/symbolizer/DwarfSection.h>

#if FOLLY_HAVE_DWARF && FOLLY_HAVE_ELF

namespace folly {
namespace symbolizer {

DwarfLineNumberVM::DwarfLineNumberVM(
    folly::StringPiece data,
    folly::StringPiece compilationDirectory,
    const DebugSections& debugSections)
    : compilationDirectory_(compilationDirectory),
      debugSections_(debugSections) { __builtin_trap() /* STUB: not implemented */; }

void DwarfLineNumberVM::reset() { __builtin_trap() /* STUB: not implemented */; }

namespace {

struct LineNumberAttribute {
  uint64_t contentTypeCode;
  uint64_t formCode;
  std::variant<uint64_t, folly::StringPiece> attrValue;
};

folly::Optional<LineNumberAttribute> readLineNumberAttribute(
    bool is64Bit,
    folly::StringPiece& format,
    folly::StringPiece& entries,
    folly::StringPiece debugStr,
    folly::StringPiece debugLineStr) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

bool DwarfLineNumberVM::init() { __builtin_trap() /* STUB: not implemented */; }

bool DwarfLineNumberVM::next(folly::StringPiece& program) { __builtin_trap() /* STUB: not implemented */; }

DwarfLineNumberVM::FileName DwarfLineNumberVM::getFileName(
    uint64_t index) const { __builtin_trap() /* STUB: not implemented */; }

folly::StringPiece DwarfLineNumberVM::getIncludeDirectory(
    uint64_t index) const { __builtin_trap() /* STUB: not implemented */; }

bool DwarfLineNumberVM::readFileName(
    folly::StringPiece& program, FileName& fn) { __builtin_trap() /* STUB: not implemented */; }

bool DwarfLineNumberVM::nextDefineFile(
    folly::StringPiece& program, FileName& fn) const { __builtin_trap() /* STUB: not implemented */; }

DwarfLineNumberVM::StepResult DwarfLineNumberVM::step(
    folly::StringPiece& program) { __builtin_trap() /* STUB: not implemented */; }

Path DwarfLineNumberVM::getFullFileName(uint64_t index) const { __builtin_trap() /* STUB: not implemented */; }

bool DwarfLineNumberVM::findAddress(
    uintptr_t target, Path& file, uint64_t& line) { __builtin_trap() /* STUB: not implemented */; }

} // namespace symbolizer
} // namespace folly

#endif // FOLLY_HAVE_DWARF
