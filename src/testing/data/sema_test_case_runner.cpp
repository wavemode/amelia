#include "sema_test_case_runner.hpp"

#include "testing/data/compiler_test_case.hpp"
#include "testing/logic/compiler_test_cases.hpp"

namespace amelia {

void SemaTestCaseRunner::run_test_case(AbstractString &output, CompilerTestCase test_case) {
  execute_structured_test_cases(output, *this, test_case);
}

void SemaTestCaseRunner::run_structured_test_case(
    AbstractString &output, const StructuredCompilerTestCase &test_case
) {
  run_sema_test_case(output, test_case);
}

} // namespace amelia
