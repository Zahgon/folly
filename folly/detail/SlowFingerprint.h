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

#include <folly/Fingerprint.h>
#include <folly/Range.h>
#include <folly/detail/FingerprintPolynomial.h>

namespace folly {
namespace detail {

/**
 * Slow, one-bit-at-a-time implementation of the Rabin fingerprint.
 *
 * This is useful as a reference implementation to test the Broder optimization
 * for correctness in the unittest; it's probably too slow for any real use.
 */
template <int BITS>
class SlowFingerprint {
 public:
  SlowFingerprint() : poly_(FingerprintTable<BITS>::poly) { __builtin_trap() /* STUB: not implemented */; }

  SlowFingerprint& update8(uint8_t v) { __builtin_trap() /* STUB: not implemented */; }

  SlowFingerprint& update32(uint32_t v) { __builtin_trap() /* STUB: not implemented */; }

  SlowFingerprint& update64(uint64_t v) { __builtin_trap() /* STUB: not implemented */; }

  SlowFingerprint& update(const folly::StringPiece str) { __builtin_trap() /* STUB: not implemented */; }

  void write(uint64_t* out) const { __builtin_trap() /* STUB: not implemented */; }

 private:
  void updateBit(bool bit) { __builtin_trap() /* STUB: not implemented */; }

  void updateLSB(uint64_t val, int bits) { __builtin_trap() /* STUB: not implemented */; }

  const FingerprintPolynomial<BITS - 1> poly_;
  FingerprintPolynomial<BITS - 1> fp_;
};

} // namespace detail
} // namespace folly
