#pragma once

#include "testing/data/compiler_test_case_directive.hpp"
#include "util/data/list.hpp"

namespace amelia {

class Serialize;

struct StructuredCompilerTestCase {
  List<CompilerTestCaseDirective> directives;
  bool should_error = false;
  Serialize serialize() const;
};

} // namespace amelia
