#include "compiler_test_case_directive_kind.hpp"

#include "util/data/serialize.hpp"

namespace amelia {

class Serialize;

Serialize serialize_compiler_test_case_directive_kind(CompilerTestCaseDirectiveKind kind) {
  String repr;
  switch (kind) {
  case CompilerTestCaseDirectiveKind::PATH:
    repr.append("path");
    break;
  case CompilerTestCaseDirectiveKind::FILE:
    repr.append("file");
    break;
  case CompilerTestCaseDirectiveKind::MAIN:
    repr.append("main");
    break;
  case CompilerTestCaseDirectiveKind::CASE:
    repr.append("case");
    break;
  case CompilerTestCaseDirectiveKind::ERROR_CASE:
    repr.append("error_case");
    break;
  case CompilerTestCaseDirectiveKind::EXPECTED_OUTPUT:
    repr.append("expected_output");
    break;
  }
  return Serialize::literal(move(repr));
}

} // namespace amelia
