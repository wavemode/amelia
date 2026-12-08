#pragma once

#include "loader/data/loaded_import_decl.hpp"
#include "loader/data/module_file_contents.hpp"
#include "loader/data/module_import_state.hpp"

namespace amelia {

struct ImportDetails {
  ConstRef<ModuleFileContents> file;
  ConstRef<LoadedImportDecl> decl;
  ModuleImportState state = ModuleImportState::NEW;
};

} // namespace amelia
