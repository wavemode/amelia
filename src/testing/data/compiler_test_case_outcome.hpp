#pragma once

#include <cstddef>

#include "util/data/list.hpp"
#include "util/data/text.hpp"

namespace amelia {

struct CompilerTestExecutionOutcome {
  size_t count_executed = 0;
  size_t count_failed = 0;
  size_t count_updated = 0;
  List<Text> failed_test_cases;
};

} // namespace amelia
