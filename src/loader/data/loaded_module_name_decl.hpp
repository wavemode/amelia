#pragma once

#include "loader/data/loaded_top_level_decl.hpp"

namespace amelia {

struct LoadedModuleNameDecl : LoadedTopLevelDecl {
  LoadedModuleNameDecl(LoadedTopLevelDecl &&base, String &&name)
      : LoadedTopLevelDecl(move(base)), name(name) {}

  String name;
};

} // namespace amelia
