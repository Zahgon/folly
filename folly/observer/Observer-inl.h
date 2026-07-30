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

#pragma once

#include <folly/Synchronized.h>
#include <folly/observer/detail/ObserverManager.h>

namespace folly {
namespace observer_detail {
template <typename F>
observer::Observer<ResultOfUnwrapSharedPtr<F>> makeObserver(
    F&& creator,
    std::optional<Core::CreatorContext> creatorContext = std::nullopt) { __builtin_trap() /* STUB: not implemented */; }

template <typename F>
observer::Observer<ResultOfNoObserverUnwrap<F>> makeObserver(F&& creator) { __builtin_trap() /* STUB: not implemented */; }

template <typename F>
observer::Observer<ResultOfUnwrapSharedPtr<F>> makeValueObserver(
    F&& creator,
    std::optional<Core::CreatorContext> creatorContext = std::nullopt) { __builtin_trap() /* STUB: not implemented */; }

template <typename F>
observer::Observer<ResultOfNoObserverUnwrap<F>> makeValueObserver(F&& creator) { __builtin_trap() /* STUB: not implemented */; }
} // namespace observer_detail

namespace observer {

template <typename T>
Snapshot<T> Observer<T>::getSnapshot() const noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
Observer<T>::Observer(observer_detail::Core::Ptr core)
    : core_(std::move(core)) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
Observer<T> unwrap(Observer<T> o) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
Observer<T> unwrapValue(Observer<T> o) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
Observer<T> unwrap(Observer<Observer<T>> oo) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
Observer<T> unwrapValue(Observer<Observer<T>> oo) { __builtin_trap() /* STUB: not implemented */; }

template <typename F>
Observer<observer_detail::ResultOfUnwrapSharedPtr<F>> makeObserver(
    F&& creator) { __builtin_trap() /* STUB: not implemented */; }

template <typename F>
Observer<observer_detail::ResultOf<F>> makeObserver(F&& creator) { __builtin_trap() /* STUB: not implemented */; }

template <typename F>
Observer<observer_detail::ResultOfUnwrapObserver<F>> makeObserver(F&& creator) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
Observer<T> makeStaticObserver(T value) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
Observer<std::decay_t<T>> makeStaticObserver(std::shared_ptr<T> value) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
AtomicObserver<T>::AtomicObserver(Observer<T> observer)
    : observer_(std::move(observer)) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
AtomicObserver<T>::AtomicObserver(const AtomicObserver<T>& other)
    : AtomicObserver(other.observer_) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
AtomicObserver<T>::AtomicObserver(AtomicObserver<T>&& other) noexcept
    : AtomicObserver(std::move(other.observer_)) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
AtomicObserver<T>& AtomicObserver<T>::operator=(
    const AtomicObserver<T>& other) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
AtomicObserver<T>& AtomicObserver<T>::operator=(
    AtomicObserver<T>&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
AtomicObserver<T>& AtomicObserver<T>::operator=(Observer<T> observer) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
T AtomicObserver<T>::get() const { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
TLObserver<T>::TLObserver(Observer<T> observer)
    : observer_(std::move(observer)) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
TLObserver<T>::TLObserver(const TLObserver<T>& other)
    : TLObserver(other.observer_) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
TLObserver<T>::TLObserver(TLObserver<T>&& other) noexcept = default;

template <typename T>
const Snapshot<T>& TLObserver<T>::getSnapshotRef() const { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
ReadMostlyAtomicObserver<T>::ReadMostlyAtomicObserver(Observer<T> observer)
    : observer_(std::move(observer)),
      cachedValue_(**observer_),
      callback_(observer_.addCallback([this](Snapshot<T> snapshot) {
        cachedValue_.store(*snapshot, std::memory_order_relaxed);
      })) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
T ReadMostlyAtomicObserver<T>::get() const { __builtin_trap() /* STUB: not implemented */; }

struct CallbackHandle::Context {
  Optional<Observer<folly::Unit>> observer;
  Synchronized<bool> canceled{false};
};

inline CallbackHandle::CallbackHandle() { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
CallbackHandle::CallbackHandle(
    Observer<T> observer, Function<void(Snapshot<T>)> callback) { __builtin_trap() /* STUB: not implemented */; }

inline CallbackHandle& CallbackHandle::operator=(
    CallbackHandle&& handle) noexcept { __builtin_trap() /* STUB: not implemented */; }

inline CallbackHandle::~CallbackHandle() { __builtin_trap() /* STUB: not implemented */; }

inline void CallbackHandle::cancel() { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
CallbackHandle Observer<T>::addCallback(
    Function<void(Snapshot<T>)> callback) const { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
Observer<T> makeValueObserver(Observer<T> observer) { __builtin_trap() /* STUB: not implemented */; }

template <typename F>
Observer<observer_detail::ResultOf<F>> makeValueObserver(F&& creator) { __builtin_trap() /* STUB: not implemented */; }

template <typename F>
Observer<observer_detail::ResultOfUnwrapObserver<F>> makeValueObserver(
    F&& creator) { __builtin_trap() /* STUB: not implemented */; }

template <typename F>
Observer<observer_detail::ResultOfUnwrapSharedPtr<F>> makeValueObserver(
    F&& creator) { __builtin_trap() /* STUB: not implemented */; }

} // namespace observer
} // namespace folly
