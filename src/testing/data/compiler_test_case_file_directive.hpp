#pragma once

#include "util/data/file_path.hpp"
#include "util/data/text.hpp"

namespace amelia {

struct CompilerTestCaseFileDirective {
  FilePath path;
  Text contents;
};

} // namespace amelia
