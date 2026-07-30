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

#include <folly/compression/Zlib.h>

#if FOLLY_HAVE_LIBZ

#include <folly/Conv.h>
#include <folly/Optional.h>
#include <folly/Range.h>
#include <folly/ScopeGuard.h>
#include <folly/compression/Compression.h>
#include <folly/compression/Utils.h>
#include <folly/io/Cursor.h>

using folly::compression::detail::dataStartsWithLE;
using folly::compression::detail::prefixToStringLE;

namespace folly {
namespace compression {
namespace zlib {

namespace {

bool isValidStrategy(int strategy) { __builtin_trap() /* STUB: not implemented */; }

int getWindowBits(Options::Format format, int windowSize) { __builtin_trap() /* STUB: not implemented */; }

CodecType getCodecType(Options options) { __builtin_trap() /* STUB: not implemented */; }

class ZlibStreamCodec final : public StreamCodec {
 public:
  static std::unique_ptr<Codec> createCodec(Options options, int level);
  static std::unique_ptr<StreamCodec> createStream(Options options, int level);

  explicit ZlibStreamCodec(Options options, int level);
  ~ZlibStreamCodec() override;

  std::vector<std::string> validPrefixes() const override;
  bool canUncompress(
      const IOBuf* data, Optional<uint64_t> uncompressedLength) const override;

 private:
  uint64_t doMaxCompressedLength(uint64_t uncompressedLength) const override;

  void doResetStream() override;
  bool doCompressStream(
      ByteRange& input,
      MutableByteRange& output,
      StreamCodec::FlushOp flush) override;
  bool doUncompressStream(
      ByteRange& input,
      MutableByteRange& output,
      StreamCodec::FlushOp flush) override;

  void resetDeflateStream();
  void resetInflateStream();

  Options options_;

  Optional<z_stream> deflateStream_{};
  Optional<z_stream> inflateStream_{};
  int level_;
  bool needReset_{true};
};
constexpr uint16_t kGZIPMagicLE = 0x8B1F;

std::vector<std::string> ZlibStreamCodec::validPrefixes() const { __builtin_trap() /* STUB: not implemented */; }

bool ZlibStreamCodec::canUncompress(
    const IOBuf* data, Optional<uint64_t>) const { __builtin_trap() /* STUB: not implemented */; }

uint64_t ZlibStreamCodec::doMaxCompressedLength(
    uint64_t uncompressedLength) const { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<Codec> ZlibStreamCodec::createCodec(
    Options options, int level) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<StreamCodec> ZlibStreamCodec::createStream(
    Options options, int level) { __builtin_trap() /* STUB: not implemented */; }

bool inBounds(int value, int low, int high) { __builtin_trap() /* STUB: not implemented */; }

int zlibConvertLevel(int level) { __builtin_trap() /* STUB: not implemented */; }

ZlibStreamCodec::ZlibStreamCodec(Options options, int level)
    : StreamCodec(
          getCodecType(options),
          zlibConvertLevel(level),
          getCodecType(options) == CodecType::GZIP ? "gzip" : "zlib"),
      level_(zlibConvertLevel(level)) { __builtin_trap() /* STUB: not implemented */; }

ZlibStreamCodec::~ZlibStreamCodec() { __builtin_trap() /* STUB: not implemented */; }

void ZlibStreamCodec::doResetStream() { __builtin_trap() /* STUB: not implemented */; }

void ZlibStreamCodec::resetDeflateStream() { __builtin_trap() /* STUB: not implemented */; }

void ZlibStreamCodec::resetInflateStream() { __builtin_trap() /* STUB: not implemented */; }

int zlibTranslateFlush(StreamCodec::FlushOp flush) { __builtin_trap() /* STUB: not implemented */; }

int zlibThrowOnError(int rc) { __builtin_trap() /* STUB: not implemented */; }

bool ZlibStreamCodec::doCompressStream(
    ByteRange& input, MutableByteRange& output, StreamCodec::FlushOp flush) { __builtin_trap() /* STUB: not implemented */; }

bool ZlibStreamCodec::doUncompressStream(
    ByteRange& input, MutableByteRange& output, StreamCodec::FlushOp flush) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

Options defaultGzipOptions() { __builtin_trap() /* STUB: not implemented */; }

Options defaultZlibOptions() { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<Codec> getCodec(Options options, int level) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<StreamCodec> getStreamCodec(Options options, int level) { __builtin_trap() /* STUB: not implemented */; }

} // namespace zlib
} // namespace compression
} // namespace folly

#endif // FOLLY_HAVE_LIBZ
