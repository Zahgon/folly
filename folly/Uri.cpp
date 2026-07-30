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

#include <folly/Uri.h>

#include <algorithm>
#include <cctype>

#include <boost/regex.hpp>

namespace folly {

namespace {

std::string submatch(const boost::cmatch& m, int idx) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

// private default constructor
Uri::Uri() : hasAuthority_(false), port_(0) { __builtin_trap() /* STUB: not implemented */; }

// public string constructor
Uri::Uri(StringPiece str) : hasAuthority_(false), port_(0) { __builtin_trap() /* STUB: not implemented */; }

Expected<Uri, UriFormatError> Uri::tryFromString(StringPiece str) noexcept { __builtin_trap() /* STUB: not implemented */; }

std::string Uri::authority() const { __builtin_trap() /* STUB: not implemented */; }

std::string Uri::hostname() const { __builtin_trap() /* STUB: not implemented */; }

const std::vector<std::pair<std::string, std::string>>& Uri::getQueryParams() { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
