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

#include <folly/String.h>

#include <cctype>
#include <cerrno>
#include <cstdarg>
#include <cstring>
#include <iterator>
#include <sstream>
#include <stdexcept>

#include <glog/logging.h>

#include <folly/Portability.h>
#include <folly/ScopeGuard.h>
#include <folly/container/Array.h>

namespace folly {

static_assert(IsConvertible<float>::value);
static_assert(IsConvertible<int>::value);
static_assert(IsConvertible<bool>::value);
static_assert(IsConvertible<int>::value);
static_assert(!IsConvertible<std::vector<int>>::value);

namespace detail {

struct string_table_c_escape_make_item {
  constexpr char operator()(std::size_t index) const { return {}; }
};

struct string_table_c_unescape_make_item {
  constexpr char operator()(std::size_t index) const { return {}; }
};

struct string_table_hex_make_item {
  constexpr unsigned char operator()(std::size_t index) const { return {}; }
};

struct string_table_uri_escape_make_item {
  //  0 = passthrough
  //  1 = unused
  //  2 = safe in path (/)
  //  3 = space (replace with '+' in query)
  //  4 = always percent-encode
  constexpr unsigned char operator()(std::size_t index) const { return {}; }
};

FOLLY_STORAGE_CONSTEXPR decltype(cEscapeTable) cEscapeTable =
    make_array_with<256>(string_table_c_escape_make_item{});
FOLLY_STORAGE_CONSTEXPR decltype(cUnescapeTable) cUnescapeTable =
    make_array_with<256>(string_table_c_unescape_make_item{});
FOLLY_STORAGE_CONSTEXPR decltype(hexTable) hexTable =
    make_array_with<256>(string_table_hex_make_item{});
FOLLY_STORAGE_CONSTEXPR decltype(uriEscapeTable) uriEscapeTable =
    make_array_with<256>(string_table_uri_escape_make_item{});

} // namespace detail

static inline bool is_oddspace(char c) { __builtin_trap() /* STUB: not implemented */; }

StringPiece ltrimWhitespace(StringPiece sp) { __builtin_trap() /* STUB: not implemented */; }

StringPiece rtrimWhitespace(StringPiece sp) { __builtin_trap() /* STUB: not implemented */; }

namespace {

int stringAppendfImplHelper(
    char* buf, size_t bufsize, const char* format, va_list args) { __builtin_trap() /* STUB: not implemented */; }

void stringAppendfImpl(std::string& output, const char* format, va_list args) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

std::string stringPrintf(const char* format, ...) { __builtin_trap() /* STUB: not implemented */; }

std::string stringVPrintf(const char* format, va_list ap) { __builtin_trap() /* STUB: not implemented */; }

// Basic declarations; allow for parameters of strings and string
// pieces to be specified.
std::string& stringAppendf(std::string* output, const char* format, ...) { __builtin_trap() /* STUB: not implemented */; }

std::string& stringVAppendf(
    std::string* output, const char* format, va_list ap) { __builtin_trap() /* STUB: not implemented */; }

void stringPrintf(std::string* output, const char* format, ...) { __builtin_trap() /* STUB: not implemented */; }

void stringVPrintf(std::string* output, const char* format, va_list ap) { __builtin_trap() /* STUB: not implemented */; }

namespace {

struct PrettySuffix {
  const char* suffix;
  double val;
};

const PrettySuffix kPrettyTimeSuffixes[] = {
    {"s ", 1e0L},
    {"ms", 1e-3L},
    {"us", 1e-6L},
    {"ns", 1e-9L},
    {"ps", 1e-12L},
    {"s ", 0},
    {nullptr, 0},
};

const PrettySuffix kPrettyTimeHmsSuffixes[] = {
    {"h ", 60L * 60L},
    {"m ", 60L},
    {"s ", 1e0L},
    {"ms", 1e-3L},
    {"us", 1e-6L},
    {"ns", 1e-9L},
    {"ps", 1e-12L},
    {"s ", 0},
    {nullptr, 0},
};

const PrettySuffix kPrettyBytesMetricSuffixes[] = {
    {"EB", 1e18L},
    {"PB", 1e15L},
    {"TB", 1e12L},
    {"GB", 1e9L},
    {"MB", 1e6L},
    {"kB", 1e3L},
    {"B ", 0},
    {nullptr, 0},
};

const PrettySuffix kPrettyBytesBinarySuffixes[] = {
    {"EB", int64_t(1) << 60},
    {"PB", int64_t(1) << 50},
    {"TB", int64_t(1) << 40},
    {"GB", int64_t(1) << 30},
    {"MB", int64_t(1) << 20},
    {"kB", int64_t(1) << 10},
    {"B ", 0},
    {nullptr, 0},
};

const PrettySuffix kPrettyBytesBinaryIECSuffixes[] = {
    {"EiB", int64_t(1) << 60},
    {"PiB", int64_t(1) << 50},
    {"TiB", int64_t(1) << 40},
    {"GiB", int64_t(1) << 30},
    {"MiB", int64_t(1) << 20},
    {"KiB", int64_t(1) << 10},
    {"B  ", 0},
    {nullptr, 0},
};

const PrettySuffix kPrettyUnitsMetricSuffixes[] = {
    {"qntl", 1e18L},
    {"qdrl", 1e15L},
    {"tril", 1e12L},
    {"bil", 1e9L},
    {"M", 1e6L},
    {"k", 1e3L},
    {" ", 0},
    {nullptr, 0},
};

const PrettySuffix kPrettyUnitsBinarySuffixes[] = {
    {"E", int64_t(1) << 60},
    {"P", int64_t(1) << 50},
    {"T", int64_t(1) << 40},
    {"G", int64_t(1) << 30},
    {"M", int64_t(1) << 20},
    {"k", int64_t(1) << 10},
    {" ", 0},
    {nullptr, 0},
};

const PrettySuffix kPrettyUnitsBinaryIECSuffixes[] = {
    {"Ei", int64_t(1) << 60},
    {"Pi", int64_t(1) << 50},
    {"Ti", int64_t(1) << 40},
    {"Gi", int64_t(1) << 30},
    {"Mi", int64_t(1) << 20},
    {"Ki", int64_t(1) << 10},
    {"  ", 0},
    {nullptr, 0},
};

const PrettySuffix kPrettySISuffixes[] = {
    {"Y", 1e24L},  {"Z", 1e21L},  {"E", 1e18L},  {"P", 1e15L},  {"T", 1e12L},
    {"G", 1e9L},   {"M", 1e6L},   {"k", 1e3L},   {"h", 1e2L},   {"da", 1e1L},
    {"d", 1e-1L},  {"c", 1e-2L},  {"m", 1e-3L},  {"u", 1e-6L},  {"n", 1e-9L},
    {"p", 1e-12L}, {"f", 1e-15L}, {"a", 1e-18L}, {"z", 1e-21L}, {"y", 1e-24L},
    {" ", 0},      {nullptr, 0},
};

const PrettySuffix kPrettyBitsMetricSuffixes[] = {
    {"Eb", 1e18L},
    {"Pb", 1e15L},
    {"Tb", 1e12L},
    {"Gb", 1e9L},
    {"Mb", 1e6L},
    {"kb", 1e3L},
    {"b ", 0},
    {nullptr, 0},
};

const PrettySuffix* const kPrettySuffixes[PRETTY_NUM_TYPES] = {
    kPrettyTimeSuffixes,
    kPrettyTimeHmsSuffixes,
    kPrettyBytesMetricSuffixes,
    kPrettyBytesBinarySuffixes,
    kPrettyBytesBinaryIECSuffixes,
    kPrettyUnitsMetricSuffixes,
    kPrettyUnitsBinarySuffixes,
    kPrettyUnitsBinaryIECSuffixes,
    kPrettySISuffixes,
    kPrettyBitsMetricSuffixes,
};

} // namespace

std::string prettyPrint(double val, PrettyType type, bool addSpace) { __builtin_trap() /* STUB: not implemented */; }

// TODO:
// 1) Benchmark & optimize
double prettyToDouble(
    folly::StringPiece* const prettyString, const PrettyType type) { __builtin_trap() /* STUB: not implemented */; }

double prettyToDouble(folly::StringPiece prettyString, const PrettyType type) { __builtin_trap() /* STUB: not implemented */; }

std::string hexDump(const void* ptr, size_t size) { __builtin_trap() /* STUB: not implemented */; }

// There are two variants of `strerror_r` function, one returns
// `int`, and another returns `char*`. Selecting proper version using
// preprocessor macros portably is extremely hard.
//
// For example, on Android function signature depends on `__USE_GNU` and
// `__ANDROID_API__` macros (https://git.io/fjBBE).
//
// So we are using C++ overloading trick: we pass a pointer of
// `strerror_r` to `invoke_strerror_r` function, and C++ compiler
// selects proper function.

[[maybe_unused]] static std::string invoke_strerror_r(
    int (*strerror_r)(int, char*, size_t), int err, char* buf, size_t buflen) { __builtin_trap() /* STUB: not implemented */; }

[[maybe_unused]] static std::string invoke_strerror_r(
    char* (*strerror_r)(int, char*, size_t),
    int err,
    char* buf,
    size_t buflen) { __builtin_trap() /* STUB: not implemented */; }

std::string errnoStr(int err) { __builtin_trap() /* STUB: not implemented */; }

namespace {

void toLowerAscii8(char& c) { __builtin_trap() /* STUB: not implemented */; }

void toLowerAscii32(uint32_t& c) { __builtin_trap() /* STUB: not implemented */; }

void toLowerAscii64(uint64_t& c) { __builtin_trap() /* STUB: not implemented */; }

void toUpperAscii8(char& c) { __builtin_trap() /* STUB: not implemented */; }

void toUpperAscii32(uint32_t& c) { __builtin_trap() /* STUB: not implemented */; }

void toUpperAscii64(uint64_t& c) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

void toLowerAscii(char* str, size_t length) { __builtin_trap() /* STUB: not implemented */; }

void toUpperAscii(char* str, size_t length) { __builtin_trap() /* STUB: not implemented */; }

namespace detail {

size_t hexDumpLine(
    const void* ptr, size_t offset, size_t size, std::string& line) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

std::string stripLeftMargin(std::string s) { __builtin_trap() /* STUB: not implemented */; }

bool SubstringConversionCode::operator==(
    const SubstringConversionCode& other) const { __builtin_trap() /* STUB: not implemented */; }

namespace detail {

// Template implementation that both concrete overloads delegate to
template <class DelimT>
size_t delimCountTokensImpl(DelimT delim, StringPiece sp, bool ignoreEmpty) { __builtin_trap() /* STUB: not implemented */; }

// Concrete overloads that delegate to the template implementation
size_t delimCountTokens(char delim, StringPiece sp, bool ignoreEmpty) { __builtin_trap() /* STUB: not implemented */; }

size_t delimCountTokens(StringPiece delim, StringPiece sp, bool ignoreEmpty) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

} // namespace folly

#ifdef FOLLY_DEFINED_DMGL
#undef FOLLY_DEFINED_DMGL
#undef DMGL_NO_OPTS
#undef DMGL_PARAMS
#undef DMGL_ANSI
#undef DMGL_JAVA
#undef DMGL_VERBOSE
#undef DMGL_TYPES
#undef DMGL_RET_POSTFIX
#endif
