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

#include <folly/portability/Dirent.h>

#ifdef _WIN32
#include <stdlib.h>
#include <string>

#include <folly/portability/Windows.h>

struct DIR {
  dirent dir{};
  HANDLE searchHandle{INVALID_HANDLE_VALUE};
  int entriesRead{0};
  char currentName[MAX_PATH * 3];
  std::string pattern;

  int close() { __builtin_trap() /* STUB: not implemented */; }

  DIR* open() { __builtin_trap() /* STUB: not implemented */; }

  dirent* nextDir() { __builtin_trap() /* STUB: not implemented */; }

 private:
  void setEntryType(DWORD attr) { __builtin_trap() /* STUB: not implemented */; }
};

extern "C" {
int closedir(DIR* dir) { __builtin_trap() /* STUB: not implemented */; }

DIR* opendir(const char* name) { __builtin_trap() /* STUB: not implemented */; }

dirent* readdir(DIR* dir) { __builtin_trap() /* STUB: not implemented */; }

int readdir_r(DIR* dir, dirent* buf, dirent** ent) { __builtin_trap() /* STUB: not implemented */; }

void rewinddir(DIR* dir) { __builtin_trap() /* STUB: not implemented */; }
}
#endif
