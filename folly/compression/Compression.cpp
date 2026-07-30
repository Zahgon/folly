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

#include <folly/compression/Compression.h>

#if FOLLY_HAVE_LIBLZ4
#include <lz4.h>
#include <lz4hc.h>
#if LZ4_VERSION_NUMBER >= 10301
#include <lz4frame.h>
#endif
#endif

#include <glog/logging.h>

#if FOLLY_HAVE_LIBSNAPPY
#include <snappy-sinksource.h>
#include <snappy.h>
#endif

#if FOLLY_HAVE_LIBZ
#include <folly/compression/Zlib.h>
#endif

#if FOLLY_HAVE_LIBLZMA
#include <lzma.h>
#endif

#if FOLLY_HAVE_LIBZSTD
#include <folly/compression/Zstd.h>
#endif

#if FOLLY_HAVE_LIBBZ2
#include <folly/portability/Windows.h>

#include <bzlib.h>
#endif

#include <algorithm>
#include <unordered_set>

#include <folly/Conv.h>
#include <folly/Memory.h>
#include <folly/Portability.h>
#include <folly/Random.h>
#include <folly/ScopeGuard.h>
#include <folly/Utility.h>
#include <folly/Varint.h>
#include <folly/compression/Utils.h>
#include <folly/io/Cursor.h>
#include <folly/lang/Bits.h>

using folly::compression::detail::dataStartsWithLE;
using folly::compression::detail::prefixToStringLE;

namespace folly {
namespace compression {

Codec::Codec(CodecType type, Optional<int> /* level */, StringPiece /* name */)
    : type_(type) { __builtin_trap() /* STUB: not implemented */; }

// Ensure consistent behavior in the nullptr case
std::unique_ptr<IOBuf> Codec::compress(const IOBuf* data) { __builtin_trap() /* STUB: not implemented */; }

std::string Codec::compress(const StringPiece data) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> Codec::uncompress(
    const IOBuf* data, Optional<uint64_t> uncompressedLength) { __builtin_trap() /* STUB: not implemented */; }

std::string Codec::uncompress(
    const StringPiece data, Optional<uint64_t> uncompressedLength) { __builtin_trap() /* STUB: not implemented */; }

bool Codec::needsUncompressedLength() const { __builtin_trap() /* STUB: not implemented */; }

uint64_t Codec::maxUncompressedLength() const { __builtin_trap() /* STUB: not implemented */; }

bool Codec::doNeedsUncompressedLength() const { __builtin_trap() /* STUB: not implemented */; }

uint64_t Codec::doMaxUncompressedLength() const { __builtin_trap() /* STUB: not implemented */; }

std::vector<std::string> Codec::validPrefixes() const { __builtin_trap() /* STUB: not implemented */; }

bool Codec::canUncompress(const IOBuf*, Optional<uint64_t>) const { __builtin_trap() /* STUB: not implemented */; }

bool Codec::canUncompress(
    StringPiece data, Optional<uint64_t> uncompressedLength) const { __builtin_trap() /* STUB: not implemented */; }

std::string Codec::doCompressString(const StringPiece data) { __builtin_trap() /* STUB: not implemented */; }

std::string Codec::doUncompressString(
    const StringPiece data, Optional<uint64_t> uncompressedLength) { __builtin_trap() /* STUB: not implemented */; }

uint64_t Codec::maxCompressedLength(uint64_t uncompressedLength) const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> Codec::getUncompressedLength(
    const folly::IOBuf* data, Optional<uint64_t> uncompressedLength) const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> Codec::getUncompressedLength(
    StringPiece data, Optional<uint64_t> uncompressedLength) const { __builtin_trap() /* STUB: not implemented */; }

Optional<uint64_t> Codec::doGetUncompressedLength(
    const folly::IOBuf*, Optional<uint64_t> uncompressedLength) const { __builtin_trap() /* STUB: not implemented */; }

bool StreamCodec::needsDataLength() const { __builtin_trap() /* STUB: not implemented */; }

bool StreamCodec::doNeedsDataLength() const { __builtin_trap() /* STUB: not implemented */; }

void StreamCodec::assertStateIs(State expected) const { __builtin_trap() /* STUB: not implemented */; }

void StreamCodec::resetStream(Optional<uint64_t> uncompressedLength) { __builtin_trap() /* STUB: not implemented */; }

bool StreamCodec::compressStream(
    ByteRange& input, MutableByteRange& output, StreamCodec::FlushOp flushOp) { __builtin_trap() /* STUB: not implemented */; }

bool StreamCodec::uncompressStream(
    ByteRange& input, MutableByteRange& output, StreamCodec::FlushOp flushOp) { __builtin_trap() /* STUB: not implemented */; }

static std::unique_ptr<IOBuf> addOutputBuffer(
    MutableByteRange& output, uint64_t size) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> StreamCodec::doCompress(IOBuf const* data) { __builtin_trap() /* STUB: not implemented */; }

static uint64_t computeBufferLength(
    uint64_t const compressedLength, uint64_t const blockSize) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> StreamCodec::doUncompress(
    IOBuf const* data, Optional<uint64_t> uncompressedLength) { __builtin_trap() /* STUB: not implemented */; }

namespace {

/**
 * No compression
 */
class NoCompressionCodec final : public Codec {
 public:
  static std::unique_ptr<Codec> create(int level, CodecType type);
  explicit NoCompressionCodec(int level, CodecType type);

