#pragma once

#include "loader/data/loaded_import_decl.hpp"
#include "source/data/module_name.hpp"
#include "util/data/box.hpp"
#include "util/data/list.hpp"

namespace amelia {

struct LoadedModuleBody : Dynamic {
  LoadedModuleBody(
      ModuleName &&name,
      List<Box<LoadedImportDecl>> &&import_decls,
      List<Box<LoadedTopLevelDecl>> &&top_level_decls
  )
      : name(move(name)), import_decls(move(import_decls)), top_level_decls(move(top_level_decls)) {
  }

  ModuleName name;
  List<Box<LoadedImportDecl>> import_decls;
  List<Box<LoadedTopLevelDecl>> top_level_decls;
};

} // namespace amelia
