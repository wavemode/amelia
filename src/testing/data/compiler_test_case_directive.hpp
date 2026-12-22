#pragma once

#include "util/data/string.hpp"

namespace amelia {

struct CompilerTestCaseDirective {
  String name;
  String header;
  String body;
};

} // namespace amelia
