#pragma once

#include "util/data/file_path.hpp"
#include "util/data/option.hpp"
#include "util/data/string.hpp"

namespace amelia {

struct CompilerTestExecutionSettings {
  bool verbose = false;
  bool update_test_cases = false;
  Option<String> test_case_filter;
  Option<FilePath> test_case_base_path;
};

} // namespace amelia
