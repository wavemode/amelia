#pragma once

#include "loader/data/loaded_top_level_decl.hpp"

namespace amelia {

struct LoadedImportDecl : LoadedTopLevelDecl {
  LoadedImportDecl(LoadedTopLevelDecl &&base, ModuleName &&module_name)
      : LoadedTopLevelDecl(move(base)), module_name(move(module_name)) {}

  ModuleName module_name;
};

} // namespace amelia
