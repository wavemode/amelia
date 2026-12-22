#pragma once

#include "util/data/text.hpp"

namespace amelia {

struct CompilerTestCaseDirective {
  Text name;
  Text header;
  Text body;
};

} // namespace amelia
