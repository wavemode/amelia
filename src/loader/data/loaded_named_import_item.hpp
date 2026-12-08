#pragma once

#include "util/data/option.hpp"
#include "util/data/string.hpp"

namespace amelia {

struct LoadedNamedImportItem {
  String name;
  Option<String> alias;
};

} // namespace amelia
