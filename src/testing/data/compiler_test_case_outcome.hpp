#pragma once

namespace amelia {

struct CompilerTestExecutionOutcome {
  bool failed = false;
  bool updated = false;
  bool skipped = false;
};

} // namespace amelia
