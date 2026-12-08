#pragma once

#include "loader/data/loaded_submodule_body.hpp"
#include "loader/data/loaded_top_level_decl.hpp"

namespace amelia {

struct LoadedSubmoduleDecl : public LoadedTopLevelDecl {
  LoadedSubmoduleDecl(LoadedTopLevelDecl &&base, Box<LoadedSubmoduleBody> &&body)
      : LoadedTopLevelDecl(move(base)), body(move(body)) {}

  Box<LoadedSubmoduleBody> body;
};
} // namespace amelia
