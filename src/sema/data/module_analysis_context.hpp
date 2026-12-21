#pragma once

#include "loader/data/node_ref.hpp"
#include "scope.hpp"
#include "util/data/ref.hpp"

namespace amelia {

struct ModuleType;

struct ModuleAnalysisContext {
  Ref<ModuleType> module;
  NodeRef root_node;
  Scope root_scope;
};

} // namespace amelia
