#include <string>

#include <doctest.h>

#include "testing/data/compiler_test_case_file.hpp"
#include "testing/data/compiler_test_case_outcome.hpp"
#include "testing/logic/default_setup.hpp"
#include "testing/logic/executors.hpp"
#include "util/data/box.hpp"
#include "util/data/serialize.hpp"
#include "util/effect/console_printer.hpp"

TEST_SUITE_BEGIN("Parser");

using namespace amelia;

TEST_CASE("test suite") {
  auto files = collect_with_default_setup("test/parser/test_cases");

  size_t num_failed = 0, num_updated = 0;

  for (const auto &file : files) {
    String path_str(file->path);
    INFO(std::string(path_str.c_str(), path_str.size()));
    auto outcome = execute_with_default_setup(*file, run_parser_test_case);
    CHECK(!outcome.failed);
    if (outcome.failed) {
      ++num_failed;
    } else if (outcome.updated) {
      ++num_updated;
    }
  }

  ConsolePrinter printer;
  printer.print("Executed ");
  printer.print(String(Serialize::of(static_cast<int64_t>(files.size()))));
  printer.print(" parser test cases with ");
  printer.print(String(Serialize::of(static_cast<int64_t>(num_failed))));
  printer.print(" failures and ");
  printer.print(String(Serialize::of(static_cast<int64_t>(num_updated))));
  printer.println(" updates");
}

TEST_SUITE_END();
