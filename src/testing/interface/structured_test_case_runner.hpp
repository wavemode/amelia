#pragma once

namespace amelia {

struct AbstractString;
struct StructuredCompilerTestCase;

struct IStructuredTestCaseRunner {
  virtual void run_structured_test_case(
      AbstractString &output, const StructuredCompilerTestCase &input
  ) = 0;

  virtual ~IStructuredTestCaseRunner() = default;
};

} // namespace amelia
