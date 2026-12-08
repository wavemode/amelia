#pragma once

#include "util/data/ref.hpp"

namespace amelia {

struct ImportDetails;
struct ModuleResolutionResult;

struct ResolvedImportDetails {
  Ref<ImportDetails> details;
  Ref<ModuleResolutionResult> target_module;
};

} // namespace amelia
