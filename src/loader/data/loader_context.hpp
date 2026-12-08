#pragma once

#include "loader/data/loader_settings.hpp"
#include "loader/data/module_resolution_result.hpp"
#include "source/data/module_name.hpp"
#include "util/data/set.hpp"

namespace amelia {

struct LoaderContext {
  LoaderSettings settings;
  Map<FilePath, Box<ModuleFileDetails>> loaded_files;
  Set<ModuleName> seen_module_names;
  Map<ModuleName, List<Box<ModuleResolutionResult>>> resolved_modules;
};

} // namespace amelia
