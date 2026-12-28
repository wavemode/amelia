#pragma once

#include "testing/data/compiler_test_case.hpp"
#include "util/data/file_path.hpp"
#include "util/data/string.hpp"

namespace amelia {

struct CompilerTestCaseFile {
  FilePath path;
  String text_contents;
  List<CompilerTestCase> test_cases;
};

} // namespace amelia
