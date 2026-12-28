#include "default_setup.hpp"

#include "testing/data/compiler_test_case_file.hpp"
#include "testing/data/compiler_test_case_outcome.hpp"
#include "testing/data/compiler_test_execution_context.hpp"
#include "testing/interface/test_case_runner.hpp"
#include "testing/logic/compiler_test_cases.hpp"
#include "util/data/box.hpp"
#include "util/effect/console_printer.hpp"
#include "util/effect/environment_reader.hpp"
#include "util/effect/file_loader.hpp"
#include "util/effect/file_writer.hpp"
#include "util/effect/filesystem_walker.hpp"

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

List<Box<CompilerTestCaseFile>> collect_with_default_setup(Text root_directory) {
  CompilerTestExecutionSettings settings;
  EnvironmentReader environment_reader;
  get_test_execution_settings(settings, environment_reader);

  ConsolePrinter console_printer;
  FilesystemWalker filesystem_walker;
  FileLoader file_loader;

  List<Box<CompilerTestCaseFile>> result;
  collect_test_cases(
      result, filesystem_walker, file_loader, console_printer, settings, root_directory
  );

  return result;
}

CompilerTestExecutionOutcome execute_with_default_setup(
    const CompilerTestCaseFile &file, void (*executor)(AbstractString &, const CompilerTestCase &)
) {
  CompilerTestExecutionSettings settings;
  EnvironmentReader environment_reader;
  get_test_execution_settings(settings, environment_reader);

  ConsolePrinter console_printer;
  FileLoader file_loader;
  FileWriter file_writer;
  StatelessTestCaseRunner runner{executor};

  return execute_test_case(runner, file_writer, console_printer, settings, file);
}

} // namespace amelia
