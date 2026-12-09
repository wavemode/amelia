#pragma once

#include "testing/data/compiler_test_case.hpp"
#include "testing/data/compiler_test_case_file_directive.hpp"
#include "testing/data/compiler_test_case_path_directive.hpp"
#include "util/data/list.hpp"
#include "util/data/option.hpp"

namespace amelia {

struct StructuredCompilerTestCase {
  CompilerTestCase test_case;
  Option<Text> main_module;
  List<CompilerTestCasePathDirective> path;
  List<CompilerTestCaseFileDirective> files;
};

} // namespace amelia
