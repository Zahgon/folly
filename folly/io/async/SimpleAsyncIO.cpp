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

#include <folly/io/async/SimpleAsyncIO.h>

#include <folly/String.h>
#include <folly/coro/Baton.h>
#include <folly/io/async/AsyncIO.h>
#include <folly/io/async/IoUring.h>
#include <folly/io/async/Liburing.h>
#include <folly/portability/Sockets.h>

namespace folly {

#if __has_include(<libaio.h>)
static constexpr bool has_aio = true;
using aio_type = AsyncIO;
#else
static constexpr bool has_aio = false;
using aio_type = void;
#endif

#if FOLLY_HAS_LIBURING
static constexpr auto has_io_uring_rt = &IoUring::isAvailable;
using io_uring_type = IoUring;
#else
static constexpr auto has_io_uring_rt = +[] { return false; };
using io_uring_type = void;
#endif

template <typename AsyncIOType>
void SimpleAsyncIO::init() { __builtin_trap() /* STUB: not implemented */; }

template <>
void SimpleAsyncIO::init<void>() { __builtin_trap() /* STUB: not implemented */; }

SimpleAsyncIO::SimpleAsyncIO(Config cfg)
    : maxRequests_(cfg.maxRequests_),
      completionExecutor_(cfg.completionExecutor_),
      terminating_(false) { __builtin_trap() /* STUB: not implemented */; }

SimpleAsyncIO::~SimpleAsyncIO() { __builtin_trap() /* STUB: not implemented */; }

void SimpleAsyncIO::handlerReady(uint16_t events) noexcept { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<AsyncBaseOp> SimpleAsyncIO::getOp() { __builtin_trap() /* STUB: not implemented */; }

void SimpleAsyncIO::putOp(std::unique_ptr<AsyncBaseOp>&& op) { __builtin_trap() /* STUB: not implemented */; }

void SimpleAsyncIO::submitOp(
    Function<void(AsyncBaseOp*)> preparer, SimpleAsyncIOCompletor completor) {
  std::unique_ptr<AsyncBaseOp> opHolder = getOp();
  if (!opHolder) {
    completor(-EBUSY);
    return;
  }

  // Grab a raw pointer to the op before we create the completion lambda,
  // since we move the unique_ptr into the lambda and can no longer access
  // it.
  AsyncBaseOp* op = opHolder.get();

  preparer(op);

  op->setNotificationCallback(
      [this, completor{std::move(completor)}, opHolder{std::move(opHolder)}](
          AsyncBaseOp* op_) mutable {
        CHECK(op_ == opHolder.get());
        int rc = op_->result();

        auto completionExecutor = completionExecutor_;

        // make sure return opHolder before call completor: otherwise the caller
        // might start another IO assuming this one is completed. NB: the moment
        // we put the opHolder, the destructor might delete the current
        // instance. So do not access any member variables after this point!
        // Also, obviously, do not access op_.
        putOp(std::move(opHolder));

        completionExecutor->add(
            [rc, completor{std::move(completor)}]() mutable { completor(rc); });
      });
  asyncIO_->submit(op);
}

void SimpleAsyncIO::pread(
    int fd,
    void* buf,
    size_t size,
    off_t start,
    SimpleAsyncIOCompletor completor) { __builtin_trap() /* STUB: not implemented */; }

void SimpleAsyncIO::pwrite(
    int fd,
    const void* buf,
    size_t size,
    off_t start,
    SimpleAsyncIOCompletor completor) { __builtin_trap() /* STUB: not implemented */; }

#if FOLLY_HAS_COROUTINES
folly::coro::Task<int> SimpleAsyncIO::co_pwrite(
    int fd, const void* buf, size_t size, off_t start) { __builtin_trap() /* STUB: not implemented */; }

folly::coro::Task<int> SimpleAsyncIO::co_pread(
    int fd, void* buf, size_t size, off_t start) { __builtin_trap() /* STUB: not implemented */; }
#endif // FOLLY_HAS_COROUTINES

} // namespace folly
