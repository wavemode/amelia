#include "bitint/data/bitint_type.hpp"
#include "testing/data/compiler_test_case.hpp"
#include "testing/data/structured_compiler_test_case.hpp"
#include "testing/logic/directives.hpp"
#include "util/data/flex.hpp"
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

Flex<Type> make_bitint_type(const Integer &value) {
  Integer working_value = value.abs() - (value < 0 ? 1 : 0);
  uint32_t bits_needed = 1;
  while (working_value != 0) {
    working_value >>= 1;
    bits_needed++;
  }

  uint32_t power_of_2_bits_needed = 1;
  while (power_of_2_bits_needed < bits_needed) {
    power_of_2_bits_needed *= 2;
  }

  auto type = emplace_flex<BitintType>();
  type->bits = power_of_2_bits_needed;
  type->is_signed = true;
  return type;
}

} // namespace

int main() {
  ConsolePrinter console_printer;
  console_printer.println(String(make_bitint_type(0)->serialize()));
  console_printer.println(String(make_bitint_type(1)->serialize()));
  console_printer.println(String(make_bitint_type(2)->serialize()));
  console_printer.println(String(make_bitint_type(3)->serialize()));
  console_printer.println(String(make_bitint_type(INT8_MAX)->serialize()));
  console_printer.println(String(make_bitint_type(INT8_MIN)->serialize()));
  console_printer.println(String(make_bitint_type(INT16_MAX)->serialize()));
  console_printer.println(String(make_bitint_type(INT16_MIN)->serialize()));
  console_printer.println(String(make_bitint_type(INT32_MAX)->serialize()));
  console_printer.println(String(make_bitint_type(INT32_MIN)->serialize()));
  console_printer.println(String(make_bitint_type(INT64_MAX)->serialize()));
  console_printer.println(String(make_bitint_type(INT64_MIN)->serialize()));
  console_printer.println(String(make_bitint_type(UINT64_MAX)->serialize()));
}
