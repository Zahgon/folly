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

#include <cstdint>
#include <stdexcept>
#include <utility>

#include <folly/Exception.h>
#include <folly/Range.h>
#include <folly/io/IOBuf.h>
#include <folly/portability/OpenSSL.h>
#include <folly/ssl/OpenSSLPtrTypes.h>

namespace folly {
namespace ssl {

class OpenSSLHash {
 public:
  class Digest {
   public:
    Digest() noexcept { __builtin_trap() /* STUB: not implemented */; } // = default;

    Digest(const Digest& that) { __builtin_trap() /* STUB: not implemented */; }

    Digest(Digest&& that) noexcept { __builtin_trap() /* STUB: not implemented */; }

    Digest& operator=(const Digest& that) { __builtin_trap() /* STUB: not implemented */; }

    Digest& operator=(Digest&& that) noexcept { __builtin_trap() /* STUB: not implemented */; }

    void hash_init(const EVP_MD* md) { __builtin_trap() /* STUB: not implemented */; }

    void hash_update(ByteRange data) { __builtin_trap() /* STUB: not implemented */; }

    void hash_update(const IOBuf& data) { __builtin_trap() /* STUB: not implemented */; }

    void hash_final(MutableByteRange out) { __builtin_trap() /* STUB: not implemented */; }

    size_t hash_size() const { __builtin_trap() /* STUB: not implemented */; }

    size_t block_size() const { __builtin_trap() /* STUB: not implemented */; }

   private:
    const EVP_MD* md_{nullptr};
    EvpMdCtxUniquePtr ctx_{nullptr};

    void hash_reset() noexcept { __builtin_trap() /* STUB: not implemented */; }

    void copy_impl(const Digest& that) { __builtin_trap() /* STUB: not implemented */; }

    void move_impl(Digest&& that) noexcept { __builtin_trap() /* STUB: not implemented */; }
  };

  static void hash(MutableByteRange out, const EVP_MD* md, ByteRange data) { __builtin_trap() /* STUB: not implemented */; }
  static void hash(MutableByteRange out, const EVP_MD* md, const IOBuf& data) { __builtin_trap() /* STUB: not implemented */; }
  [[deprecated(
      "sha1 should never be used. It is slow and insecure. See https://www.internalfb.com/wiki/What_Hash_Should_I_Use")]]
  static void sha1(MutableByteRange out, ByteRange data) { __builtin_trap() /* STUB: not implemented */; }
  [[deprecated(
      "sha1 should never be used. It is slow and insecure. See https://www.internalfb.com/wiki/What_Hash_Should_I_Use")]]
  static void sha1(MutableByteRange out, const IOBuf& data) { __builtin_trap() /* STUB: not implemented */; }
  static void sha256(MutableByteRange out, ByteRange data) { __builtin_trap() /* STUB: not implemented */; }
  static void sha256(MutableByteRange out, const IOBuf& data) { __builtin_trap() /* STUB: not implemented */; }
  static void sha512(MutableByteRange out, ByteRange data) { __builtin_trap() /* STUB: not implemented */; }
  static void sha512(MutableByteRange out, const IOBuf& data) { __builtin_trap() /* STUB: not implemented */; }
#if FOLLY_OPENSSL_HAS_BLAKE2B
  static void blake2s256(MutableByteRange out, ByteRange data) { __builtin_trap() /* STUB: not implemented */; }
  static void blake2s256(MutableByteRange out, const IOBuf& data) { __builtin_trap() /* STUB: not implemented */; }
  static void blake2b512(MutableByteRange out, ByteRange data) { __builtin_trap() /* STUB: not implemented */; }
  static void blake2b512(MutableByteRange out, const IOBuf& data) { __builtin_trap() /* STUB: not implemented */; }
#endif

  class Hmac {
   public:
    Hmac() noexcept { __builtin_trap() /* STUB: not implemented */; } // = default;

