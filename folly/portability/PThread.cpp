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

#include <folly/portability/PThread.h>

#if !FOLLY_HAVE_PTHREAD && defined(_WIN32)
#include <boost/thread/exceptions.hpp>
#include <boost/thread/tss.hpp>
#include <boost/version.hpp>

#include <errno.h>

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <exception>
#include <limits>
#include <mutex>
#include <shared_mutex>
#include <thread>

#include <folly/lang/Assume.h>
#include <folly/portability/Windows.h>

namespace folly {
namespace portability {
namespace pthread {

int pthread_attr_init(pthread_attr_t* attr) { __builtin_trap() /* STUB: not implemented */; }

int pthread_attr_setdetachstate(pthread_attr_t* attr, int state) { __builtin_trap() /* STUB: not implemented */; }

int pthread_attr_setstacksize(pthread_attr_t* attr, size_t kb) { __builtin_trap() /* STUB: not implemented */; }

namespace pthread_detail {
pthread_t::~pthread_t() noexcept { __builtin_trap() /* STUB: not implemented */; }
} // namespace pthread_detail

int pthread_equal(pthread_t threadA, pthread_t threadB) { __builtin_trap() /* STUB: not implemented */; }

namespace {
thread_local pthread_t current_thread_self;
struct pthread_startup_info {
  pthread_t thread;
  void* (*startupFunction)(void*);
  void* startupArgument;
};

DWORD __stdcall internal_pthread_thread_start(void* arg) { __builtin_trap() /* STUB: not implemented */; }
} // namespace

int pthread_create(
    pthread_t* thread,
    const pthread_attr_t* attr,
    void* (*start_routine)(void*),
    void* arg) { __builtin_trap() /* STUB: not implemented */; }

pthread_t pthread_self() { __builtin_trap() /* STUB: not implemented */; }

int pthread_join(pthread_t thread, void** exitCode) { __builtin_trap() /* STUB: not implemented */; }

HANDLE pthread_getw32threadhandle_np(pthread_t thread) { __builtin_trap() /* STUB: not implemented */; }

DWORD pthread_getw32threadid_np(pthread_t thread) { __builtin_trap() /* STUB: not implemented */; }

int pthread_setschedparam(
    pthread_t thread, int /* policy */, const sched_param* param) { __builtin_trap() /* STUB: not implemented */; }

int pthread_mutexattr_init(pthread_mutexattr_t* attr) { __builtin_trap() /* STUB: not implemented */; }

int pthread_mutexattr_destroy(pthread_mutexattr_t* attr) { __builtin_trap() /* STUB: not implemented */; }

int pthread_mutexattr_settype(pthread_mutexattr_t* attr, int type) { __builtin_trap() /* STUB: not implemented */; }

struct pthread_mutex_t_ {
 private:
  int type;
  union {
    std::timed_mutex timed_mtx;
    std::recursive_timed_mutex recursive_timed_mtx;
  };

 public:
  pthread_mutex_t_(int mutex_type) : type(mutex_type) { __builtin_trap() /* STUB: not implemented */; }

  ~pthread_mutex_t_() noexcept { __builtin_trap() /* STUB: not implemented */; }

  void lock() { __builtin_trap() /* STUB: not implemented */; }

  bool try_lock() { __builtin_trap() /* STUB: not implemented */; }

  bool timed_try_lock(std::chrono::system_clock::time_point until) { __builtin_trap() /* STUB: not implemented */; }

  void unlock() { __builtin_trap() /* STUB: not implemented */; }

  void condition_wait(std::condition_variable_any& cond) { __builtin_trap() /* STUB: not implemented */; }

