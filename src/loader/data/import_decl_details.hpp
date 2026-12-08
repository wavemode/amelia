#pragma once

#include "util/data/ref.hpp"

namespace amelia {

struct ModuleFileContents;
struct LoadedImportDecl;

struct ImportDeclDetails {
  ConstRef<ModuleFileContents> file;
  ConstRef<LoadedImportDecl> decl;
};

} // namespace amelia
