#pragma once

#include "loader/data/module_file_details.hpp"
#include "loader/data/resolved_module_candidate_list.hpp"
#include "source/data/module_name.hpp"
#include "util/data/box.hpp"
#include "util/data/file_path.hpp"
#include "util/data/map.hpp"

namespace amelia {

class Serialize;

struct LoaderResult {
  Map<ModuleName, ResolvedModuleCandidateList> modules;
  Map<FilePath, Box<ModuleFileDetails>> files;
};

Serialize serialize_loader_result(const LoaderResult &result);

} // namespace amelia
