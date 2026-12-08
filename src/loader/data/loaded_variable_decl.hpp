#pragma once

#include "loader/data/loaded_top_level_decl.hpp"

namespace amelia {

struct LoadedVariableDecl : LoadedTopLevelDecl {
  LoadedVariableDecl(LoadedTopLevelDecl &&base, List<String> &&names)
      : LoadedTopLevelDecl(move(base)), names(move(names)) {}

  List<String> names;
};

} // namespace amelia
