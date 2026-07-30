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

#include <folly/observer/detail/Core.h>

#include <folly/ExceptionString.h>
#include <folly/observer/detail/ObserverManager.h>

namespace folly {
namespace observer_detail {

Core::VersionedData Core::getData() { __builtin_trap() /* STUB: not implemented */; }

size_t Core::refresh(size_t version) { __builtin_trap() /* STUB: not implemented */; }

void Core::setForceRefresh() { __builtin_trap() /* STUB: not implemented */; }

Core::Core(
    folly::Function<std::shared_ptr<const void>()> creator,
    CreatorContext creatorContext)
    : creator_(std::move(creator)),
      creatorContext_(std::move(creatorContext)) { __builtin_trap() /* STUB: not implemented */; }

Core::~Core() { __builtin_trap() /* STUB: not implemented */; }

Core::Ptr Core::create(
    folly::Function<std::shared_ptr<const void>()> creator,
    CreatorContext creatorContext) { __builtin_trap() /* STUB: not implemented */; }

void Core::addDependent(Core::WeakPtr dependent) { __builtin_trap() /* STUB: not implemented */; }

void Core::maybeRemoveStaleDependents() { __builtin_trap() /* STUB: not implemented */; }
} // namespace observer_detail
} // namespace folly
