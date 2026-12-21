#pragma once

#include "sema/data/declaration.hpp"

namespace amelia {

struct ModuleAnalysisContext;
struct GlobalVarItem;

struct GlobalVarDecl : Declaration {
  Option<Ref<GlobalVarItem>> var;
  Option<Ref<ModuleAnalysisContext>> ctx;
};

} // namespace amelia
