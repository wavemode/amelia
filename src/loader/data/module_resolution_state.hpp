#pragma once

#include <cstdint>

namespace amelia {

enum class ModuleResolutionState : uint8_t {
  NEW,
  NAME_POPULATION_IN_PROGRESS,
  NAME_POPULATION_COMPLETE,
  RESOLVED,
};

} // namespace amelia
