#pragma once

#include "testing/data/compiler_test_case.hpp"
#include "util/data/file_path.hpp"
#include "util/data/option.hpp"
#include "util/data/string.hpp"

namespace amelia {

struct CompilerTestCaseFile {
  FilePath path;
  String text_contents;
  Option<Text> expected_output;
  List<CompilerTestCase> test_cases;

  Serialize serialize() const;
};

} // namespace amelia
