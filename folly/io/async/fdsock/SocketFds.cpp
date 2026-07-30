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

#include "SocketFds.h"

namespace folly {

void SocketFds::cloneToSendFromOrDfatal(const SocketFds& other) { __builtin_trap() /* STUB: not implemented */; }

SocketFds::Received SocketFds::releaseReceived() { __builtin_trap() /* STUB: not implemented */; }

std::optional<SocketFds::ToSendPair> SocketFds::releaseToSendAndSeqNum() { __builtin_trap() /* STUB: not implemented */; }

void SocketFds::setFdSocketSeqNumOnce(SeqNum seqNum) { __builtin_trap() /* STUB: not implemented */; }

SocketFds::SeqNum SocketFds::getFdSocketSeqNum() const { __builtin_trap() /* STUB: not implemented */; }

SocketFds::SeqNum detail::addSocketFdsSeqNum(
    SocketFds::SeqNum a, SocketFds::SeqNum b) noexcept { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