 private:
  uint64_t doMaxCompressedLength(uint64_t uncompressedLength) const override;
  std::unique_ptr<IOBuf> doCompress(const IOBuf* data) override;
  std::unique_ptr<IOBuf> doUncompress(
      const IOBuf* data, Optional<uint64_t> uncompressedLength) override;
};

std::unique_ptr<Codec> NoCompressionCodec::create(int level, CodecType type) { __builtin_trap() /* STUB: not implemented */; }

NoCompressionCodec::NoCompressionCodec(int level, CodecType type)
    : Codec(type) { __builtin_trap() /* STUB: not implemented */; }

uint64_t NoCompressionCodec::doMaxCompressedLength(
    uint64_t uncompressedLength) const { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> NoCompressionCodec::doCompress(const IOBuf* data) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> NoCompressionCodec::doUncompress(
    const IOBuf* data, Optional<uint64_t> uncompressedLength) { __builtin_trap() /* STUB: not implemented */; }

#if (FOLLY_HAVE_LIBLZ4 || FOLLY_HAVE_LIBLZMA)

void encodeVarintToIOBuf(uint64_t val, folly::IOBuf* out) { __builtin_trap() /* STUB: not implemented */; }

inline uint64_t decodeVarintFromCursor(folly::io::Cursor& cursor) { __builtin_trap() /* STUB: not implemented */; }

#endif // FOLLY_HAVE_LIBLZ4 || FOLLY_HAVE_LIBLZMA

#if FOLLY_HAVE_LIBLZ4

#if LZ4_VERSION_NUMBER >= 10802 && defined(LZ4_STATIC_LINKING_ONLY) && \
    defined(LZ4_HC_STATIC_LINKING_ONLY) && !defined(FOLLY_USE_LZ4_FAST_RESET)
#define FOLLY_USE_LZ4_FAST_RESET 1
#endif

#if FOLLY_USE_LZ4_FAST_RESET
void lz4_stream_t_deleter(LZ4_stream_t* ctx) { __builtin_trap() /* STUB: not implemented */; }

void lz4_streamhc_t_deleter(LZ4_streamHC_t* ctx) { __builtin_trap() /* STUB: not implemented */; }
#endif

/**
 * LZ4 compression
 */
class LZ4Codec final : public Codec {
 public:
  static std::unique_ptr<Codec> create(int level, CodecType type);
  explicit LZ4Codec(int level, CodecType type);

 private:
  bool doNeedsUncompressedLength() const override;
  uint64_t doMaxUncompressedLength() const override;
  uint64_t doMaxCompressedLength(uint64_t uncompressedLength) const override;

  bool encodeSize() const { __builtin_trap() /* STUB: not implemented */; }

  std::unique_ptr<IOBuf> doCompress(const IOBuf* data) override;
  std::unique_ptr<IOBuf> doUncompress(
      const IOBuf* data, Optional<uint64_t> uncompressedLength) override;

#if FOLLY_USE_LZ4_FAST_RESET
  std::unique_ptr<
      LZ4_stream_t,
      folly::static_function_deleter<LZ4_stream_t, lz4_stream_t_deleter>>
      ctx;
  std::unique_ptr<
      LZ4_streamHC_t,
      folly::static_function_deleter<LZ4_streamHC_t, lz4_streamhc_t_deleter>>
      hcctx;
#endif

  bool highCompression_;
};

std::unique_ptr<Codec> LZ4Codec::create(int level, CodecType type) { __builtin_trap() /* STUB: not implemented */; }

int lz4ConvertLevel(int level) { __builtin_trap() /* STUB: not implemented */; }

LZ4Codec::LZ4Codec(int level, CodecType type)
    : Codec(type, lz4ConvertLevel(level)),
      highCompression_(lz4ConvertLevel(level) > 1) { __builtin_trap() /* STUB: not implemented */; }

bool LZ4Codec::doNeedsUncompressedLength() const { __builtin_trap() /* STUB: not implemented */; }

// The value comes from lz4.h in lz4-r117, but older versions of lz4 don't
// define LZ4_MAX_INPUT_SIZE (even though the max size is the same), so do it
// here.
#ifndef LZ4_MAX_INPUT_SIZE
#define LZ4_MAX_INPUT_SIZE 0x7E000000
#endif

uint64_t LZ4Codec::doMaxUncompressedLength() const { __builtin_trap() /* STUB: not implemented */; }

uint64_t LZ4Codec::doMaxCompressedLength(uint64_t uncompressedLength) const { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> LZ4Codec::doCompress(const IOBuf* data) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> LZ4Codec::doUncompress(
    const IOBuf* data, Optional<uint64_t> uncompressedLength) { __builtin_trap() /* STUB: not implemented */; }

#if LZ4_VERSION_NUMBER >= 10301

class LZ4FrameCodec final : public Codec {
 public:
  static std::unique_ptr<Codec> create(int level, CodecType type);
  explicit LZ4FrameCodec(int level, CodecType type);
  ~LZ4FrameCodec() override;

  std::vector<std::string> validPrefixes() const override;
  bool canUncompress(
      const IOBuf* data, Optional<uint64_t> uncompressedLength) const override;

 private:
  uint64_t doMaxCompressedLength(uint64_t uncompressedLength) const override;

  std::unique_ptr<IOBuf> doCompress(const IOBuf* data) override;
  std::unique_ptr<IOBuf> doUncompress(
      const IOBuf* data, Optional<uint64_t> uncompressedLength) override;

  // Reset the dctx_ if it is dirty or null.
  void resetDCtx();

  int level_;
#if FOLLY_USE_LZ4_FAST_RESET
  LZ4F_compressionContext_t cctx_{nullptr};
#endif
  LZ4F_decompressionContext_t dctx_{nullptr};
  bool dirty_{false};
};

/* static */ std::unique_ptr<Codec> LZ4FrameCodec::create(
    int level, CodecType type) { __builtin_trap() /* STUB: not implemented */; }

constexpr uint32_t kLZ4FrameMagicLE = 0x184D2204;

std::vector<std::string> LZ4FrameCodec::validPrefixes() const { __builtin_trap() /* STUB: not implemented */; }

bool LZ4FrameCodec::canUncompress(const IOBuf* data, Optional<uint64_t>) const { __builtin_trap() /* STUB: not implemented */; }

uint64_t LZ4FrameCodec::doMaxCompressedLength(
    uint64_t uncompressedLength) const { __builtin_trap() /* STUB: not implemented */; }

size_t lz4FrameThrowOnError(size_t code) { __builtin_trap() /* STUB: not implemented */; }

void LZ4FrameCodec::resetDCtx() { __builtin_trap() /* STUB: not implemented */; }

int lz4fConvertLevel(int level) { __builtin_trap() /* STUB: not implemented */; }

LZ4FrameCodec::LZ4FrameCodec(int level, CodecType type)
    : Codec(type, lz4fConvertLevel(level)), level_(lz4fConvertLevel(level)) { __builtin_trap() /* STUB: not implemented */; }

LZ4FrameCodec::~LZ4FrameCodec() { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> LZ4FrameCodec::doCompress(const IOBuf* data) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> LZ4FrameCodec::doUncompress(
    const IOBuf* data, Optional<uint64_t> uncompressedLength) { __builtin_trap() /* STUB: not implemented */; }

#endif // LZ4_VERSION_NUMBER >= 10301
#endif // FOLLY_HAVE_LIBLZ4

#if FOLLY_HAVE_LIBSNAPPY

/**
 * Snappy compression
 */

/**
 * Implementation of snappy::Source that reads from a IOBuf chain.
 */
class IOBufSnappySource final : public snappy::Source {
 public:
  explicit IOBufSnappySource(const IOBuf* data);
  size_t Available() const override;
  const char* Peek(size_t* len) override;
  void Skip(size_t n) override;

 private:
  size_t available_;
  io::Cursor cursor_;
};

IOBufSnappySource::IOBufSnappySource(const IOBuf* data)
    : available_(data->computeChainDataLength()), cursor_(data) { __builtin_trap() /* STUB: not implemented */; }

size_t IOBufSnappySource::Available() const { __builtin_trap() /* STUB: not implemented */; }

const char* IOBufSnappySource::Peek(size_t* len) { __builtin_trap() /* STUB: not implemented */; }

void IOBufSnappySource::Skip(size_t n) { __builtin_trap() /* STUB: not implemented */; }

class SnappyCodec final : public Codec {
 public:
  static std::unique_ptr<Codec> create(int level, CodecType type);
  explicit SnappyCodec(int level, CodecType type);

 private:
  uint64_t doMaxUncompressedLength() const override;
  uint64_t doMaxCompressedLength(uint64_t uncompressedLength) const override;
  std::unique_ptr<IOBuf> doCompress(const IOBuf* data) override;
  std::unique_ptr<IOBuf> doUncompress(
      const IOBuf* data, Optional<uint64_t> uncompressedLength) override;
  folly::Optional<uint64_t> doGetUncompressedLength(
      const folly::IOBuf* data,
      folly::Optional<uint64_t> uncompressedLength) const override;
};

std::unique_ptr<Codec> SnappyCodec::create(int level, CodecType type) { __builtin_trap() /* STUB: not implemented */; }

SnappyCodec::SnappyCodec(int level, CodecType type) : Codec(type) { __builtin_trap() /* STUB: not implemented */; }

uint64_t SnappyCodec::doMaxUncompressedLength() const { __builtin_trap() /* STUB: not implemented */; }

uint64_t SnappyCodec::doMaxCompressedLength(uint64_t uncompressedLength) const { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> SnappyCodec::doCompress(const IOBuf* data) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> SnappyCodec::doUncompress(
    const IOBuf* data, Optional<uint64_t> uncompressedLength) { __builtin_trap() /* STUB: not implemented */; }

folly::Optional<uint64_t> SnappyCodec::doGetUncompressedLength(
    const folly::IOBuf* data,
    folly::Optional<uint64_t> uncompressedLength) const { __builtin_trap() /* STUB: not implemented */; }

#endif // FOLLY_HAVE_LIBSNAPPY

#if FOLLY_HAVE_LIBLZMA

/**
 * LZMA2 compression
 */
class LZMA2StreamCodec final : public StreamCodec {
 public:
  static std::unique_ptr<Codec> createCodec(int level, CodecType type);
  static std::unique_ptr<StreamCodec> createStream(int level, CodecType type);
  explicit LZMA2StreamCodec(int level, CodecType type);
  ~LZMA2StreamCodec() override;

  std::vector<std::string> validPrefixes() const override;
  bool canUncompress(
      const IOBuf* data, Optional<uint64_t> uncompressedLength) const override;

 private:
  bool doNeedsDataLength() const override;
  uint64_t doMaxUncompressedLength() const override;
  uint64_t doMaxCompressedLength(uint64_t uncompressedLength) const override;

  bool encodeSize() const { __builtin_trap() /* STUB: not implemented */; }

  void doResetStream() override;
  bool doCompressStream(
      ByteRange& input,
      MutableByteRange& output,
      StreamCodec::FlushOp flushOp) override;
  bool doUncompressStream(
      ByteRange& input,
      MutableByteRange& output,
      StreamCodec::FlushOp flushOp) override;

  void resetCStream();
  void resetDStream();

  bool decodeAndCheckVarint(ByteRange& input);
  bool flushVarintBuffer(MutableByteRange& output);

  Optional<lzma_stream> cstream_{};
  Optional<lzma_stream> dstream_{};

  std::array<uint8_t, kMaxVarintLength64> varintBuffer_;
  ByteRange varintToEncode_;
  size_t varintBufferPos_{0};

  int level_;
  bool needReset_{true};
  bool needDecodeSize_{false};
};

constexpr uint64_t kLZMA2MagicLE = 0x005A587A37FD;
constexpr unsigned kLZMA2MagicBytes = 6;

std::vector<std::string> LZMA2StreamCodec::validPrefixes() const { __builtin_trap() /* STUB: not implemented */; }

bool LZMA2StreamCodec::doNeedsDataLength() const { __builtin_trap() /* STUB: not implemented */; }

bool LZMA2StreamCodec::canUncompress(
    const IOBuf* data, Optional<uint64_t>) const { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<Codec> LZMA2StreamCodec::createCodec(
    int level, CodecType type) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<StreamCodec> LZMA2StreamCodec::createStream(
    int level, CodecType type) { __builtin_trap() /* STUB: not implemented */; }

LZMA2StreamCodec::LZMA2StreamCodec(int level, CodecType type)
    : StreamCodec(type) { __builtin_trap() /* STUB: not implemented */; }

LZMA2StreamCodec::~LZMA2StreamCodec() { __builtin_trap() /* STUB: not implemented */; }

uint64_t LZMA2StreamCodec::doMaxUncompressedLength() const { __builtin_trap() /* STUB: not implemented */; }

uint64_t LZMA2StreamCodec::doMaxCompressedLength(
    uint64_t uncompressedLength) const { __builtin_trap() /* STUB: not implemented */; }

void LZMA2StreamCodec::doResetStream() { __builtin_trap() /* STUB: not implemented */; }

void LZMA2StreamCodec::resetCStream() { __builtin_trap() /* STUB: not implemented */; }

void LZMA2StreamCodec::resetDStream() { __builtin_trap() /* STUB: not implemented */; }

FOLLY_PUSH_WARNING
FOLLY_GNU_DISABLE_WARNING("-Wswitch-enum")
lzma_ret lzmaThrowOnError(lzma_ret const rc) { __builtin_trap() /* STUB: not implemented */; }
FOLLY_POP_WARNING

lzma_action lzmaTranslateFlush(StreamCodec::FlushOp flush) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Flushes the varint buffer.
 * Advances output by the number of bytes written.
 * Returns true when flushing is complete.
 */
bool LZMA2StreamCodec::flushVarintBuffer(MutableByteRange& output) { __builtin_trap() /* STUB: not implemented */; }

bool LZMA2StreamCodec::doCompressStream(
    ByteRange& input, MutableByteRange& output, StreamCodec::FlushOp flushOp) { __builtin_trap() /* STUB: not implemented */; }

/**
 * Attempts to decode a varint from input.
 * The function advances input by the number of bytes read.
 *
 * If there are too many bytes and the varint is not valid, throw a
 * runtime_error.
 *
 * If the uncompressed length was provided and a decoded varint does not match
 * the provided length, throw a runtime_error.
 *
 * Returns true if the varint was successfully decoded and matches the
 * uncompressed length if provided, and false if more bytes are needed.
 */
bool LZMA2StreamCodec::decodeAndCheckVarint(ByteRange& input) { __builtin_trap() /* STUB: not implemented */; }

bool LZMA2StreamCodec::doUncompressStream(
    ByteRange& input, MutableByteRange& output, StreamCodec::FlushOp flushOp) { __builtin_trap() /* STUB: not implemented */; }
#endif // FOLLY_HAVE_LIBLZMA

#if FOLLY_HAVE_LIBZSTD

} // namespace

int zstdConvertLevel(int level) { __builtin_trap() /* STUB: not implemented */; }

namespace {

int zstdFastConvertLevel(int level) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<Codec> getZstdCodec(int level, CodecType type) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<StreamCodec> getZstdStreamCodec(int level, CodecType type) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<Codec> getZstdFastCodec(int level, CodecType type) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<StreamCodec> getZstdFastStreamCodec(int level, CodecType type) { __builtin_trap() /* STUB: not implemented */; }

#endif // FOLLY_HAVE_LIBZSTD

#if FOLLY_HAVE_LIBBZ2

class Bzip2StreamCodec final : public StreamCodec {
 public:
  static std::unique_ptr<Codec> createCodec(int level, CodecType type);
  static std::unique_ptr<StreamCodec> createStream(int level, CodecType type);
  explicit Bzip2StreamCodec(int level, CodecType type);

  ~Bzip2StreamCodec() override;

  std::vector<std::string> validPrefixes() const override;
  bool canUncompress(
      IOBuf const* data, Optional<uint64_t> uncompressedLength) const override;

 private:
  uint64_t doMaxCompressedLength(uint64_t uncompressedLength) const override;

  void doResetStream() override;
  bool doCompressStream(
      ByteRange& input,
      MutableByteRange& output,
      StreamCodec::FlushOp flushOp) override;
  bool doUncompressStream(
      ByteRange& input,
      MutableByteRange& output,
      StreamCodec::FlushOp flushOp) override;

  void resetCStream();
  void resetDStream();

  Optional<bz_stream> cstream_{};
  Optional<bz_stream> dstream_{};

  int level_;
  bool needReset_{true};
};

/* static */ std::unique_ptr<Codec> Bzip2StreamCodec::createCodec(
    int level, CodecType type) { __builtin_trap() /* STUB: not implemented */; }

/* static */ std::unique_ptr<StreamCodec> Bzip2StreamCodec::createStream(
    int level, CodecType type) { __builtin_trap() /* STUB: not implemented */; }

Bzip2StreamCodec::Bzip2StreamCodec(int level, CodecType type)
    : StreamCodec(type) { __builtin_trap() /* STUB: not implemented */; }

uint32_t constexpr kBzip2MagicLE = 0x685a42;
uint64_t constexpr kBzip2MagicBytes = 3;

std::vector<std::string> Bzip2StreamCodec::validPrefixes() const { __builtin_trap() /* STUB: not implemented */; }

bool Bzip2StreamCodec::canUncompress(
    IOBuf const* data, Optional<uint64_t>) const { __builtin_trap() /* STUB: not implemented */; }

uint64_t Bzip2StreamCodec::doMaxCompressedLength(
    uint64_t uncompressedLength) const { __builtin_trap() /* STUB: not implemented */; }

bz_stream createBzStream() { __builtin_trap() /* STUB: not implemented */; }

// Throws on error condition, otherwise returns the code.
int bzCheck(int const rc) { __builtin_trap() /* STUB: not implemented */; }

Bzip2StreamCodec::~Bzip2StreamCodec() { __builtin_trap() /* STUB: not implemented */; }

void Bzip2StreamCodec::doResetStream() { __builtin_trap() /* STUB: not implemented */; }

void Bzip2StreamCodec::resetCStream() { __builtin_trap() /* STUB: not implemented */; }

int bzip2TranslateFlush(StreamCodec::FlushOp flushOp) { __builtin_trap() /* STUB: not implemented */; }

bool Bzip2StreamCodec::doCompressStream(
    ByteRange& input, MutableByteRange& output, StreamCodec::FlushOp flushOp) { __builtin_trap() /* STUB: not implemented */; }

void Bzip2StreamCodec::resetDStream() { __builtin_trap() /* STUB: not implemented */; }

bool Bzip2StreamCodec::doUncompressStream(
    ByteRange& input, MutableByteRange& output, StreamCodec::FlushOp flushOp) { __builtin_trap() /* STUB: not implemented */; }

#endif // FOLLY_HAVE_LIBBZ2

#if FOLLY_HAVE_LIBZ

zlib::Options getZlibOptions(CodecType type) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<Codec> getZlibCodec(int level, CodecType type) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<StreamCodec> getZlibStreamCodec(int level, CodecType type) { __builtin_trap() /* STUB: not implemented */; }

#endif // FOLLY_HAVE_LIBZ

/**
 * Automatic decompression
 */
class AutomaticCodec final : public Codec {
 public:
  static std::unique_ptr<Codec> create(
      std::vector<std::unique_ptr<Codec>> customCodecs,
      std::unique_ptr<Codec> terminalCodec);
  explicit AutomaticCodec(
      std::vector<std::unique_ptr<Codec>> customCodecs,
      std::unique_ptr<Codec> terminalCodec);

  std::vector<std::string> validPrefixes() const override;
  bool canUncompress(
      const IOBuf* data, Optional<uint64_t> uncompressedLength) const override;

 private:
  bool doNeedsUncompressedLength() const override;
  uint64_t doMaxUncompressedLength() const override;

  uint64_t doMaxCompressedLength(uint64_t) const override { __builtin_trap() /* STUB: not implemented */; }
  std::unique_ptr<IOBuf> doCompress(const IOBuf*) override { __builtin_trap() /* STUB: not implemented */; }
  std::unique_ptr<IOBuf> doUncompress(
      const IOBuf* data, Optional<uint64_t> uncompressedLength) override;

  void addCodecIfSupported(CodecType type);

  // Throws iff the codecs aren't compatible (very slow)
  void checkCompatibleCodecs() const;

  std::vector<std::unique_ptr<Codec>> codecs_;
  std::unique_ptr<Codec> terminalCodec_;
  bool needsUncompressedLength_;
  uint64_t maxUncompressedLength_;
};

std::vector<std::string> AutomaticCodec::validPrefixes() const { __builtin_trap() /* STUB: not implemented */; }

bool AutomaticCodec::canUncompress(
    const IOBuf* data, Optional<uint64_t> uncompressedLength) const { __builtin_trap() /* STUB: not implemented */; }

void AutomaticCodec::addCodecIfSupported(CodecType type) { __builtin_trap() /* STUB: not implemented */; }

/* static */ std::unique_ptr<Codec> AutomaticCodec::create(
    std::vector<std::unique_ptr<Codec>> customCodecs,
    std::unique_ptr<Codec> terminalCodec) { __builtin_trap() /* STUB: not implemented */; }

AutomaticCodec::AutomaticCodec(
    std::vector<std::unique_ptr<Codec>> customCodecs,
    std::unique_ptr<Codec> terminalCodec)
    : Codec(CodecType::USER_DEFINED, folly::none, "auto"),
      codecs_(std::move(customCodecs)),
      terminalCodec_(std::move(terminalCodec)) {
  // Fastest -> slowest
  std::array<CodecType, 6> defaultTypes{{
      CodecType::LZ4_FRAME,
      CodecType::ZSTD,
      CodecType::ZLIB,
      CodecType::GZIP,
      CodecType::LZMA2,
      CodecType::BZIP2,
  }};

  for (auto type : defaultTypes) {
    addCodecIfSupported(type);
  }

  if (kIsDebug) {
    checkCompatibleCodecs();
  }

  // Check that none of the codecs are null
  DCHECK(
      std::none_of(
          codecs_.begin(),
          codecs_.end(),
          [](std::unique_ptr<Codec> const& codec) {
            return codec == nullptr;
          }));

  // Check that the terminal codec's type is not duplicated (with the exception
  // of USER_DEFINED).
  if (terminalCodec_) {
    DCHECK(
        std::none_of(
            codecs_.begin(),
            codecs_.end(),
            [&](std::unique_ptr<Codec> const& codec) {
              return codec->type() != CodecType::USER_DEFINED &&
                  codec->type() == terminalCodec_->type();
            }));
  }

  bool const terminalNeedsUncompressedLength =
      terminalCodec_ && terminalCodec_->needsUncompressedLength();
  needsUncompressedLength_ =
      std::any_of(
          codecs_.begin(),
          codecs_.end(),
          [](std::unique_ptr<Codec> const& codec) {
            return codec->needsUncompressedLength();
          }) ||
      terminalNeedsUncompressedLength;

  const auto it = std::max_element(
      codecs_.begin(),
      codecs_.end(),
      [](std::unique_ptr<Codec> const& lhs, std::unique_ptr<Codec> const& rhs) {
        return lhs->maxUncompressedLength() < rhs->maxUncompressedLength();
      });
  DCHECK(it != codecs_.end());
  auto const terminalMaxUncompressedLength =
      terminalCodec_ ? terminalCodec_->maxUncompressedLength() : 0;
  maxUncompressedLength_ =
      std::max((*it)->maxUncompressedLength(), terminalMaxUncompressedLength);
}

void AutomaticCodec::checkCompatibleCodecs() const { __builtin_trap() /* STUB: not implemented */; }

bool AutomaticCodec::doNeedsUncompressedLength() const { __builtin_trap() /* STUB: not implemented */; }

uint64_t AutomaticCodec::doMaxUncompressedLength() const { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<IOBuf> AutomaticCodec::doUncompress(
    const IOBuf* data, Optional<uint64_t> uncompressedLength) { __builtin_trap() /* STUB: not implemented */; }

using CodecFactory = std::unique_ptr<Codec> (*)(int, CodecType);
using StreamCodecFactory = std::unique_ptr<StreamCodec> (*)(int, CodecType);
struct Factory {
  CodecFactory codec;
  StreamCodecFactory stream;
};

constexpr Factory codecFactories[static_cast<size_t>(
    CodecType::NUM_CODEC_TYPES)] = {
    {}, // USER_DEFINED
    {NoCompressionCodec::create, nullptr},

#if FOLLY_HAVE_LIBLZ4
    {LZ4Codec::create, nullptr},
#else
    {},
#endif

#if FOLLY_HAVE_LIBSNAPPY
    {SnappyCodec::create, nullptr},
#else
    {},
#endif

#if FOLLY_HAVE_LIBZ
    {getZlibCodec, getZlibStreamCodec},
#else
    {},
#endif

#if FOLLY_HAVE_LIBLZ4
    {LZ4Codec::create, nullptr},
#else
    {},
#endif

#if FOLLY_HAVE_LIBLZMA
    {LZMA2StreamCodec::createCodec, LZMA2StreamCodec::createStream},
    {LZMA2StreamCodec::createCodec, LZMA2StreamCodec::createStream},
#else
    {},
    {},
#endif

#if FOLLY_HAVE_LIBZSTD
    {getZstdCodec, getZstdStreamCodec},
#else
    {},
#endif

#if FOLLY_HAVE_LIBZ
    {getZlibCodec, getZlibStreamCodec},
#else
    {},
#endif

#if (FOLLY_HAVE_LIBLZ4 && LZ4_VERSION_NUMBER >= 10301)
    {LZ4FrameCodec::create, nullptr},
#else
    {},
#endif

#if FOLLY_HAVE_LIBBZ2
    {Bzip2StreamCodec::createCodec, Bzip2StreamCodec::createStream},
#else
    {},
#endif

#if FOLLY_HAVE_LIBZSTD
    {getZstdFastCodec, getZstdFastStreamCodec},
#else
    {},
#endif
};

Factory const& getFactory(CodecType type) { __builtin_trap() /* STUB: not implemented */; }
} // namespace

bool hasCodec(CodecType type) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<Codec> getCodec(CodecType type, int level) { __builtin_trap() /* STUB: not implemented */; }

bool hasStreamCodec(CodecType type) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<StreamCodec> getStreamCodec(CodecType type, int level) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<Codec> getAutoUncompressionCodec(
    std::vector<std::unique_ptr<Codec>> customCodecs,
    std::unique_ptr<Codec> terminalCodec) { __builtin_trap() /* STUB: not implemented */; }
} // namespace compression
} // namespace folly
