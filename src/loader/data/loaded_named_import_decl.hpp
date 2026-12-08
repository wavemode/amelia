#pragma once

#include "loader/data/loaded_import_decl.hpp"
#include "loader/data/loaded_named_import_item.hpp"
#include "util/data/list.hpp"

namespace amelia {

struct LoadedNamedImportDecl : LoadedImportDecl {
  LoadedNamedImportDecl(LoadedImportDecl &&base, List<LoadedNamedImportItem> &&items)
      : LoadedImportDecl(move(base)), items(move(items)) {}

  List<LoadedNamedImportItem> items;
};

} // namespace amelia
