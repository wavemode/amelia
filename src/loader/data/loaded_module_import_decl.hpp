#pragma once

#include "loader/data/loaded_import_decl.hpp"
#include "util/data/option.hpp"

namespace amelia {

struct LoadedModuleImportDecl : LoadedImportDecl {
  LoadedModuleImportDecl(LoadedImportDecl &&base, Option<String> &&alias)
      : LoadedImportDecl(move(base)), alias(move(alias)) {}

  Option<String> alias;
};

} // namespace amelia
