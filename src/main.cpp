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
  test_case.input = "// @path a/b/c\n// @module a/b/c/d.am\nlet x = 4";

  auto structured_test_case = parse_directives(test_case);

  ConsolePrinter().println(String(structured_test_case.serialize()));
}
