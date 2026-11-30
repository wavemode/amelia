#pragma once

#include "loader/data/loaded_module_layout.hpp"
#include "util/data/ref.hpp"

namespace amelia {

struct ResolvedImportItem {
  Option<Ref<LoadedModuleLayout>> module;
  String name;
  Option<String> alias;
};

} // namespace amelia
