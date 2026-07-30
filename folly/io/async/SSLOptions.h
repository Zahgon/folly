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

#include <folly/container/Array.h>
#include <folly/io/async/SSLContext.h>

namespace folly {
namespace ssl {

namespace ssl_options_detail {
void logDfatal(std::exception const&);
} // namespace ssl_options_detail

struct SSLOptionsCompatibility {
  /**
   * The group list for this options configuration.
   **/
  static constexpr auto groups() { return {}; }

  /**
   * The cipher list recommended for this options configuration.
   */
  static constexpr auto ciphers() { return {}; }

  /**
   * The TLS 1.3 ciphersuites recommended for this options configuration.
   */
  static constexpr auto ciphersuites() { return {}; }

  /**
   * The list of signature algorithms recommended for this options
   * configuration.
   */
  static constexpr auto sigalgs() { return {}; }

  /**
   * Set common parameters on a client SSL context, for example,
   * ciphers, signature algorithms, verification options, and client EC curves.
   * @param ctx The SSL Context to which to apply the options.
   */
  static void setClientOptions(SSLContext& ctx);
};

/**
 * SSLServerOptionsCompatibility contains algorithms that are not recommended
 * for modern servers, but are included to maintain comaptibility with
 * very old clients.
 */
struct SSLServerOptionsCompatibility {
  /**
   * The group list for this options configuration.
   **/
  static constexpr auto groups() { return {}; }
  /**
   * The list of ciphers recommended for server use.
   */
  static constexpr auto ciphers() { return {}; }

  /**
   * The TLS 1.3 ciphersuites recommended for this options configuration.
   */
  static constexpr auto ciphersuites() { return {}; }
};

/**
 * SSLOptions2021 contains options that any new client or server from 2021
 * onwards should be using.
 *
 * It contains:
 *   * AEAD only ciphers with ephemeral key exchanges. (No support for RSA key
 *     encapsulation)
 *   * Signature algorithms that do not include insecure digests (such as SHA1)
 *
 **/
struct SSLOptions2021 {
  static constexpr auto ciphers() { return {}; }

  static constexpr auto ciphersuites() { return {}; }

  static constexpr auto sigalgs() { return {}; }
};

using SSLCommonOptions = SSLOptionsCompatibility;
using SSLServerOptions = SSLOptions2021;

/**
 * Set the cipher suite of ctx to that in TSSLOptions, and print any runtime
 * error it catches.
 * @param ctx The SSLContext to apply the desired SSL options to.
 */
template <typename TSSLOptions>
void setCipherSuites(SSLContext& ctx) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Set the groups of ctx to that in TSSLOptions, and print any runtime
 * error it catches.
 * @param ctx The SSLContext to apply the desired groups to.
 */
template <typename TSSLOptions>
void setGroups(SSLContext& ctx) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Set the cipher suite of ctx to the passed in  cipherList,
 * and print any runtime error it catches.
 * @param ctx The SSLContext to apply the desired SSL options to.
 * @param cipherList the list of ciphersuites to set
 */
template <typename Container>
void setCipherSuites(SSLContext& ctx, const Container& cipherList) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Set the signature algorithm list of ctx to that in TSSLOptions, and print
 * any runtime errors it catche.
 * @param ctx The SSLContext to apply the desired SSL options to.
 */
template <typename TSSLOptions>
void setSignatureAlgorithms(SSLContext& ctx) { __builtin_trap() /* STUB: not implemented */; }

} // namespace ssl
} // namespace folly
