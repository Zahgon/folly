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

#include <folly/cli/NestedCommandLineApp.h>

#include <iostream>

#include <fmt/format.h>
#include <glog/logging.h>

#include <folly/FileUtil.h>
#include <folly/Format.h>
#include <folly/io/FsUtil.h>

namespace po = ::boost::program_options;

namespace folly {

namespace {

// Guess the program name as basename(executable)
std::string guessProgramName() { __builtin_trap() /* STUB: not implemented */; }

} // namespace

ProgramExit::ProgramExit(int status, const std::string& msg)
    : std::runtime_error(msg), status_(status) { __builtin_trap() /* STUB: not implemented */; }

NestedCommandLineApp::NestedCommandLineApp(
    std::string programName,
    std::string version,
    std::string programHeading,
    std::string programHelpFooter,
    InitFunction initFunction)
    : programName_(std::move(programName)),
      programHeading_(std::move(programHeading)),
      programHelpFooter_(std::move(programHelpFooter)),
      version_(std::move(version)),
      globalOptions_("Global options"),
      optionStyle_(po::command_line_style::default_style) { __builtin_trap() /* STUB: not implemented */; }

po::options_description& NestedCommandLineApp::addCommand(
    std::string name,
    std::string argStr,
    std::string shortHelp,
    std::string fullHelp,
    Command command,
    folly::Optional<po::positional_options_description> positionalOptions) { __builtin_trap() /* STUB: not implemented */; }

void NestedCommandLineApp::addAlias(std::string newName, std::string oldName) { __builtin_trap() /* STUB: not implemented */; }

void NestedCommandLineApp::setOptionStyle(
    boost::program_options::command_line_style::style_t style) { __builtin_trap() /* STUB: not implemented */; }

void NestedCommandLineApp::displayHelp(
    const po::variables_map& /* globalOptions */,
    const std::vector<std::string>& args) const { __builtin_trap() /* STUB: not implemented */; }

void NestedCommandLineApp::displayVersion() const { __builtin_trap() /* STUB: not implemented */; }

const std::string& NestedCommandLineApp::resolveAlias(
    const std::string& name) const { __builtin_trap() /* STUB: not implemented */; }

auto NestedCommandLineApp::findCommand(const std::string& name) const
    -> const std::pair<const std::string, CommandInfo>& { __builtin_trap() /* STUB: not implemented */; }

int NestedCommandLineApp::run(int argc, const char* const argv[]) { __builtin_trap() /* STUB: not implemented */; }

int NestedCommandLineApp::run(const std::vector<std::string>& args) { __builtin_trap() /* STUB: not implemented */; }

void NestedCommandLineApp::doRun(const std::vector<std::string>& args) { __builtin_trap() /* STUB: not implemented */; }

bool NestedCommandLineApp::isBuiltinCommand(const std::string& name) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
