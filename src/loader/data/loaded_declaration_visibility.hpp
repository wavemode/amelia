#pragma once

#include "source/data/declaration_visibility.hpp"
#include "source/data/module_name.hpp"
#include "util/data/option.hpp"

namespace amelia {

class Serialize;

struct LoadedDeclarationVisibility {
  DeclarationVisibility visibility = DeclarationVisibility::Default;
  Option<ModuleName> scope;
};

Serialize serialize_loaded_declaration_visibility(const LoadedDeclarationVisibility &visibility);

} // namespace amelia
