#pragma once

#include "loader/data/loaded_module_file.hpp"
#include "loader/data/module_resolution_result.hpp"
#include "util/data/box.hpp"
#include "util/data/file_path.hpp"
#include "util/data/map.hpp"

namespace amelia {

struct LoaderResult {
  Map<FilePath, Box<LoadedModuleFile>> files;
  Map<ModuleName, List<Box<ModuleResolutionResult>>> modules;
};

} // namespace amelia
