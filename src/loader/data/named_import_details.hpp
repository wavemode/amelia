#pragma once

#include "module_import_state.hpp"
#include "util/data/option.hpp"
#include "util/data/ref.hpp"

namespace amelia {

struct ModuleFileContents;
struct LoadedImportDecl;
class String;

struct NamedImportDetails {
  ConstRef<LoadedImportDecl> decl;
  ConstRef<String> imported_name;
  Option<ConstRef<String>> target_name;
  ModuleImportState state = ModuleImportState::NEW;
};

} // namespace amelia
