#pragma once

#include <cstdint>

namespace amelia {

enum class ModuleImportState : uint8_t {
  NEW,
  RESOLUTION_IN_PROGRESS,
  RESOLVED,
};

} // namespace amelia
