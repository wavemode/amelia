#pragma once

#include <cstdint>

namespace amelia {

class Serialize;

enum class CompilerTestCaseDirectiveKind : uint8_t {
  PATH,
  FILE,
  MAIN,
  CASE,
  ERROR_CASE,
  EXPECTED_OUTPUT,
};

Serialize serialize_compiler_test_case_directive_kind(CompilerTestCaseDirectiveKind kind);

} // namespace amelia
