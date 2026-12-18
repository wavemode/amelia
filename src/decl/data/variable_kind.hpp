#pragma once

#include <cstdint>

namespace amelia {

enum class VariableKind : uint8_t {
  Let,
  Const,
  Constexpr,
};

} // namespace amelia
