#pragma once

#include <cstdint>

namespace amelia {

enum class ModuleResolutionState : uint8_t {
  NEW,
  WILDCARD_IMPORT_IN_PROGRESS,
  WILDCARD_IMPORTS_RESOLVED,
  RESOLVED,
};

} // namespace amelia
