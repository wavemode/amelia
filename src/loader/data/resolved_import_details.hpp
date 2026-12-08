#pragma once

#include "util/data/ref.hpp"

namespace amelia {

struct ModuleResolutionResult;
class String;

struct ResolvedImportDetails {
  Ref<ModuleResolutionResult> target_module;
  Option<ConstRef<String>> name;
};

} // namespace amelia
