#pragma once

#include "loader/data/import_details.hpp"

namespace amelia {

struct ModuleResolutionResult;

struct ResolvedImportDetails {
  ImportDetails details;
  Ref<ModuleResolutionResult> resolved_module;
};

} // namespace amelia
