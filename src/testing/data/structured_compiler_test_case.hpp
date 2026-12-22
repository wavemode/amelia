#pragma once

#include "testing/data/compiler_test_case.hpp"
#include "testing/data/compiler_test_case_directive.hpp"
#include "util/data/list.hpp"

namespace amelia {

class Serialize;

struct StructuredCompilerTestCase {
  CompilerTestCase test_case;
  List<CompilerTestCaseDirective> directives;

  Serialize serialize() const;
};

} // namespace amelia
