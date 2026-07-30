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

#ifndef FOLLY_GEN_PARALLEL_H_
#error This file may only be included from folly/gen/Parallel.h
#endif

#include <atomic>
#include <thread>
#include <vector>

#include <folly/MPMCQueue.h>
#include <folly/ScopeGuard.h>
#include <folly/synchronization/EventCount.h>

namespace folly {
namespace gen {
namespace detail {

template <typename T>
class ClosableMPMCQueue {
  MPMCQueue<T> queue_;
  std::atomic<size_t> producers_{0};
  std::atomic<size_t> consumers_{0};
  folly::EventCount wakeProducer_;
  folly::EventCount wakeConsumer_;

 public:
  explicit ClosableMPMCQueue(size_t capacity) : queue_(capacity) { __builtin_trap() /* STUB: not implemented */; }

  ~ClosableMPMCQueue() { __builtin_trap() /* STUB: not implemented */; }

  void openProducer() { __builtin_trap() /* STUB: not implemented */; }
  void openConsumer() { __builtin_trap() /* STUB: not implemented */; }

  void closeInputProducer() { __builtin_trap() /* STUB: not implemented */; }

  void closeOutputConsumer() { __builtin_trap() /* STUB: not implemented */; }

  size_t producers() const { __builtin_trap() /* STUB: not implemented */; }

  size_t consumers() const { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Args>
  bool writeUnlessFull(Args&&... args) noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename... Args>
  bool writeUnlessClosed(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

  bool readUnlessEmpty(T& out) { __builtin_trap() /* STUB: not implemented */; }

  bool readUnlessClosed(T& out) { __builtin_trap() /* STUB: not implemented */; }
};

template <class Sink>
class Sub : public Operator<Sub<Sink>> {
  Sink sink_;

 public:
  explicit Sub(Sink sink) : sink_(sink) { __builtin_trap() /* STUB: not implemented */; }

  template <
      class Value,
      class Source,
      class Result =
          decltype(std::declval<Sink>().compose(std::declval<Source>())),
      class Just = SingleCopy<typename std::decay<Result>::type>>
  Just compose(const GenImpl<Value, Source>& source) const { __builtin_trap() /* STUB: not implemented */; }
};

template <class Ops>
class Parallel : public Operator<Parallel<Ops>> {
  Ops ops_;
  size_t threads_;

 public:
  Parallel(Ops ops, size_t threads) : ops_(std::move(ops)), threads_(threads) { __builtin_trap() /* STUB: not implemented */; }

  template <
      class Input,
      class Source,
      class InputDecayed = typename std::decay<Input>::type,
      class Composed =
          decltype(std::declval<Ops>().compose(Empty<InputDecayed&&>())),
      class Output = typename Composed::ValueType,
      class OutputDecayed = typename std::decay<Output>::type>
  class Generator
      : public GenImpl<
            OutputDecayed&&,
            Generator<
                Input,
                Source,
                InputDecayed,
                Composed,
                Output,
                OutputDecayed>> {
    Source source_;
    Ops ops_;
    size_t threads_;

    using InQueue = ClosableMPMCQueue<InputDecayed>;
    using OutQueue = ClosableMPMCQueue<OutputDecayed>;

    class Puller : public GenImpl<InputDecayed&&, Puller> {
      InQueue* queue_;

     public:
      explicit Puller(InQueue* queue) : queue_(queue) { __builtin_trap() /* STUB: not implemented */; }

      template <class Handler>
      bool apply(Handler&& handler) const { __builtin_trap() /* STUB: not implemented */; }

      template <class Body>
      void foreach(Body&& body) const { __builtin_trap() /* STUB: not implemented */; }
    };

    template <bool all = false>
    class Pusher : public Operator<Pusher<all>> {
      OutQueue* queue_;

     public:
      explicit Pusher(OutQueue* queue) : queue_(queue) { __builtin_trap() /* STUB: not implemented */; }

      template <class Value, class InnerSource>
      void compose(const GenImpl<Value, InnerSource>& source) const { __builtin_trap() /* STUB: not implemented */; }
    };

    template <bool all = false>
    class Executor {
      InQueue inQueue_;
      OutQueue outQueue_;
      Puller puller_;
      Pusher<all> pusher_;
      std::vector<std::thread> workers_;
      const Ops* ops_;

      void work() { puller_ | *ops_ | pusher_; }

     public:
      Executor(size_t threads, const Ops* ops)
          : inQueue_(threads * 4),
            outQueue_(threads * 4),
            puller_(&inQueue_),
            pusher_(&outQueue_),
            ops_(ops) {
        inQueue_.openProducer();
        outQueue_.openConsumer();
        for (size_t t = 0; t < threads; ++t) {
          inQueue_.openConsumer();
          outQueue_.openProducer();
          workers_.emplace_back([this] {
            SCOPE_EXIT {
              inQueue_.closeOutputConsumer();
              outQueue_.closeInputProducer();
            };
            this->work();
          });
        }
      }

      ~Executor() { __builtin_trap() /* STUB: not implemented */; }

      void closeInputProducer() { __builtin_trap() /* STUB: not implemented */; }

      void closeOutputConsumer() { __builtin_trap() /* STUB: not implemented */; }

      bool writeUnlessClosed(Input&& input) { __builtin_trap() /* STUB: not implemented */; }

      bool writeUnlessFull(Input&& input) { __builtin_trap() /* STUB: not implemented */; }

      bool readUnlessClosed(OutputDecayed& output) { __builtin_trap() /* STUB: not implemented */; }

      bool readUnlessEmpty(OutputDecayed& output) { __builtin_trap() /* STUB: not implemented */; }
    };

   public:
    Generator(Source source, Ops ops, size_t threads)
        : source_(std::move(source)),
          ops_(std::move(ops)),
          threads_(
              threads
                  ? threads
                  : size_t(std::max<long>(1, sysconf(_SC_NPROCESSORS_CONF)))) { __builtin_trap() /* STUB: not implemented */; }

    template <class Handler>
    bool apply(Handler&& handler) const { __builtin_trap() /* STUB: not implemented */; }

    template <class Body>
    void foreach(Body&& body) const { __builtin_trap() /* STUB: not implemented */; }
  };

  template <class Value, class Source>
  Generator<Value, Source> compose(const GenImpl<Value, Source>& source) const { __builtin_trap() /* STUB: not implemented */; }

  template <class Value, class Source>
  Generator<Value, Source> compose(GenImpl<Value, Source>&& source) const { __builtin_trap() /* STUB: not implemented */; }
};

/**
 * ChunkedRangeSource - For slicing up ranges into a sequence of chunks given a
 * maximum chunk size.
 *
 * Usually used through the 'chunked' helper, like:
 *
 *   int n
 *     = chunked(values)
 *     | parallel  // each thread processes a chunk
 *     | concat   // but can still process values one at a time
 *     | filter(isPrime)
 *     | atomic_count;
 */
template <class Iterator>
class ChunkedRangeSource
    : public GenImpl<RangeSource<Iterator>&&, ChunkedRangeSource<Iterator>> {
  int chunkSize_;
  Range<Iterator> range_;

 public:
  ChunkedRangeSource() = default;
  ChunkedRangeSource(int chunkSize, Range<Iterator> range)
      : chunkSize_(chunkSize), range_(std::move(range)) { __builtin_trap() /* STUB: not implemented */; }

  template <class Handler>
  bool apply(Handler&& handler) const { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace detail

} // namespace gen
} // namespace folly
