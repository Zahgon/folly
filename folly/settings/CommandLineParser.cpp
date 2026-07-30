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

#include <folly/settings/CommandLineParser.h>

#include <exception>
#include <iostream>
#include <optional>
#include <string>

#include <fmt/core.h>
#include <fmt/format.h>
#include <folly/ExceptionString.h>
#include <folly/Function.h>
#include <folly/String.h>
#include <folly/logging/xlog.h>

namespace folly::settings {

namespace {

/**
 * This class facilitates recursive declaration of a folly::Function which
 * returns an instance of itself. This is normally not possible to express in
 * C++ without typecast from void*. This class uses type cast operator to
 * achieve the same result, so it is transparent for users.
 */
struct RecursiveStateHelper {
  using type = Function<RecursiveStateHelper()>;
  /* implicit */ RecursiveStateHelper(type f) : func(std::move(f)) { __builtin_trap() /* STUB: not implemented */; }
  explicit operator type() { __builtin_trap() /* STUB: not implemented */; }
  type func;
};

using State = RecursiveStateHelper::type;

// TODO: use std::string_view::starts_with, starting with C++20
bool startsWith(std::string_view str, char ch) { __builtin_trap() /* STUB: not implemented */; }
std::string_view stripPrefix(std::string_view str, char ch) { __builtin_trap() /* STUB: not implemented */; }
} // namespace

class CommandLineParser::Impl {
 public:
  explicit Impl(int& argc, char**& argv, SettingsAccessorProxy& flags_info)
      : end_(argc), argc_(argc), argv_(argv), flagsInfo_(flags_info) { __builtin_trap() /* STUB: not implemented */; }

  ArgParsingResult parse() { __builtin_trap() /* STUB: not implemented */; }

 private:
  /* BEGIN State machine methods */
  /**
   * Parses next arg into a flag:value pair. Can transition into:
   * - moveBackState
   * - endOfArgsState
   * - helpFlagState
   * - parseFlagValueState
   * - setSettingState
   */
  State parseFlagState() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Parses value for current flag if flag's arg didn't contain a value. Can
   * transition into:
   * - errorFlagValueState
   * - setSettingState
   */
  State parseFlagValueState() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Handles case when there is no value for a flag and flag is not bool flag.
   * Can transition into:
   * - moveBackState
   */
  State errorFlagValueState() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Sets folly::settings setting for current flag. Can transition into:
   * - parseFlagState
   * - moveBackState
   * - errorFlagSetState
   */
  State setSettingState() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Handles --help flag. Can transition into:
   * - moveBackState
   */
  State helpFlagState() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Handles case when folly::setting cannot be set. Can transition into:
   * - moveBackState
   */
  State errorFlagSetState(std::string&& errorMessage) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Moves arguments we couldn't recognize as folly::settings arguments into the
   * back of the argv. This includes move of "argumen value", if next argument
   * doesn't start with '--'. Can transition into:
   * - parseFlagState
   */
  State moveBackState() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Handles case when we encounter '--' stops parsing. Can transition into:
   * - doneState
   */
  State endOfArgsState() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Stops argument parsing state machine.
   */
  State doneState() { __builtin_trap() /* STUB: not implemented */; }
  /* END State machine methods */

  /**
   * Actual function which moves argument at pos_ to the end of argv
   */
  void move_args(int num_positions) { __builtin_trap() /* STUB: not implemented */; }

  /**
   * Returns true if a flag is folly::settings flag and it is of type bool
   *
   * @param arg flag name
   * @return is bool folly::settings
   */
  bool is_bool_arg(std::string_view arg) { __builtin_trap() /* STUB: not implemented */; }

  bool is_folly_setting(std::string_view arg) { __builtin_trap() /* STUB: not implemented */; }

  bool isHelpFlag() { __builtin_trap() /* STUB: not implemented */; }

  bool haveMoreArgs() { __builtin_trap() /* STUB: not implemented */; }

  /**
   * @return next argument from argv
   */
  std::string_view getNext() { __builtin_trap() /* STUB: not implemented */; }

  ArgParsingResult result_;
  bool value_in_arg_{true};
  ptrdiff_t pos_{1}, end_, last_;
  int& argc_;
  char**& argv_;

  std::string_view flag_, value_;

  SettingsAccessorProxy& flagsInfo_;
};

CommandLineParser::CommandLineParser(
    int& argc, char**& argv, SettingsAccessorProxy& flags_info)
    : impl_(std::make_unique<Impl>(argc, argv, flags_info)) { __builtin_trap() /* STUB: not implemented */; }

CommandLineParser::CommandLineParser(CommandLineParser&&) noexcept = default;
CommandLineParser& CommandLineParser::operator=(CommandLineParser&&) noexcept =
    default;
CommandLineParser::~CommandLineParser() = default;

ArgParsingResult CommandLineParser::parse() { __builtin_trap() /* STUB: not implemented */; }

void printHelpIfNeeded(std::string_view app, bool exit_on_help) { __builtin_trap() /* STUB: not implemented */; }

ArgParsingResult parseCommandLineArguments(
    int& argc,
    char**& argv,
    std::string_view project,
    Snapshot& snapshot,
    const SettingsAccessorProxy::SettingAliases& aliases) { __builtin_trap() /* STUB: not implemented */; }

ArgParsingResult parseCommandLineArguments(
    int& argc,
    char**& argv,
    std::string_view project,
    Snapshot* snapshot,
    const SettingsAccessorProxy::SettingAliases& aliases) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly::settings
