#pragma once

#include "decl/data/declaration.hpp"
#include "expr/data/expression.hpp"

namespace amelia {

struct ModuleAnalysisContext;
struct GlobalVarItem;

struct GlobalVarDecl : Declaration {
  Option<Ref<GlobalVarItem>> var;
  Option<Ref<ModuleAnalysisContext>> ctx;
  Option<NodeRef> type_specifier;
  Option<Flex<Expression>> expr;
};

} // namespace amelia
