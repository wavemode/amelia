#pragma once

#include "loader/data/loaded_declaration_visibility.hpp"
#include "loader/data/module_resolution_state.hpp"
#include "loader/data/named_import_details.hpp"
#include "loader/data/resolved_import_details.hpp"
#include "source/data/location.hpp"
#include "source/data/module_name.hpp"
#include "util/data/map.hpp"

namespace amelia {

struct LoadedSubmoduleDecl;
struct ModuleFileDetails;
struct LoadedModuleBody;
struct LoadedTopLevelDecl;
class Serialize;

struct ModuleResolutionResult : Dynamic {
  ModuleResolutionResult(
      ConstRef<ModuleFileDetails> file, ConstRef<LoadedModuleBody> body, const Location &location
  )
      : file(file), body(body), location(location) {}
  ConstRef<ModuleFileDetails> file;
  ConstRef<LoadedModuleBody> body;
  Location location;
  LoadedDeclarationVisibility visibility;
  Map<String, Ref<ModuleResolutionResult>> submodules;

  Map<String, List<ConstRef<LoadedTopLevelDecl>>> decls;
  Map<String, NamedImportDetails> named_imports;

  Map<String, ResolvedImportDetails> resolved_imports;

  Map<ModuleName, Ref<ModuleResolutionResult>> lookup_cache;

  Option<Ref<ModuleResolutionResult>> cached_parent;
  Option<ConstRef<LoadedSubmoduleDecl>> parent_submodule_decl;

  ModuleResolutionState state = ModuleResolutionState::NEW;
  bool is_parent_cached = false;
};

Serialize serialize_module_resolution_result(const ModuleResolutionResult &result);

} // namespace amelia
