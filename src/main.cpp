#include "loader/logic/main.hpp"

#include "loader/data/loader_result.hpp"
#include "loader/data/loader_settings.hpp"
#include "util/data/serialize.hpp"
#include "util/effect/console_printer.hpp"
#include "util/effect/file_loader.hpp"

using namespace amelia;

int main() {
  FileLoader file_loader;
  LoaderResult loader_result;

  import_module(
      loader_result,
      file_loader,
      ModuleName("single"),
      LoaderSettings{List({FilePath("test/loader/test_cases")})}
  );

  String output;
  serialize_loader_result(loader_result).to_string(output);
  ConsolePrinter().println(output);

  return 0;
}
