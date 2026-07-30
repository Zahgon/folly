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

#ifndef FOLLY_GEN_PARALLELMAP_H_
#error This file may only be included from folly/gen/ParallelMap.h
#endif

#include <atomic>
#include <exception>
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>

#include <folly/Expected.h>
#include <folly/MPMCPipeline.h>
#include <folly/functional/Invoke.h>
#include <folly/synchronization/EventCount.h>
#include <folly/system/HardwareConcurrency.h>

namespace folly::gen::detail {

/**
 * PMap - Map in parallel (using threads). For producing a sequence of
 * values by passing each value from a source collection through a
 * predicate while running the predicate in parallel in different
 * threads.
 *
 * This type is usually used through the 'pmap' helper function:
 *
 *   auto squares = seq(1, 10) | pmap(fibonacci, 4) | sum;
 */
template <class Predicate>
class PMap : public Operator<PMap<Predicate>> {
  Predicate pred_;
  size_t nThreads_;

 public:
  PMap() = default;

  PMap(Predicate pred, size_t nThreads)
      : pred_(std::move(pred)), nThreads_(nThreads) { __builtin_trap() /* STUB: not implemented */; }

  template <
      class Value,
      class Source,
      class Input = typename std::decay<Value>::type,
      class Output =
          typename std::decay<invoke_result_t<Predicate, Value>>::type>
  class Generator
      : public GenImpl<Output, Generator<Value, Source, Input, Output>> {
    Source source_;
    Predicate pred_;
    const size_t nThreads_;

    using Result = folly::Expected<Output, std::exception_ptr>;
    class ExecutionPipeline {
      std::vector<std::thread> workers_;
      std::atomic<bool> done_{false};
      const Predicate& pred_;
      using Pipeline = MPMCPipeline<Input, Result>;
      Pipeline pipeline_;
      EventCount wake_;

      // Total active item count as observed by the single thread owning *this.
      size_t active_ = 0;

     public:
      ExecutionPipeline(const Predicate& pred, size_t nThreads)
          : pred_(pred), pipeline_(nThreads, nThreads) { __builtin_trap() /* STUB: not implemented */; }

      ~ExecutionPipeline() { __builtin_trap() /* STUB: not implemented */; }

      bool write(Value&& value) { __builtin_trap() /* STUB: not implemented */; }

      void blockingWrite(Value&& value) { __builtin_trap() /* STUB: not implemented */; }

      bool read(Result& result) { __builtin_trap() /* STUB: not implemented */; }

      bool readPendingResult(Result& result) { __builtin_trap() /* STUB: not implemented */; }

     private:
      void predApplier() { __builtin_trap() /* STUB: not implemented */; }
    };

    static Output&& getOutput(Result& result) { __builtin_trap() /* STUB: not implemented */; }

   public:
    Generator(Source source, const Predicate& pred, size_t nThreads)
        : source_(std::move(source)),
          pred_(pred),
          nThreads_(nThreads ? nThreads : folly::available_concurrency()) { __builtin_trap() /* STUB: not implemented */; }

    template <class Body>
    void foreach(Body&& body) const { __builtin_trap() /* STUB: not implemented */; }

    template <class Handler>
    bool apply(Handler&& handler) const { __builtin_trap() /* STUB: not implemented */; }

    static constexpr bool infinite = Source::infinite;
  };

  template <class Source, class Value, class Gen = Generator<Value, Source>>
  Gen compose(GenImpl<Value, Source>&& source) const { __builtin_trap() /* STUB: not implemented */; }

  template <class Source, class Value, class Gen = Generator<Value, Source>>
  Gen compose(const GenImpl<Value, Source>& source) const { __builtin_trap() /* STUB: not implemented */; }
};

} // namespace folly::gen::detail
