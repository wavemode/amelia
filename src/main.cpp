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

Integer get_min_value_of_bitint_type(uint32_t bits) {
  Integer result = 1;
  while (bits > 1) {
    result *= 2;
    --bits;
  }
  result.negate();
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
  CompilerTestExecutionSettings settings;
  EnvironmentReader environment_reader;
  get_test_execution_settings(settings, environment_reader);

  ConsolePrinter console_printer;
  FilesystemWalker filesystem_walker;
  FileLoader file_loader;
  List<Box<CompilerTestCaseFile>> test_case_files;
  collect_test_cases(
      test_case_files,
      filesystem_walker,
      file_loader,
      console_printer,
      settings,
      "test/sema/test_cases"
  );

  Serialize ser;
  for (const auto &file : test_case_files) {
    ser.add_list_item(file->serialize());
  }

  console_printer.println(String(ser));

  return 0;
}
