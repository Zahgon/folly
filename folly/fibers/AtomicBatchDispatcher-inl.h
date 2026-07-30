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
namespace fibers {

template <typename InputT, typename ResultT>
struct AtomicBatchDispatcher<InputT, ResultT>::DispatchBaton {
  DispatchBaton(DispatchFunctionT&& dispatchFunction)
      : expectedCount_(0), dispatchFunction_(std::move(dispatchFunction)) { __builtin_trap() /* STUB: not implemented */; }

  ~DispatchBaton() { __builtin_trap() /* STUB: not implemented */; }

  void reserve(size_t numEntries) { __builtin_trap() /* STUB: not implemented */; }

  void setExceptionWrapper(folly::exception_wrapper&& exWrapper) { __builtin_trap() /* STUB: not implemented */; }

  void setExpectedCount(size_t expectedCount) { __builtin_trap() /* STUB: not implemented */; }

  Future<ResultT> getFutureResult(InputT&& input, size_t sequenceNumber) { __builtin_trap() /* STUB: not implemented */; }

 private:
  void setExceptionResults(folly::exception_wrapper&& ew_) { __builtin_trap() /* STUB: not implemented */; }

  void fulfillPromises() { __builtin_trap() /* STUB: not implemented */; }

  struct Entry {
    InputT input;
    folly::Promise<ResultT> promise;

    Entry(Entry&& other) noexcept
        : input(std::move(other.input)), promise(std::move(other.promise)) { __builtin_trap() /* STUB: not implemented */; }

    Entry& operator=(Entry&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

    explicit Entry(InputT&& input_) : input(std::move(input_)) { __builtin_trap() /* STUB: not implemented */; }
  };

  size_t expectedCount_;
  DispatchFunctionT dispatchFunction_;
  std::vector<folly::Optional<Entry>> optEntries_;
  folly::exception_wrapper exceptionWrapper_;
};

template <typename InputT, typename ResultT>
AtomicBatchDispatcher<InputT, ResultT>::Token::Token(
    std::shared_ptr<DispatchBaton> baton, size_t sequenceNumber)
    : baton_(std::move(baton)), sequenceNumber_(sequenceNumber) { __builtin_trap() /* STUB: not implemented */; }

template <typename InputT, typename ResultT>
size_t AtomicBatchDispatcher<InputT, ResultT>::Token::sequenceNumber() const { __builtin_trap() /* STUB: not implemented */; }

template <typename InputT, typename ResultT>
Future<ResultT> AtomicBatchDispatcher<InputT, ResultT>::Token::dispatch(
    InputT input) { __builtin_trap() /* STUB: not implemented */; }

template <typename InputT, typename ResultT>
AtomicBatchDispatcher<InputT, ResultT>::AtomicBatchDispatcher(
    DispatchFunctionT&& dispatchFunc)
    : numTokensIssued_(0),
      baton_(std::make_shared<DispatchBaton>(std::move(dispatchFunc))) { __builtin_trap() /* STUB: not implemented */; }

template <typename InputT, typename ResultT>
AtomicBatchDispatcher<InputT, ResultT>::~AtomicBatchDispatcher() { __builtin_trap() /* STUB: not implemented */; }

template <typename InputT, typename ResultT>
void AtomicBatchDispatcher<InputT, ResultT>::reserve(size_t numEntries) { __builtin_trap() /* STUB: not implemented */; }

template <typename InputT, typename ResultT>
auto AtomicBatchDispatcher<InputT, ResultT>::getToken() -> Token { __builtin_trap() /* STUB: not implemented */; }

template <typename InputT, typename ResultT>
void AtomicBatchDispatcher<InputT, ResultT>::commit() { __builtin_trap() /* STUB: not implemented */; }

template <typename InputT, typename ResultT>
AtomicBatchDispatcher<InputT, ResultT> createAtomicBatchDispatcher(
    folly::Function<std::vector<ResultT>(std::vector<InputT>&&)> dispatchFunc,
    size_t initialCapacity) { __builtin_trap() /* STUB: not implemented */; }

} // namespace fibers
} // namespace folly
