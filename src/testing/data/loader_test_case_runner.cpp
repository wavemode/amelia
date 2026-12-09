#include "loader_test_case_runner.hpp"

#include "testing/data/compiler_test_case.hpp"
#include "testing/logic/compiler_test_cases.hpp"

namespace amelia {

void LoaderTestCaseRunner::run_test_case(AbstractString &output, CompilerTestCase test_case) {
  run_loader_test_case(output, test_case);
}

} // namespace amelia
