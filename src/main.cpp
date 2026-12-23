#include "testing/data/compiler_test_case.hpp"
#include "testing/data/structured_compiler_test_case.hpp"
#include "testing/logic/directives.hpp"
#include "util/data/integer.hpp"
#include "util/data/serialize.hpp"
#include "util/data/string.hpp"
#include "util/effect/console_printer.hpp"

using namespace amelia;

namespace {
Integer get_max_value_of_bitint_type(uint32_t bits) {
  Integer result = 1;
  while (bits > 1) {
    result *= 2;
    --bits;
  }
  --result;
  return result;
}
} // namespace

int main() {
  ConsolePrinter console_printer;
  console_printer.println(String(get_max_value_of_bitint_type(1)));
  console_printer.println(String(get_max_value_of_bitint_type(2)));
  console_printer.println(String(get_max_value_of_bitint_type(3)));
  console_printer.println(String(get_max_value_of_bitint_type(8)));
}
