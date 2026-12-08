#pragma once

#include "loader/data/loaded_top_level_decl.hpp"

namespace amelia {

struct LoadedItemDecl : LoadedTopLevelDecl {
  LoadedItemDecl(LoadedTopLevelDecl &&base, String &&name)
      : LoadedTopLevelDecl(move(base)), name(move(name)) {}

  String name;
};

} // namespace amelia
