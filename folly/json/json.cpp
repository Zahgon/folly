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

#include <folly/json/json.h>

#include <algorithm>
#include <array>
#include <charconv>
#include <functional>
#include <iterator>
#include <limits>
#include <sstream>
#include <type_traits>

#include <fmt/compile.h>
#include <glog/logging.h>

#include <folly/Conv.h>
#include <folly/Portability.h>
#include <folly/Range.h>
#include <folly/Unicode.h>
#include <folly/Utility.h>
#include <folly/lang/Bits.h>
#include <folly/portability/Constexpr.h>

namespace folly {

//////////////////////////////////////////////////////////////////////

namespace json {

namespace {

using std::string_view_literals::operator""sv;

parse_error make_parse_error(
    unsigned int line,
    std::string const& context,
    std::string const& expected) { __builtin_trap() /* STUB: not implemented */; }

bool allowTrailingComma(json::serialization_opts const& opts) { __builtin_trap() /* STUB: not implemented */; }

bool allowNanInf(json::serialization_opts const& opts) { __builtin_trap() /* STUB: not implemented */; }

// JSON5 uses ECMAScript 5.1 IdentifierName for unquoted keys.
// For ASCII, this means: start with [a-zA-Z_$], continue with [a-zA-Z0-9_$].
bool isIdentifierStart(char c) { __builtin_trap() /* STUB: not implemented */; }

bool isIdentifierPart(char c) { __builtin_trap() /* STUB: not implemented */; }

constexpr uint8_t hexDecodeDigitRaw(char c) { return {}; }

std::optional<dynamic> parseHexInteger(
    StringPiece str, bool isNegative, bool doubleFallback) { __builtin_trap() /* STUB: not implemented */; }

// Context class allows to restore the path to element that we are about to
// print so that if error happens we can throw meaningful exception.
class Context {
 public:
  Context(const Context* parent_context, const dynamic& key)
      : parent_context_(parent_context), key_(key), is_key_(false) { __builtin_trap() /* STUB: not implemented */; }
  Context(const Context* parent_context, const dynamic& key, bool is_key)
      : parent_context_(parent_context), key_(key), is_key_(is_key) { __builtin_trap() /* STUB: not implemented */; }

  // Return location description of a context as a chain of keys
  // ex., '"outherKey"->"innerKey"'.
  std::string locationDescription() const;
  std::string getName() const;
  std::string typeDescription() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  const Context* const parent_context_;
  const dynamic& key_;
  bool is_key_;
};

// Forward declaration; defined after PrinterImpl below.
std::string toStringOr(dynamic const& v, const char* placeholder);

std::string Context::locationDescription() const { __builtin_trap() /* STUB: not implemented */; }

std::string Context::getName() const { __builtin_trap() /* STUB: not implemented */; }

std::string contextDescription(const Context* context) { __builtin_trap() /* STUB: not implemented */; }

// Printer is templated on `Pretty` to let the compiler eliminate the
// `if (indentLevel_)` runtime branches in `newline()`, `mapColon()`,
// `indent()`, and `outdent()` for the common compact-output path.
template <bool Pretty>
struct PrinterImpl {
  explicit PrinterImpl(std::string& out, serialization_opts const* opts)
      : out_(out), opts_(*opts) { __builtin_trap() /* STUB: not implemented */; }

  void operator()(dynamic const& v, const Context& context) const { __builtin_trap() /* STUB: not implemented */; }
  void operator()(dynamic const& v, const Context* context) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  void printKV(
      dynamic const& o,
      const std::pair<const dynamic, dynamic>& p,
      const Context* context) const { __builtin_trap() /* STUB: not implemented */; }

  template <typename Iterator>
  void printKVPairs(
      dynamic const& o, Iterator begin, Iterator end, const Context* context)
      const { __builtin_trap() /* STUB: not implemented */; }

  void printObject(dynamic const& o, const Context* context) const { __builtin_trap() /* STUB: not implemented */; }

  void printArray(dynamic const& a, const Context* context) const { __builtin_trap() /* STUB: not implemented */; }

  void outdent() const { __builtin_trap() /* STUB: not implemented */; }
  void indent() const { __builtin_trap() /* STUB: not implemented */; }
  void newline() const { __builtin_trap() /* STUB: not implemented */; }
  void mapColon() const { __builtin_trap() /* STUB: not implemented */; }

