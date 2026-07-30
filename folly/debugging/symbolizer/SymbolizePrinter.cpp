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

#include <folly/debugging/symbolizer/SymbolizePrinter.h>

#include <folly/Demangle.h>
#include <folly/FileUtil.h>
#include <folly/ScopeGuard.h>
#include <folly/io/IOBuf.h>
#include <folly/lang/ToAscii.h>

#ifdef __GLIBCXX__
#include <ext/stdio_filebuf.h>
#include <ext/stdio_sync_filebuf.h>
#endif

namespace folly {
namespace symbolizer {

namespace {
constexpr char kHexChars[] = "0123456789abcdef";
constexpr auto kAddressColor = SymbolizePrinter::Color::Blue;
constexpr auto kFunctionColor = SymbolizePrinter::Color::Purple;
constexpr auto kFileColor = SymbolizePrinter::Color::Default;

#ifdef _WIN32
constexpr size_t kPathMax = 4096;
#else
constexpr size_t kPathMax = PATH_MAX;
#endif
} // namespace

AddressFormatter::AddressFormatter() { __builtin_trap() /* STUB: not implemented */; }

folly::StringPiece AddressFormatter::format(uintptr_t address) { __builtin_trap() /* STUB: not implemented */; }

void SymbolizePrinter::print(const SymbolizedFrame& frame) { __builtin_trap() /* STUB: not implemented */; }

void SymbolizePrinter::color(SymbolizePrinter::Color color) { __builtin_trap() /* STUB: not implemented */; }

void SymbolizePrinter::println(const SymbolizedFrame& frame) { __builtin_trap() /* STUB: not implemented */; }

void SymbolizePrinter::printTerse(const SymbolizedFrame& frame) { __builtin_trap() /* STUB: not implemented */; }

void SymbolizePrinter::println(
    const SymbolizedFrame* frames, size_t frameCount) { __builtin_trap() /* STUB: not implemented */; }

namespace {

int getFD(const std::ios& stream) { __builtin_trap() /* STUB: not implemented */; }

bool isColorfulTty(int options, int fd) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

OStreamSymbolizePrinter::OStreamSymbolizePrinter(std::ostream& out, int options)
    : SymbolizePrinter(options, isColorfulTty(options, getFD(out))),
      out_(out) { __builtin_trap() /* STUB: not implemented */; }

void OStreamSymbolizePrinter::doPrint(StringPiece sp) { __builtin_trap() /* STUB: not implemented */; }

FDSymbolizePrinter::FDSymbolizePrinter(int fd, int options, size_t bufferSize)
    : SymbolizePrinter(options, isColorfulTty(options, fd)),
      fd_(fd),
      buffer_(bufferSize ? IOBuf::create(bufferSize) : nullptr) { __builtin_trap() /* STUB: not implemented */; }

FDSymbolizePrinter::~FDSymbolizePrinter() { __builtin_trap() /* STUB: not implemented */; }

void FDSymbolizePrinter::doPrint(StringPiece sp) { __builtin_trap() /* STUB: not implemented */; }

void FDSymbolizePrinter::flush() { __builtin_trap() /* STUB: not implemented */; }

FILESymbolizePrinter::FILESymbolizePrinter(FILE* file, int options)
    : SymbolizePrinter(options, isColorfulTty(options, fileno(file))),
      file_(file) { __builtin_trap() /* STUB: not implemented */; }

void FILESymbolizePrinter::doPrint(StringPiece sp) { __builtin_trap() /* STUB: not implemented */; }

void StringSymbolizePrinter::doPrint(StringPiece sp) { __builtin_trap() /* STUB: not implemented */; }

} // namespace symbolizer
} // namespace folly
