#pragma once

#include <cstdint>

namespace amelia {

class Serialize;

enum class VariableKind : uint8_t {
  Let,
  Const,
  Constexpr,
};

Serialize serialize_variable_kind(VariableKind variable_kind);

} // namespace amelia
