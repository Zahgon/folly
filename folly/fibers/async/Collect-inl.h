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
namespace async {

namespace detail {
/**
 * Wrapper around the input iterators to return the wrapped functors
 */
template <class InnerIterator>
struct await_iterator {
  /**
   * Wrapper around the input functor to apply `init_await` on invocation
   */
  struct AwaitWrapper {
    explicit AwaitWrapper(InnerIterator it) : it_(std::move(it)) { __builtin_trap() /* STUB: not implemented */; }
    auto operator()() { __builtin_trap() /* STUB: not implemented */; }

   private:
    InnerIterator it_;
  };

  using iterator_category = std::input_iterator_tag;
  using value_type = AwaitWrapper;
  using difference_type = std::size_t;
  using pointer = value_type*;
  using reference = value_type&;

  explicit await_iterator(InnerIterator it) : it_(it) { __builtin_trap() /* STUB: not implemented */; }

  await_iterator& operator++() { __builtin_trap() /* STUB: not implemented */; }

  await_iterator operator++(int) { __builtin_trap() /* STUB: not implemented */; }

  bool operator==(await_iterator other) const { __builtin_trap() /* STUB: not implemented */; }

  bool operator!=(await_iterator other) const { __builtin_trap() /* STUB: not implemented */; }

  value_type operator*() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  InnerIterator it_;
};

template <typename Func, typename... Ts, std::size_t... I>
void foreach(std::index_sequence<I...>, Func&& func, Ts&&... ts) { __builtin_trap() /* STUB: not implemented */; }

template <typename Out, typename T>
typename std::enable_if<
    !std::is_same<invoke_result_t<T>, Async<void>>::value,
    Async<void>>::type
executeAndMaybeAssign(Out& outref, T&& task) { __builtin_trap() /* STUB: not implemented */; }

template <typename Out, typename T>
typename std::enable_if<
    std::is_same<invoke_result_t<T>, Async<void>>::value,
    Async<void>>::type
executeAndMaybeAssign(Out& outref, T&& task) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
using collected_result_t = lift_unit_t<async_inner_type_t<invoke_result_t<T>>>;

template <
    typename T,
    typename... Ts,
    typename TResult =
        std::tuple<collected_result_t<T>, collected_result_t<Ts>...>>
Async<TResult> collectAllImpl(T&& firstTask, Ts&&... tasks) { __builtin_trap() /* STUB: not implemented */; }
} // namespace detail

template <class InputIterator, typename FuncType, typename ResultType>
Async<std::vector<
    typename std::enable_if<
        !std::is_same<ResultType, Async<void>>::value,
        async_inner_type_t<ResultType>>::
        type>> inline collectAll(InputIterator first, InputIterator last) { __builtin_trap() /* STUB: not implemented */; }

template <class InputIterator, typename FuncType, typename ResultType>
typename std::
    enable_if<std::is_same<ResultType, Async<void>>::value, Async<void>>::
        type inline collectAll(InputIterator first, InputIterator last) { __builtin_trap() /* STUB: not implemented */; }

template <typename... Ts, typename TResult>
Async<TResult> collectAll(Ts&&... tasks) { __builtin_trap() /* STUB: not implemented */; }

} // namespace async
} // namespace fibers
} // namespace folly
