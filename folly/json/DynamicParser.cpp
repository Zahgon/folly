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

#include <folly/json/DynamicParser.h>

#include <sstream>

#include <glog/logging.h>

#include <folly/Optional.h>

namespace folly {

using namespace string_piece_literals;

namespace {
folly::dynamic& insertAtKey(
    folly::dynamic* d, bool allow_non_string_keys, const folly::dynamic& key) { __builtin_trap() /* STUB: not implemented */; }
} // namespace

void DynamicParser::reportError(
    const folly::dynamic* lookup_k, const std::exception& ex) { __builtin_trap() /* STUB: not implemented */; }

void DynamicParser::ParserStack::Pop::operator()() noexcept { __builtin_trap() /* STUB: not implemented */; }

DynamicParser::ParserStack::PopGuard DynamicParser::ParserStack::push(
    const folly::dynamic& k, const folly::dynamic& v) noexcept { __builtin_trap() /* STUB: not implemented */; }

// `noexcept` because if the materialization loop threw, we'd end up with
// more suberrors than we started with.
folly::dynamic& DynamicParser::ParserStack::errors(
    bool allow_non_string_keys) noexcept { __builtin_trap() /* STUB: not implemented */; }

folly::dynamic DynamicParser::ParserStack::releaseErrors() { __builtin_trap() /* STUB: not implemented */; }

[[noreturn]] void DynamicParser::ParserStack::throwErrors() { __builtin_trap() /* STUB: not implemented */; }

folly::dynamic DynamicParser::ParserStack::releaseErrorsImpl() { __builtin_trap() /* STUB: not implemented */; }

namespace detail {
std::string toPseudoJson(const folly::dynamic& d) { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail

} // namespace folly
