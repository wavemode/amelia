#include "decl/data/variable_kind.hpp"

#include "util/data/serialize.hpp"

namespace amelia {

Serialize serialize_variable_kind(VariableKind variable_kind) {
  switch (variable_kind) {
  case VariableKind::Let:
    return Serialize::literal("Let");
  case VariableKind::Const:
    return Serialize::literal("Const");
  case VariableKind::Constexpr:
    return Serialize::literal("Constexpr");
  }
}

} // namespace amelia
