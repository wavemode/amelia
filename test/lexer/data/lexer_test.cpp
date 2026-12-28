#include <string>

#include <doctest.h>

#include "testing/data/compiler_test_case_outcome.hpp"
#include "testing/logic/default_setup.hpp"
#include "testing/logic/executors.hpp"
#include "util/effect/filesystem_walker.hpp"
#include "util/data/file_path.hpp"

TEST_SUITE_BEGIN("Lexer");

using namespace amelia;

TEST_CASE("test suite") {
  List<FilePath> paths;
  FilesystemWalker().walk(paths, "test/lexer/test_cases");

  for (const auto &path : paths) {
    if (path.extension() != ".am") {
      continue;
    }

    String path_str(path);
    INFO(std::string(path_str.c_str(), path_str.size()));
    CHECK(!execute_with_default_setup(path, run_lexer_test_case).failed);
  }

}

TEST_SUITE_END();
