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

namespace folly {
namespace detail {

template <class I>
inline PolyVal<I>::PolyVal(PolyVal&& that) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <class I>
inline PolyVal<I>::PolyVal(PolyOrNonesuch const& that) { __builtin_trap() /* STUB: not implemented */; }

template <class I>
inline PolyVal<I>::~PolyVal() { __builtin_trap() /* STUB: not implemented */; }

template <class I>
inline Poly<I>& PolyVal<I>::operator=(PolyVal that) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <class I>
template <class T, std::enable_if_t<ModelsInterface<T, I>::value, int>>
inline PolyVal<I>::PolyVal(T&& t) { __builtin_trap() /* STUB: not implemented */; }

template <class I>
template <class I2, std::enable_if_t<ValueCompatible<I, I2>::value, int>>
inline PolyVal<I>::PolyVal(Poly<I2> that) { __builtin_trap() /* STUB: not implemented */; }

template <class I>
template <class T, std::enable_if_t<ModelsInterface<T, I>::value, int>>
inline Poly<I>& PolyVal<I>::operator=(T&& t) { __builtin_trap() /* STUB: not implemented */; }

template <class I>
template <class I2, std::enable_if_t<ValueCompatible<I, I2>::value, int>>
inline Poly<I>& PolyVal<I>::operator=(Poly<I2> that) { __builtin_trap() /* STUB: not implemented */; }

template <class I>
inline void PolyVal<I>::swap(Poly<I>& that) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <class I>
inline AddCvrefOf<PolyRoot<I>, I>& PolyRef<I>::_polyRoot_() const noexcept { __builtin_trap() /* STUB: not implemented */; }

template <class I>
constexpr RefType PolyRef<I>::refType() noexcept { return {}; }

template <class I>
template <class That, class I2>
inline PolyRef<I>::PolyRef(That&& that, Type<I2>) { __builtin_trap() /* STUB: not implemented */; }

template <class I>
inline PolyRef<I>::PolyRef(PolyRef const& that) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <class I>
inline Poly<I>& PolyRef<I>::operator=(PolyRef const& that) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <class I>
template <class T, std::enable_if_t<ModelsInterface<T, I>::value, int>>
inline PolyRef<I>::PolyRef(T&& t) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <class I>
template <
    class I2,
    std::enable_if_t<ReferenceCompatible<I, I2, I2&&>::value, int>>
inline PolyRef<I>::PolyRef(Poly<I2>&& that) noexcept(
    std::is_reference<I2>::value)
    : PolyRef{that, Type<I2>{}} { __builtin_trap() /* STUB: not implemented */; }

template <class I>
template <class T, std::enable_if_t<ModelsInterface<T, I>::value, int>>
inline Poly<I>& PolyRef<I>::operator=(T&& t) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <class I>
template <
    class I2,
    std::enable_if_t<ReferenceCompatible<I, I2, I2&&>::value, int>>
inline Poly<I>& PolyRef<I>::operator=(Poly<I2>&& that) noexcept(
    std::is_reference<I2>::value) { __builtin_trap() /* STUB: not implemented */; }

template <class I>
template <
    class I2,
    std::enable_if_t<ReferenceCompatible<I, I2, I2&>::value, int>>
inline Poly<I>& PolyRef<I>::operator=(Poly<I2>& that) noexcept(
    std::is_reference<I2>::value) { __builtin_trap() /* STUB: not implemented */; }

template <class I>
template <
    class I2,
    std::enable_if_t<ReferenceCompatible<I, I2, I2 const&>::value, int>>
inline Poly<I>& PolyRef<I>::operator=(Poly<I2> const& that) noexcept(
    std::is_reference<I2>::value) { __builtin_trap() /* STUB: not implemented */; }

template <class I>
inline void PolyRef<I>::swap(Poly<I>& that) noexcept { __builtin_trap() /* STUB: not implemented */; }

template <class I>
inline AddCvrefOf<PolyImpl<I>, I>& PolyRef<I>::get() const noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace detail
} // namespace folly
