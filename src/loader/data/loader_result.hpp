#pragma once

#include "loader/data/module_resolution_result.hpp"
#include "resolved_module_candidate_list.hpp"
#include "source/data/module_name.hpp"
#include "util/data/box.hpp"
#include "util/data/file_path.hpp"
#include "util/data/map.hpp"

namespace amelia {

struct LoaderResult {
  Map<ModuleName, ResolvedModuleCandidateList> modules;
  Map<FilePath, Box<ModuleFileDetails>> files;
};

} // namespace amelia
