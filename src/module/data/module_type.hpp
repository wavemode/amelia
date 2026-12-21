#pragma once

#include "module/data/module_item.hpp"
#include "sema/data/scope.hpp"
#include "type/data/type.hpp"

namespace amelia {

struct ModuleFileContents;
class Serialize;

struct ModuleType : Type {
  ModuleName name;
  Map<String, Box<ModuleItem>> items;

  Serialize serialize() const override;
};

} // namespace amelia
