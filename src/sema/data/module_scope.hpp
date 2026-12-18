#pragma once

#include "sema/data/scope.hpp"

namespace amelia {

struct ModuleType;

struct ModuleScope : Scope {
  Option<Ref<ModuleType>> module;
};

} // namespace amelia
