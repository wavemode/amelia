#pragma once
#include "source/data/declaration_visibility.hpp"
#include "source/data/module_name.hpp"

namespace amelia {

struct LoadedDeclarationVisibility {
  DeclarationVisibility visibility = DeclarationVisibility::Default;
  ModuleName scope;
};

} // namespace amelia
