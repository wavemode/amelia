#pragma once

#include "module/data/module_type.hpp"
#include "source/data/module_name.hpp"
#include "util/data/map.hpp"

namespace amelia {

struct SemaResult {
  Map<ModuleName, Box<ModuleType>> modules;

  Serialize serialize() const;
};

} // namespace amelia
