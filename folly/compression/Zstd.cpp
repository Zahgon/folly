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

#include <folly/compression/Zstd.h>

#if FOLLY_HAVE_LIBZSTD

#include <stdexcept>
#include <string>

#include <folly/Conv.h>
#include <folly/Range.h>
#include <folly/ScopeGuard.h>
#include <folly/compression/CompressionContextPoolSingletons.h>
#include <folly/compression/Utils.h>

static_assert(
    ZSTD_VERSION_NUMBER >= 10400,
    "zstd-1.4.0 is the minimum supported zstd version.");

using folly::compression::detail::dataStartsWithLE;
using folly::compression::detail::prefixToStringLE;

using namespace folly::compression::contexts;

namespace folly {
namespace compression {
namespace zstd {
namespace {

size_t zstdThrowIfError(size_t rc) { __builtin_trap() /* STUB: not implemented */; }

ZSTD_EndDirective zstdTranslateFlush(StreamCodec::FlushOp flush) { __builtin_trap() /* STUB: not implemented */; }

class ZSTDStreamCodec final : public StreamCodec {
 public:
  explicit ZSTDStreamCodec(Options options);

  std::vector<std::string> validPrefixes() const override;
  bool canUncompress(
      const IOBuf* data, Optional<uint64_t> uncompressedLength) const override;

 private:
  bool doNeedsUncompressedLength() const override;
  uint64_t doMaxCompressedLength(uint64_t uncompressedLength) const override;
  Optional<uint64_t> doGetUncompressedLength(
      IOBuf const* data, Optional<uint64_t> uncompressedLength) const override;

  void doResetStream() override;
  bool doCompressStream(
      ByteRange& input,
      MutableByteRange& output,
      StreamCodec::FlushOp flushOp) override;
  bool doUncompressStream(
      ByteRange& input,
      MutableByteRange& output,
      StreamCodec::FlushOp flushOp) override;

  void resetCCtx();
  void resetDCtx();

  Options options_;
  ZSTD_CCtx_Pool::Ref cctx_{getNULL_ZSTD_CCtx()};
  ZSTD_DCtx_Pool::Ref dctx_{getNULL_ZSTD_DCtx()};
};

constexpr uint32_t kZSTDMagicLE = 0xFD2FB528;

std::vector<std::string> ZSTDStreamCodec::validPrefixes() const { __builtin_trap() /* STUB: not implemented */; }

bool ZSTDStreamCodec::canUncompress(
    const IOBuf* data, Optional<uint64_t>) const { __builtin_trap() /* STUB: not implemented */; }

CodecType codecType(Options const& options) { __builtin_trap() /* STUB: not implemented */; }

ZSTDStreamCodec::ZSTDStreamCodec(Options options)
    : StreamCodec(codecType(options), options.level()),
      options_(std::move(options)) { __builtin_trap() /* STUB: not implemented */; }

bool ZSTDStreamCodec::doNeedsUncompressedLength() const { __builtin_trap() /* STUB: not implemented */; }

uint64_t ZSTDStreamCodec::doMaxCompressedLength(
    uint64_t uncompressedLength) const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> ZSTDStreamCodec::doGetUncompressedLength(
    IOBuf const* data, Optional<uint64_t> uncompressedLength) const { __builtin_trap() /* STUB: not implemented */; }

void ZSTDStreamCodec::doResetStream() { __builtin_trap() /* STUB: not implemented */; }

void ZSTDStreamCodec::resetCCtx() { __builtin_trap() /* STUB: not implemented */; }

bool ZSTDStreamCodec::doCompressStream(
    ByteRange& input, MutableByteRange& output, StreamCodec::FlushOp flushOp) { __builtin_trap() /* STUB: not implemented */; }

void ZSTDStreamCodec::resetDCtx() { __builtin_trap() /* STUB: not implemented */; }

bool ZSTDStreamCodec::doUncompressStream(
    ByteRange& input, MutableByteRange& output, StreamCodec::FlushOp) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

Options::Options(int level) : params_(ZSTD_createCCtxParams()), level_(level) { __builtin_trap() /* STUB: not implemented */; }

void Options::set(ZSTD_cParameter param, unsigned value) { __builtin_trap() /* STUB: not implemented */; }

/* static */ void Options::freeCCtxParams(ZSTD_CCtx_params* params) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<Codec> getCodec(Options options) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<StreamCodec> getStreamCodec(Options options) { __builtin_trap() /* STUB: not implemented */; }

} // namespace zstd
} // namespace compression
} // namespace folly

#endif
