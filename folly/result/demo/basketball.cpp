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

#include <fmt/core.h>
#include <folly/Portability.h> // FOLLY_HAS_RESULT
#include <folly/result/coro.h>
#include <folly/result/epitaph.h>
#include <folly/result/errc_rich_error.h>

#if FOLLY_HAS_RESULT

using namespace folly;

namespace {

struct Ball {};
struct Player {
  bool passingLaneBlocked = false;
  result<Ball> passTo(Player&) { __builtin_trap() /* STUB: not implemented */; }
  result<Ball> bounceTo(Player&) { __builtin_trap() /* STUB: not implemented */; }
  result<int> layup(Ball) { __builtin_trap() /* STUB: not implemented */; }
  bool canSeeClearly(Player& p) { __builtin_trap() /* STUB: not implemented */; }
};

result<Ball> inboundsPass(Player& passer, Player& pointGuard) { __builtin_trap() /* STUB: not implemented */; }

result<int> runFastBreak(
    Player& inbounder, Player& pointGuard, Player& shootingGuard) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

int main() { __builtin_trap() /* STUB: not implemented */; }

#else

int main() { __builtin_trap() /* STUB: not implemented */; }

#endif
