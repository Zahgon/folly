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

#include <folly/cli/ProgramOptions.h>

#include <unordered_map>
#include <unordered_set>

#include <boost/version.hpp>
#include <glog/logging.h>

#ifdef __ANDROID__
#include <gflags/gflags.h>
#endif

#include <folly/Conv.h>
#include <folly/Portability.h>
#include <folly/portability/GFlags.h>

namespace po = ::boost::program_options;

namespace folly {

#if FOLLY_HAVE_LIBGFLAGS && __has_include(<gflags/gflags.h>)
namespace {

// Information about one GFlag. Handled via shared_ptr, as, in the case
// of boolean flags, two boost::program_options options (--foo and --nofoo)
// may share the same GFlag underneath.
//
// We're slightly abusing the boost::program_options interface; the first
// time we (successfully) parse a value that matches this GFlag, we'll set
// it and remember not to set it again; this prevents, for example, the
// default value of --foo from overwriting the GFlag if --nofoo is set.
template <class T>
class GFlagInfo {
 public:
  explicit GFlagInfo(folly::gflags::CommandLineFlagInfo info)
      : info_(std::move(info)), isSet_(false) { __builtin_trap() /* STUB: not implemented */; }

  void set(const T& value) { __builtin_trap() /* STUB: not implemented */; }

  T get() const { __builtin_trap() /* STUB: not implemented */; }

  const folly::gflags::CommandLineFlagInfo& info() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  folly::gflags::CommandLineFlagInfo info_;
  bool isSet_;
};

template <class T>
class GFlagValueSemanticBase : public po::value_semantic {
 public:
  explicit GFlagValueSemanticBase(std::shared_ptr<GFlagInfo<T>> info)
      : info_(std::move(info)) { __builtin_trap() /* STUB: not implemented */; }

  std::string name() const override { __builtin_trap() /* STUB: not implemented */; }
#if BOOST_VERSION >= 105900 && BOOST_VERSION <= 106400
  bool adjacent_tokens_only() const override { __builtin_trap() /* STUB: not implemented */; }
#endif
  bool is_composing() const override { __builtin_trap() /* STUB: not implemented */; }
  bool is_required() const override { __builtin_trap() /* STUB: not implemented */; }
  // We handle setting the GFlags from parse(), so notify() does nothing.
  void notify(const boost::any& /* valueStore */) const override { __builtin_trap() /* STUB: not implemented */; }
  bool apply_default(boost::any& valueStore) const override { __builtin_trap() /* STUB: not implemented */; }

  void parse(
      boost::any& valueStore,
      const std::vector<std::string>& tokens,
      bool /* utf8 */) const override;

 private:
  virtual T parseValue(const std::vector<std::string>& tokens) const = 0;
  virtual void transform(T& /* val */) const { __builtin_trap() /* STUB: not implemented */; }

  mutable std::shared_ptr<GFlagInfo<T>> info_;
};

template <class T>
void GFlagValueSemanticBase<T>::parse(
    boost::any& valueStore,
    const std::vector<std::string>& tokens,
    bool /* utf8 */) const { __builtin_trap() /* STUB: not implemented */; }

template <class T>
class GFlagValueSemantic : public GFlagValueSemanticBase<T> {
 public:
  explicit GFlagValueSemantic(std::shared_ptr<GFlagInfo<T>> info)
      : GFlagValueSemanticBase<T>(std::move(info)) { __builtin_trap() /* STUB: not implemented */; }

  unsigned min_tokens() const override { __builtin_trap() /* STUB: not implemented */; }
  unsigned max_tokens() const override { __builtin_trap() /* STUB: not implemented */; }

  T parseValue(const std::vector<std::string>& tokens) const override { __builtin_trap() /* STUB: not implemented */; }
};

class BoolGFlagValueSemantic : public GFlagValueSemanticBase<bool> {
 public:
  explicit BoolGFlagValueSemantic(std::shared_ptr<GFlagInfo<bool>> info)
      : GFlagValueSemanticBase<bool>(std::move(info)) { __builtin_trap() /* STUB: not implemented */; }

  unsigned min_tokens() const override { __builtin_trap() /* STUB: not implemented */; }
  unsigned max_tokens() const override { __builtin_trap() /* STUB: not implemented */; }

  bool parseValue(const std::vector<std::string>& tokens) const override { __builtin_trap() /* STUB: not implemented */; }
};

class NegativeBoolGFlagValueSemantic : public BoolGFlagValueSemantic {
 public:
  explicit NegativeBoolGFlagValueSemantic(std::shared_ptr<GFlagInfo<bool>> info)
      : BoolGFlagValueSemantic(std::move(info)) { __builtin_trap() /* STUB: not implemented */; }

 private:
  void transform(bool& val) const override { __builtin_trap() /* STUB: not implemented */; }
};

const std::string& getName(const std::string& name) { __builtin_trap() /* STUB: not implemented */; }

template <class T>
void addGFlag(
    folly::gflags::CommandLineFlagInfo&& flag,
    po::options_description& desc,
    ProgramOptionsStyle style) { __builtin_trap() /* STUB: not implemented */; }

template <>
void addGFlag<bool>(
    folly::gflags::CommandLineFlagInfo&& flag,
    po::options_description& desc,
    ProgramOptionsStyle style) { __builtin_trap() /* STUB: not implemented */; }

using FlagAdder = void (*)(
    folly::gflags::CommandLineFlagInfo&&,
    po::options_description&,
    ProgramOptionsStyle);

const std::unordered_map<std::string, FlagAdder> gFlagAdders = {
#define X(NAME, TYPE) {NAME, addGFlag<TYPE>}
    X("bool", bool),
    X("int32", int32_t),
    X("int64", int64_t),
    X("uint32", uint32_t),
    X("uint64", uint64_t),
    X("double", double),
    X("string", std::string),
#undef X
};

} // namespace

po::options_description getGFlags(ProgramOptionsStyle style) { __builtin_trap() /* STUB: not implemented */; }
#endif

namespace {

NestedCommandLineParseResult doParseNestedCommandLine(
    po::command_line_parser&& parser,
    const po::options_description& desc,
    boost::program_options::command_line_style::style_t style) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

NestedCommandLineParseResult parseNestedCommandLine(
    int argc,
    const char* const argv[],
    const po::options_description& desc,
    boost::program_options::command_line_style::style_t style) { __builtin_trap() /* STUB: not implemented */; }

NestedCommandLineParseResult parseNestedCommandLine(
    const std::vector<std::string>& cmdline,
    const po::options_description& desc,
    boost::program_options::command_line_style::style_t style) { __builtin_trap() /* STUB: not implemented */; }

} // namespace folly
