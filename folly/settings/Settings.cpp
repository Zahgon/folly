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

#include <folly/settings/Settings.h>

#include <unordered_map>

#include <folly/Synchronized.h>

namespace folly {
namespace settings {
namespace detail {
Synchronized<SettingsMap>& settingsMap() { __builtin_trap() /* STUB: not implemented */; }

void registerSetting(SettingCoreBase& core) { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail

Optional<SettingMetadata> getSettingsMeta(std::string_view settingName) { __builtin_trap() /* STUB: not implemented */; }

std::vector<SettingMetadata> getAllSettingsMeta() { __builtin_trap() /* STUB: not implemented */; }

SetResult Snapshot::setFromString(
    std::string_view settingName,
    std::string_view newValue,
    std::string_view reason) { __builtin_trap() /* STUB: not implemented */; }

SetResult Snapshot::forceSetFromString(
    std::string_view settingName,
    std::string_view newValue,
    std::string_view reason) { __builtin_trap() /* STUB: not implemented */; }

Optional<Snapshot::SettingsInfo> Snapshot::getAsString(
    std::string_view settingName) const { __builtin_trap() /* STUB: not implemented */; }

SetResult Snapshot::resetToDefault(std::string_view settingName) { __builtin_trap() /* STUB: not implemented */; }

SetResult Snapshot::forceResetToDefault(std::string_view settingName) { __builtin_trap() /* STUB: not implemented */; }

void Snapshot::forEachSetting(
    FunctionRef<void(const Snapshot::SettingVisitorInfo&)> func) const { __builtin_trap() /* STUB: not implemented */; }

namespace detail {
std::atomic<SettingCoreBase::Version> gGlobalVersion_;

auto& getSavedValuesMutex() { __builtin_trap() /* STUB: not implemented */; }

/* Version -> (count of outstanding snapshots, saved setting values) */
auto& getSavedValues() { __builtin_trap() /* STUB: not implemented */; }

SettingCoreBase::Version nextGlobalVersion() { __builtin_trap() /* STUB: not implemented */; }

void saveValueForOutstandingSnapshots(
    SettingCoreBase::Key settingKey,
    SettingCoreBase::Version version,
    const BoxedValue& value) { __builtin_trap() /* STUB: not implemented */; }

const BoxedValue* FOLLY_NULLABLE
getSavedValue(SettingCoreBase::Key settingKey, SettingCoreBase::Version at) { __builtin_trap() /* STUB: not implemented */; }

SnapshotBase::SnapshotBase() { __builtin_trap() /* STUB: not implemented */; }

SnapshotBase::~SnapshotBase() { __builtin_trap() /* STUB: not implemented */; }

std::pair<std::string, std::string>
SnapshotBase::SettingVisitorInfo::valueAndReason() const { __builtin_trap() /* STUB: not implemented */; }
std::string_view SnapshotBase::SettingVisitorInfo::updateReason() const { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail

void Snapshot::publish() { __builtin_trap() /* STUB: not implemented */; }

} // namespace settings
} // namespace folly
