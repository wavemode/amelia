#pragma once

#include "testing/data/compiler_test_case_directive.hpp"
#include "util/data/list.hpp"

namespace amelia {

class Serialize;

struct StructuredCompilerTestCase {
  bool should_error = false;
  String name;
  List<CompilerTestCaseDirective> directives;
  Serialize serialize() const;
};

} // namespace amelia
