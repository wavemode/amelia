#pragma once

#include "decl/data/scope.hpp"
#include "loader/data/node_ref.hpp"
#include "util/data/ref.hpp"

namespace amelia {

struct ModuleType;

struct ModuleAnalysisContext {
  Ref<ModuleType> module;
  NodeRef root_node;
  Scope root_scope;
};

} // namespace amelia
