#pragma once

#include "decl/data/variable_kind.hpp"
#include "interp/data/value.hpp"
#include "module/data/module_item.hpp"

namespace amelia {

class Serialize;

struct GlobalVarItem : ModuleItem {
  Option<Flex<Value>> value;
  VariableKind kind = VariableKind::Let;

  Serialize serialize() const override;
};

} // namespace amelia