  // Append `dval` to `out_` using fmt's Dragonbox. Infinity/NaN use the
  // JSON spellings ("Infinity"/"-Infinity"/"NaN") since fmt emits "inf"/"nan".
  void appendDouble(double dval) const { __builtin_trap() /* STUB: not implemented */; }

  // Format `fval` (double or float) with shortest round-trip notation,
  // guaranteeing at least one digit after the decimal point as required by
  // RFC 8259 §6. fmt's {:#} alternate form satisfies this for values whose
  // shortest representation uses decimal notation, but emits a bare trailing
  // dot for integer-mantissa values in scientific notation (e.g. 3e-6 →
  // "3.e-06"), which is invalid JSON. We format with "{}" into a 32-byte
  // stack buffer, then emit the three segments around the injected ".0"
  // directly into out_, avoiding any memmove on the output string.
  template <typename Float>
  void appendShortestTrailingDotZero(Float fval) const { __builtin_trap() /* STUB: not implemented */; }

  std::string& out_;
  serialization_opts const& opts_;
  // Mutable because the const operator()/printX methods mutate it via
  // indent()/outdent(); only present (logically) when Pretty.
  mutable unsigned indentLevel_{0};
};

// Free helper used by Context::getName (and a few error paths) to print
// a single dynamic value as a short string. Uses the pretty-format
// instantiation to match the prior behavior — the legacy Printer was
// instantiated with a non-null indentLevel pointer here, which made
// composite keys (rare; only with allow_non_string_keys) render with
// newlines + indentation in error messages. For scalar keys (the
// common case) this is byte-identical to the compact instantiation.
std::string toStringOr(dynamic const& v, const char* placeholder) { __builtin_trap() /* STUB: not implemented */; }

//////////////////////////////////////////////////////////////////////

// Smart ptr that returns default constructed serialization_opts
struct DefaultOptsPtr {
  serialization_opts operator*() const { __builtin_trap() /* STUB: not implemented */; }
};

// Wraps our input buffer with some helper functions.
template <class OptsPtr = serialization_opts const*>
struct Input {
  explicit Input(StringPiece range, OptsPtr opts)
      : range_(range), opts_(opts), lineNum_(0) { __builtin_trap() /* STUB: not implemented */; }

  Input(Input const&) = delete;
  Input& operator=(Input const&) = delete;

  char const* begin() const { __builtin_trap() /* STUB: not implemented */; }

  unsigned getLineNum() const { __builtin_trap() /* STUB: not implemented */; }

  // Parse ahead for as long as the supplied predicate is satisfied,
  // returning a range of what was skipped.
  template <class Predicate>
  StringPiece skipWhile(const Predicate& p) { __builtin_trap() /* STUB: not implemented */; }

  StringPiece skipDigits() { __builtin_trap() /* STUB: not implemented */; }

  StringPiece skipSignAndDigits() { __builtin_trap() /* STUB: not implemented */; }

  bool skipWhitespaceOnly() { __builtin_trap() /* STUB: not implemented */; }

  bool skipComment() { __builtin_trap() /* STUB: not implemented */; }

  void skipWhitespace() { __builtin_trap() /* STUB: not implemented */; }

  void expect(char c) { __builtin_trap() /* STUB: not implemented */; }

  std::size_t size() const { __builtin_trap() /* STUB: not implemented */; }

  int operator*() const { __builtin_trap() /* STUB: not implemented */; }

  void operator++() { __builtin_trap() /* STUB: not implemented */; }

  template <class T>
  T extract() { __builtin_trap() /* STUB: not implemented */; }

  bool consume(StringPiece str) { __builtin_trap() /* STUB: not implemented */; }

  std::string context() const { __builtin_trap() /* STUB: not implemented */; }

  [[noreturn]] void error(char const* what) const { __builtin_trap() /* STUB: not implemented */; }
  template <typename R>
  R error(char const* what) const { __builtin_trap() /* STUB: not implemented */; }

  decltype(auto) getOpts() { __builtin_trap() /* STUB: not implemented */; }

  void incrementRecursionLevel() { __builtin_trap() /* STUB: not implemented */; }

  void decrementRecursionLevel() { __builtin_trap() /* STUB: not implemented */; }

 private:
  void storeCurrent() { __builtin_trap() /* STUB: not implemented */; }

 private:
  StringPiece range_;
  [[FOLLY_ATTR_NO_UNIQUE_ADDRESS]] OptsPtr opts_;
  unsigned lineNum_;
  int current_;
  unsigned int currentRecursionLevel_{0};
};

template <class T>
class RecursionGuard {
 public:
  explicit RecursionGuard(Input<T>& in) : in_(in) { __builtin_trap() /* STUB: not implemented */; }

