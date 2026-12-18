#pragma once

#include "scope.hpp"

namespace amelia {

struct ModuleType;

struct ModuleScope : Scope {
  Option<Ref<ModuleType>> module;
};

} // namespace amelia
