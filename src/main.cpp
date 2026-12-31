#include "bitint/data/bitint_type.hpp"
#include "testing/data/compiler_test_case.hpp"
#include "testing/data/compiler_test_case_file.hpp"
#include "testing/data/compiler_test_execution_context.hpp"
#include "testing/logic/compiler_test_cases.hpp"
#include "util/data/box.hpp"
#include "util/data/flex.hpp"
#include "util/data/integer.hpp"
#include "util/data/serialize.hpp"
#include "util/data/string.hpp"
#include "util/effect/console_printer.hpp"
#include "util/effect/environment_reader.hpp"
#include "util/effect/file_loader.hpp"
#include "util/effect/filesystem_walker.hpp"

using namespace amelia;

namespace {

Integer flow_into_range(const Integer &value, const Integer &min_value, const Integer &max_value) {
  Integer result = value;

  if (result > max_value) {
    result -= max_value;
    result %= (max_value - min_value + 1);
    --result;
    result += min_value;
  } else if (result < min_value) {
    result -= min_value;
    result.negate();
    result %= (max_value - min_value + 1);
    --result;
    result -= max_value;
    result.negate();
  }

  return result;
}

} // namespace

constexpr auto x1 = static_cast<int16_t>(-123456789);
constexpr auto int16range = INT16_MAX - INT16_MIN + 1;
constexpr auto x3 = INT16_MAX - (((-(-123456789 - INT16_MIN)) % int16range) - 1);

int main() {

  ConsolePrinter console_printer;
  console_printer.print("123456789 as int16: ");
  console_printer.formatln(static_cast<int16_t>(123456789));
  console_printer.print("our version: ");
  console_printer.formatln(flow_into_range(123456789, INT16_MIN, INT16_MAX));
  console_printer.print("\n");

  console_printer.print("123456789 as uint16: ");
  console_printer.formatln(static_cast<uint16_t>(123456789));
  console_printer.print("our version: ");
  console_printer.formatln(flow_into_range(123456789, 0, UINT16_MAX));
  console_printer.print("\n");

  console_printer.print("123456789 as int8: ");
  console_printer.formatln(static_cast<int8_t>(123456789));
  console_printer.print("our version: ");
  console_printer.formatln(flow_into_range(123456789, INT8_MIN, INT8_MAX));
  console_printer.print("\n");

  console_printer.print("123456789 as uint8: ");
  console_printer.formatln(static_cast<uint8_t>(123456789));
  console_printer.print("our version: ");
  console_printer.formatln(flow_into_range(123456789, 0, UINT8_MAX));
  console_printer.print("\n");

  console_printer.print("-123456789 as int16: ");
  console_printer.formatln(static_cast<int16_t>(-123456789));
  console_printer.print("our version: ");
  console_printer.formatln(flow_into_range(-123456789, INT16_MIN, INT16_MAX));
  console_printer.print("\n");

  console_printer.print("-123456789 as uint16: ");
  console_printer.formatln(static_cast<uint16_t>(-123456789));
  console_printer.print("our version: ");
  console_printer.formatln(flow_into_range(-123456789, 0, UINT16_MAX));
  console_printer.print("\n");

  console_printer.print("-123456789 as int8: ");
  console_printer.formatln(static_cast<int8_t>(-123456789));
  console_printer.print("our version: ");
  console_printer.formatln(flow_into_range(-123456789, INT8_MIN, INT8_MAX));
  console_printer.print("\n");

  console_printer.print("-123456789 as uint8: ");
  console_printer.formatln(static_cast<uint8_t>(-123456789));
  console_printer.print("our version: ");
  console_printer.formatln(flow_into_range(-123456789, 0, UINT8_MAX));
  console_printer.print("\n");

  return 0;
}
