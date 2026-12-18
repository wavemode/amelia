#include "typechecker.hpp"

#include "decl/data/global_var_decl.hpp"
#include "decl/data/module_scope.hpp"
#include "module/logic/analysis.hpp"

namespace amelia {

namespace {

void typecheck_global_var_decl(SemaContext &ctx, ModuleScope &scope, GlobalVarDecl &decl) {
  if (decl.type.has_value()) {
    return;
  }

  if (decl.node.is<LetDeclNode>()) {
    // TODO: look for type annotation for this specific decl, then fall back to analyzing entire let
    // decl
    analyze_top_level_variable_decl(ctx, scope.module.value(), decl.node);
  }

  throw_not_implemented();
}

} // namespace

void typecheck_declaration(SemaContext &ctx, Scope &scope, Declaration &decl) {
  if (decl.is<GlobalVarDecl>()) {
    typecheck_global_var_decl(ctx, scope.as<ModuleScope>(), decl.as<GlobalVarDecl>());
    return;
  }

  throw_not_implemented();
}

} // namespace amelia
