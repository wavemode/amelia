#include <doctest.h>

#include "util/data/string.hpp"
#include "util/data/file_path.hpp"
#include "util/effect/filesystem_walker.hpp"

TEST_SUITE_BEGIN("FilesystemWalker");

using namespace amelia;

TEST_CASE("all files") {
  FilesystemWalker fsw;
  List<FilePath> result;
  fsw.walk(result, "test/util/effect/fswalk", false);
  result.sort();

  REQUIRE(String(result[0]) == "test/util/effect/fswalk/fswalk2");
  REQUIRE(String(result[1]) == "test/util/effect/fswalk/fswalk2/test2.txt");
  REQUIRE(String(result[2]) == "test/util/effect/fswalk/test.txt");
}

TEST_CASE("regular files only") {
  FilesystemWalker fsw;
  List<FilePath> result;
  fsw.walk(result, "test/util/effect/fswalk");
  result.sort();

  REQUIRE(result[0] == "test/util/effect/fswalk/fswalk2/test2.txt");
  REQUIRE(result[1] == "test/util/effect/fswalk/test.txt");
}

TEST_SUITE_END();
