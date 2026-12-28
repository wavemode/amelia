#pragma once

#include "testing/data/compiler_test_case_directive_kind.hpp"
#include "util/data/string.hpp"

namespace amelia {

struct CompilerTestCaseDirective {
  CompilerTestCaseDirectiveKind kind = CompilerTestCaseDirectiveKind::PATH;
  String header;
  String body;
};

} // namespace amelia
