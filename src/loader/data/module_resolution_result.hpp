#pragma once

#include "loader/data/resolved_import_item.hpp"
#include "util/data/map.hpp"

namespace amelia {

struct ModuleResolutionResult {
  Option<Ref<LoadedModuleLayout>> loaded_layout;
  Option<LoadedDeclarationVisibility> visibility;
  Option<Map<String, List<Ref<LoadedModuleItemDef>>>> items;
  Option<Map<String, Box<ResolvedImportItem>>> imports;
  Option<Map<String, Box<ResolvedImportItem>>> wildcard_imports;
};

} // namespace amelia