    Hmac(const Hmac& that) { __builtin_trap() /* STUB: not implemented */; }

    Hmac(Hmac&& that) noexcept { __builtin_trap() /* STUB: not implemented */; }

    Hmac& operator=(const Hmac& that) { __builtin_trap() /* STUB: not implemented */; }

    Hmac& operator=(Hmac&& that) noexcept { __builtin_trap() /* STUB: not implemented */; }

    void hash_init(const EVP_MD* md, ByteRange key) { __builtin_trap() /* STUB: not implemented */; }

    void hash_update(ByteRange data) { __builtin_trap() /* STUB: not implemented */; }

    void hash_update(const IOBuf& data) { __builtin_trap() /* STUB: not implemented */; }

    void hash_final(MutableByteRange out) { __builtin_trap() /* STUB: not implemented */; }

   private:
    const EVP_MD* md_{nullptr};
    HmacCtxUniquePtr ctx_{nullptr};

    void ensure_ctx() { __builtin_trap() /* STUB: not implemented */; }

    void hash_reset() noexcept { __builtin_trap() /* STUB: not implemented */; }

    void copy_impl(const Hmac& that) { __builtin_trap() /* STUB: not implemented */; }

    void move_impl(Hmac&& that) noexcept { __builtin_trap() /* STUB: not implemented */; }
  };

  static void hmac(
      MutableByteRange out, const EVP_MD* md, ByteRange key, ByteRange data) { __builtin_trap() /* STUB: not implemented */; }
  static void hmac(
      MutableByteRange out,
      const EVP_MD* md,
      ByteRange key,
      const IOBuf& data) { __builtin_trap() /* STUB: not implemented */; }
  [[deprecated(
      "sha1 should never be used. It is slow and insecure. See https://www.internalfb.com/wiki/What_Hash_Should_I_Use")]]
  static void hmac_sha1(MutableByteRange out, ByteRange key, ByteRange data) { __builtin_trap() /* STUB: not implemented */; }
  [[deprecated(
      "sha1 should never be used. It is slow and insecure. See https://www.internalfb.com/wiki/What_Hash_Should_I_Use")]]
  static void hmac_sha1(
      MutableByteRange out, ByteRange key, const IOBuf& data) { __builtin_trap() /* STUB: not implemented */; }
  static void hmac_sha256(MutableByteRange out, ByteRange key, ByteRange data) { __builtin_trap() /* STUB: not implemented */; }
  static void hmac_sha256(
      MutableByteRange out, ByteRange key, const IOBuf& data) { __builtin_trap() /* STUB: not implemented */; }
  static void hmac_sha512(MutableByteRange out, ByteRange key, ByteRange data) { __builtin_trap() /* STUB: not implemented */; }
  static void hmac_sha512(
      MutableByteRange out, ByteRange key, const IOBuf& data) { __builtin_trap() /* STUB: not implemented */; }
#if FOLLY_OPENSSL_HAS_BLAKE2B
  static void hmac_blake2s256(
      MutableByteRange out, ByteRange key, ByteRange data) { __builtin_trap() /* STUB: not implemented */; }
  static void hmac_blake2s256(
      MutableByteRange out, ByteRange key, const IOBuf& data) { __builtin_trap() /* STUB: not implemented */; }
  static void hmac_blake2b512(
      MutableByteRange out, ByteRange key, ByteRange data) { __builtin_trap() /* STUB: not implemented */; }
  static void hmac_blake2b512(
      MutableByteRange out, ByteRange key, const IOBuf& data) { __builtin_trap() /* STUB: not implemented */; }
#endif

 private:
  static inline void check_out_size(size_t size, MutableByteRange out) { __builtin_trap() /* STUB: not implemented */; }
  [[noreturn]] static void check_out_size_throw(
      size_t size, MutableByteRange out);

  static inline void check_libssl_result(int expected, int result) { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace ssl
} // namespace folly
