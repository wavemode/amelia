#pragma once

#include "testing/interface/structured_test_case_runner.hpp"
#include "testing/interface/test_case_runner.hpp"

namespace amelia {

class SemaTestCaseRunner : public IStructuredTestCaseRunner, public ITestCaseRunner {
public:
  void run_test_case(AbstractString &output, CompilerTestCase test_case) override;
  void run_structured_test_case(
      AbstractString &output, const StructuredCompilerTestCase &test_case
  ) override;
};

} // namespace amelia
