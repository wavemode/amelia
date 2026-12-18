#include "sema/logic/infer.hpp"

#include "builtin/data/builtin_type.hpp"
#include "module/logic/typecheck.hpp"
#include "sema/data/global_var_decl.hpp"
#include "sema/data/module_scope.hpp"
#include "sema/data/scope.hpp"

namespace amelia {

namespace {

void infer_global_var_decl(SemaContext &ctx, ModuleScope &scope, GlobalVarDecl &decl) {
  if (decl.node.is<LetDeclNode>()) {
    // TODO: look for type annotation for this specific decl, then fall back to analyzing entire let
    // decl
    typecheck_top_level_variable_decl(ctx, scope.module.value(), decl.node);
  } else {
    throw_not_implemented();
  }
}

} // namespace

void infer_declaration(SemaContext &ctx, Scope &scope, Declaration &decl) {
  if (decl.type.has_value()) {
    if (is_unknown_type(decl.type.value())) {
      // this indicates that we can't infer the type of this term.
      // come up with a good error msg
      throw_not_implemented();
    }
    return;
  }

  decl.type = make_unknown_type();

  if (decl.is<GlobalVarDecl>()) {
    infer_global_var_decl(ctx, scope.as<ModuleScope>(), decl.as<GlobalVarDecl>());
  } else {
    throw_not_implemented();
  }
}

} // namespace amelia
