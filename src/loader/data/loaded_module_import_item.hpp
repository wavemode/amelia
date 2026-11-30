#pragma once
#include "util/data/option.hpp"
#include "util/data/string.hpp"

namespace amelia {

struct LoadedModuleImportItem {
  String name;
  Option<String> alias;
};

} // namespace amelia
