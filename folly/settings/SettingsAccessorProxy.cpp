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

#include <folly/settings/SettingsAccessorProxy.h>

namespace folly::settings {

SettingsAccessorProxy::SettingsAccessorProxy(
    Snapshot& snapshot,
    std::string_view project,
    SettingsAccessorProxy::SettingAliases aliases)
    : project_(project), aliases_(std::move(aliases)), snapshot_(snapshot) { __builtin_trap() /* STUB: not implemented */; }

SettingsAccessorProxy::SettingMetaMap::const_iterator
SettingsAccessorProxy::findSettingMeta(std::string_view flag) const { __builtin_trap() /* STUB: not implemented */; }

std::optional<std::reference_wrapper<const SettingMetadata>>
SettingsAccessorProxy::getSettingMetadata(std::string_view flag) const { __builtin_trap() /* STUB: not implemented */; }

bool SettingsAccessorProxy::hasFlag(std::string_view flag) const { __builtin_trap() /* STUB: not implemented */; }

bool SettingsAccessorProxy::isBooleanFlag(std::string_view flag) const { __builtin_trap() /* STUB: not implemented */; }

std::string SettingsAccessorProxy::toFullyQualifiedName(
    std::string_view flag) const { __builtin_trap() /* STUB: not implemented */; }

SetResult SettingsAccessorProxy::resetToDefault(std::string_view settingName) { __builtin_trap() /* STUB: not implemented */; }

SetResult SettingsAccessorProxy::setFromString(
    std::string_view settingName,
    std::string_view newValue,
    std::string_view reason) { __builtin_trap() /* STUB: not implemented */; }
} // namespace folly::settings