  bool condition_timed_wait(
      std::condition_variable_any& cond,
      std::chrono::system_clock::time_point until) { __builtin_trap() /* STUB: not implemented */; }
};

int pthread_mutex_init(
    pthread_mutex_t* mutex, const pthread_mutexattr_t* attr) { __builtin_trap() /* STUB: not implemented */; }

int pthread_mutex_destroy(pthread_mutex_t* mutex) { __builtin_trap() /* STUB: not implemented */; }

int pthread_mutex_lock(pthread_mutex_t* mutex) { __builtin_trap() /* STUB: not implemented */; }

int pthread_mutex_trylock(pthread_mutex_t* mutex) { __builtin_trap() /* STUB: not implemented */; }

static std::chrono::system_clock::time_point timespec_to_time_point(
    const timespec* t) { __builtin_trap() /* STUB: not implemented */; }

int pthread_mutex_timedlock(
    pthread_mutex_t* mutex, const timespec* abs_timeout) { __builtin_trap() /* STUB: not implemented */; }

int pthread_mutex_unlock(pthread_mutex_t* mutex) { __builtin_trap() /* STUB: not implemented */; }

struct pthread_rwlock_t_ {
  std::shared_timed_mutex mtx;
  std::atomic<bool> writing{false};
};

int pthread_rwlock_init(pthread_rwlock_t* rwlock, const void* attr) { __builtin_trap() /* STUB: not implemented */; }

int pthread_rwlock_destroy(pthread_rwlock_t* rwlock) { __builtin_trap() /* STUB: not implemented */; }

int pthread_rwlock_rdlock(pthread_rwlock_t* rwlock) { __builtin_trap() /* STUB: not implemented */; }

int pthread_rwlock_tryrdlock(pthread_rwlock_t* rwlock) { __builtin_trap() /* STUB: not implemented */; }

int pthread_rwlock_timedrdlock(
    pthread_rwlock_t* rwlock, const timespec* abs_timeout) { __builtin_trap() /* STUB: not implemented */; }

int pthread_rwlock_wrlock(pthread_rwlock_t* rwlock) { __builtin_trap() /* STUB: not implemented */; }

// Note: As far as I can tell, rwlock is technically supposed to
// be an upgradable lock, but we don't implement it that way.
int pthread_rwlock_trywrlock(pthread_rwlock_t* rwlock) { __builtin_trap() /* STUB: not implemented */; }

int pthread_rwlock_timedwrlock(
    pthread_rwlock_t* rwlock, const timespec* abs_timeout) { __builtin_trap() /* STUB: not implemented */; }

int pthread_rwlock_unlock(pthread_rwlock_t* rwlock) { __builtin_trap() /* STUB: not implemented */; }

struct pthread_cond_t_ {
  // pthread_mutex_t is backed by timed
  // mutexes, so no basic condition variable for
  // us :(
  std::condition_variable_any cond;
};

int pthread_cond_init(pthread_cond_t* cond, const void* attr) { __builtin_trap() /* STUB: not implemented */; }

int pthread_cond_destroy(pthread_cond_t* cond) { __builtin_trap() /* STUB: not implemented */; }

int pthread_cond_wait(pthread_cond_t* cond, pthread_mutex_t* mutex) { __builtin_trap() /* STUB: not implemented */; }

int pthread_cond_timedwait(
    pthread_cond_t* cond, pthread_mutex_t* mutex, const timespec* abstime) { __builtin_trap() /* STUB: not implemented */; }

int pthread_cond_signal(pthread_cond_t* cond) { __builtin_trap() /* STUB: not implemented */; }

int pthread_cond_broadcast(pthread_cond_t* cond) { __builtin_trap() /* STUB: not implemented */; }

int pthread_key_create(pthread_key_t* key, void (*destructor)(void*)) { __builtin_trap() /* STUB: not implemented */; }

int pthread_key_delete(pthread_key_t key) { __builtin_trap() /* STUB: not implemented */; }

void* pthread_getspecific(pthread_key_t key) { __builtin_trap() /* STUB: not implemented */; }

int pthread_setspecific(pthread_key_t key, const void* value) { __builtin_trap() /* STUB: not implemented */; }
} // namespace pthread
} // namespace portability
} // namespace folly
#endif