  ~RecursionGuard() { __builtin_trap() /* STUB: not implemented */; }

 private:
  Input<T>& in_;
};

template <class T>
dynamic parseValue(Input<T>& in, json::metadata_map* map);
template <class T>
std::string parseString(Input<T>& in, char quoteChar = '"');
template <class T>
dynamic parseNumber(Input<T>& in);

template <class T>
void parseObjectKeyValue(
    Input<T>& in,
    dynamic& ret,
    dynamic&& key,
    json::metadata_map* map,
    bool distinct) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
dynamic parseObject(Input<T>& in, json::metadata_map* map) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
dynamic parseArray(Input<T>& in, json::metadata_map* map) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
dynamic parseNumber(Input<T>& in) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
void decodeUnicodeEscape(Input<T>& in, std::string& out) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
std::string parseString(Input<T>& in, char quoteChar) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
dynamic parseValue(Input<T>& in, json::metadata_map* map) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

//////////////////////////////////////////////////////////////////////

std::array<uint64_t, 2> buildExtraAsciiToEscapeBitmap(StringPiece chars) { __builtin_trap() /* STUB: not implemented */; }

std::string serialize(dynamic const& dyn, serialization_opts const& opts) { __builtin_trap() /* STUB: not implemented */; }

// Fast path to determine the longest prefix that can be left
// unescaped in a string of sizeof(T) bytes packed in an integer of
// type T.
template <bool EnableExtraAsciiEscapes, class T>
size_t firstEscapableInWord(T s, const serialization_opts& opts) { __builtin_trap() /* STUB: not implemented */; }

// Escape a string so that it is legal to print it in JSON text.
template <bool EnableExtraAsciiEscapes>
void escapeStringImpl(
    StringPiece input, std::string& out, const serialization_opts& opts) { __builtin_trap() /* STUB: not implemented */; }

// Fast path for short ASCII-only strings with no special characters.
//
// On bail-out we fall through to escapeStringImpl, which handles the
// general case identically to before.
//
// Caller must have verified that `extra_ascii_to_escape_bitmap` is empty
// and `encode_non_ascii` is false.
//
// Limit chosen to fit comfortably in a small stack buffer and to cover
// typical Scuba/Thrift identifier and short-value lengths.
constexpr size_t kEscapeFastPathMax = 32;

FOLLY_ALWAYS_INLINE bool tryEscapeShortAscii(
    StringPiece input, std::string& out) { __builtin_trap() /* STUB: not implemented */; }

void escapeString(
    StringPiece input, std::string& out, const serialization_opts& opts) { __builtin_trap() /* STUB: not implemented */; }

std::string stripComments(StringPiece jsonC) { __builtin_trap() /* STUB: not implemented */; }

} // namespace json

//////////////////////////////////////////////////////////////////////

namespace {

template <class OptsPtr>
dynamic parseJsonImpl(
    StringPiece range, OptsPtr p, json::metadata_map* map = nullptr) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

dynamic parseJsonWithMetadata(StringPiece range, json::metadata_map* map) { __builtin_trap() /* STUB: not implemented */; }

dynamic parseJsonWithMetadata(
    StringPiece range,
    json::serialization_opts const& opts,
    json::metadata_map* map) { __builtin_trap() /* STUB: not implemented */; }

dynamic parseJson(StringPiece range) { __builtin_trap() /* STUB: not implemented */; }

dynamic parseJson5(StringPiece range) { __builtin_trap() /* STUB: not implemented */; }

dynamic parseJson(StringPiece range, json::serialization_opts const& opts) { __builtin_trap() /* STUB: not implemented */; }

std::string toJson(dynamic const& dyn) { __builtin_trap() /* STUB: not implemented */; }

std::string toPrettyJson(dynamic const& dyn) { __builtin_trap() /* STUB: not implemented */; }

//////////////////////////////////////////////////////////////////////
// dynamic::print_as_pseudo_json() is implemented here for header
// ordering reasons (most of the dynamic implementation is in
// dynamic-inl.h, which we don't want to include json.h).

void dynamic::print_as_pseudo_json(std::ostream& out) const { __builtin_trap() /* STUB: not implemented */; }

void PrintTo(const dynamic& dyn, std::ostream* os) { __builtin_trap() /* STUB: not implemented */; }

//////////////////////////////////////////////////////////////////////

} // namespace folly
