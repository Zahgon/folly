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

#include <folly/cli/Args.h>

#include <cerrno>
#include <filesystem>
#include <optional>
#include <set>
#include <string>
#include <system_error>
#include <vector>

#include <fmt/core.h>

#include <folly/FileUtil.h>

namespace folly {

std::vector<char const*> cli_args_strings_to_c_strings(
    span<std::string const> args) { __builtin_trap() /* STUB: not implemented */; }

namespace {

class cli_apply_args_files_error_category : public std::error_category {
 public:
  char const* name() const noexcept override { __builtin_trap() /* STUB: not implemented */; }
  std::string message(int ev) const override { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace

std::error_code make_error_code(cli_apply_args_files_errc errc) { __builtin_trap() /* STUB: not implemented */; }

namespace {

struct cli_parsed_arg {
  std::string value;
  size_t start_offset;
  size_t length;
  size_t begin_line;
  size_t begin_col;
  size_t end_line;
  size_t end_col;
  bool starts_with_at_outside_quotes; // true if first char is @ outside quotes
  bool starts_with_double_at_outside_quotes; // true if first two chars are @@
};

struct cli_parse_error {
  cli_apply_args_files_receiver::term_error code;
  // Term location (where the problematic term begins)
  size_t term_offset;
  size_t term_begin_line;
  size_t term_begin_col;
  // Error location (where the error begins within the term)
  size_t error_offset;
  size_t error_begin_line;
  size_t error_begin_col;
};

struct cli_parse_result {
  std::vector<cli_parsed_arg> args;
  std::optional<cli_parse_error> error;
};

/// Check if a character is whitespace (as recognized by std::isspace in C
/// locale) Whitespace characters: space, tab, newline, carriage return, form
/// feed, vertical tab
constexpr bool cli_is_space(char c) noexcept { return {}; }

/// Parse arguments from a file content string
/// Handles whitespace separation, quotes (single and double), escaping, and
/// comments
///
/// Quoting rules (simplified POSIX-like):
/// - Single quotes: completely literal, no escape processing
/// - Double quotes: process \n \t \r \\ \" escapes
/// - Unquoted: same escape processing as double quotes
/// - Unclosed quotes return an error in the result
///
/// @ handling:
/// - @ is meaningful only when it's the first character AND outside quotes
/// - @@ escapes to @ only when the first two chars are @@ AND outside quotes
cli_parse_result cli_parse_args_from_content(std::string_view content) { __builtin_trap() /* STUB: not implemented */; }

/// Read file and return content, or error code if file cannot be read
std::pair<std::string, std::error_code> cli_read_file(
    std::filesystem::path const& filename) { __builtin_trap() /* STUB: not implemented */; }

/// Abstraction over cli_parsed_arg vs raw string for unified processing
struct cli_arg_item {
  std::string_view value;
  bool starts_with_at;
  bool starts_with_double_at;
};

/// Set of canonical paths for files currently being processed (for cycle
/// detection)
using cli_active_files_set = std::set<std::filesystem::path>;

/// Forward declaration for mutual recursion
void cli_process_file_args(
    cli_apply_args_files_receiver& receiver,
    std::filesystem::path const& current_dir,
    std::vector<cli_parsed_arg> const& file_args,
    cli_active_files_set& active_files,
    size_t depth,
    size_t max_depth);

/// Process a single arg item (handles @file references, @@ escapes, and regular
/// terms). Returns control::go to continue processing, control::stop to halt.
cli_apply_args_files_receiver::control cli_process_single_arg(
    cli_apply_args_files_receiver& receiver,
    std::filesystem::path const& current_dir,
    cli_arg_item const& item,
    cli_apply_args_files_receiver::location const& loc,
    cli_active_files_set& active_files,
    size_t depth,
    size_t max_depth) { __builtin_trap() /* STUB: not implemented */; }

/// Helper to recursively process args from files
void cli_process_file_args(
    cli_apply_args_files_receiver& receiver,
    std::filesystem::path const& current_dir,
    std::vector<cli_parsed_arg> const& file_args,
    cli_active_files_set& active_files,
    size_t depth,
    size_t max_depth) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

void cli_apply_args_files(
    cli_apply_args_files_receiver& receiver,
    std::filesystem::path const& current_dir,
    span<std::string const> args,
    cli_apply_args_files_options const& options) { __builtin_trap() /* STUB: not implemented */; }

namespace {

/// Receiver that collects args into a vector and throws on any error.
class cli_throwing_receiver : public cli_apply_args_files_receiver {
 public:
  explicit cli_throwing_receiver(std::vector<std::string>& result)
      : result_(result) { __builtin_trap() /* STUB: not implemented */; }

  control on_term(std::string arg, location /*loc*/) override { __builtin_trap() /* STUB: not implemented */; }

  static char const* on_term_error_msg(term_error error) { __builtin_trap() /* STUB: not implemented */; }

  void on_term_error(
      term_error error, location term_loc, location /*error_loc*/) override { __builtin_trap() /* STUB: not implemented */; }

  found on_file_found(cstring_view /*file*/, location /*loc*/) override { __builtin_trap() /* STUB: not implemented */; }

  control on_file_error(
      std::string file, location /*loc*/, std::error_code err) override { __builtin_trap() /* STUB: not implemented */; }

  void on_file_enter(std::string file, location /*loc*/) override { __builtin_trap() /* STUB: not implemented */; }

  void on_file_leave() override { __builtin_trap() /* STUB: not implemented */; }

  cycle on_file_cycle(
      std::string file,
      location /*loc*/,
      std::filesystem::path /*canonical_path*/) override { __builtin_trap() /* STUB: not implemented */; }

 private:
  std::vector<std::string>& result_;
  std::string current_file_;
  std::vector<std::string> file_stack_;
};

} // namespace

std::vector<std::string> cli_apply_args_files(
    std::filesystem::path const& current_dir, span<std::string const> args) { __builtin_trap() /* STUB: not implemented */; }

std::vector<std::string> cli_apply_args_files(
    std::filesystem::path const& current_dir,
    int argc,
    char const* const* argv) { __builtin_trap() /* STUB: not implemented */; }

std::vector<std::string> cli_apply_args_files(
    std::filesystem::path const& current_dir, int argc, char* const* argv) { __builtin_trap() /* STUB: not implemented */; }

std::vector<std::string> cli_apply_args_files(
    int argc, char const* const* argv) { __builtin_trap() /* STUB: not implemented */; }

std::vector<std::string> cli_apply_args_files(int argc, char* const* argv) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
