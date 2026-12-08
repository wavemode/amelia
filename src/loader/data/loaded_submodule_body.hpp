#pragma once

#include "loader/data/loaded_module_body.hpp"

namespace amelia {

struct LoadedSubmoduleBody : LoadedModuleBody {
  LoadedSubmoduleBody(LoadedModuleBody &&base, LoadedDeclarationVisibility &&declaration_visibility)
      : LoadedModuleBody(move(base)), decl_visibility(move(declaration_visibility)) {}

  LoadedDeclarationVisibility decl_visibility;
};

} // namespace amelia
