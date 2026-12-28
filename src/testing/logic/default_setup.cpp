#include "default_setup.hpp"

#include "testing/data/compiler_test_case_file.hpp"
#include "testing/data/compiler_test_case_outcome.hpp"
#include "testing/data/compiler_test_execution_context.hpp"
#include "testing/interface/test_case_runner.hpp"
#include "testing/logic/compiler_test_cases.hpp"
#include "util/effect/console_printer.hpp"
#include "util/effect/environment_reader.hpp"
#include "util/effect/file_loader.hpp"
#include "util/effect/file_writer.hpp"

namespace amelia {

namespace {

struct StatelessTestCaseRunner : ITestCaseRunner {
  void (*executor)(AbstractString &, const CompilerTestCase &);

  void run_test_case(AbstractString &output, CompilerTestCase input) override {
    executor(output, input);
  }

  explicit StatelessTestCaseRunner(void (*executor)(AbstractString &, const CompilerTestCase &))
      : executor(executor) {}
};

} // namespace

CompilerTestExecutionOutcome execute_with_default_setup(
    const FilePath &path, void (*executor)(AbstractString &, const CompilerTestCase &)
) {
  CompilerTestExecutionSettings settings;
  EnvironmentReader environment_reader;
  get_test_execution_settings(settings, environment_reader);

  ConsolePrinter console_printer;
  FileLoader file_loader;
  FileWriter file_writer;
  StatelessTestCaseRunner runner{executor};

  CompilerTestCaseFile file;
  load_test_case_file(file, file_loader, path);

  return execute_test_case(runner, file_writer, console_printer, settings, file);
}

} // namespace amelia
