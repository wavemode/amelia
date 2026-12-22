#include "testing/data/compiler_test_case.hpp"
#include "testing/data/structured_compiler_test_case.hpp"
#include "testing/logic/directives.hpp"
#include "util/data/serialize.hpp"
#include "util/data/string.hpp"
#include "util/effect/console_printer.hpp"

using namespace amelia;

int main() {
  CompilerTestCase test_case;
  test_case.filename = "test.am";
  test_case.input = "// @path a/b/c\n// @module a/b/c/d.am\nlet $x = 4\n// @case x is hello\nx: "
                    "hello\n// @error_case x is ten\nx: 10";

  List<StructuredCompilerTestCase> structured_compiler_test_cases;
  parse_directives(structured_compiler_test_cases, test_case);

  ConsolePrinter console_printer;
  for (const auto &stc : structured_compiler_test_cases) {
    console_printer.println(String(stc.serialize()));
  }
}
