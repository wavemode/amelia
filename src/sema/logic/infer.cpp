#include "sema/logic/infer.hpp"

#include "builtin/data/builtin_type.hpp"
#include "sema/data/global_var_decl.hpp"
#include "sema/data/module_scope.hpp"
#include "sema/data/scope.hpp"
#include "sema/logic/typecheck.hpp"

namespace amelia {

namespace {

void infer_global_var_decl(SemaContext &ctx, ModuleScope &scope, GlobalVarDecl &decl) {
  if (decl.node.is<LetDeclNode>()) {
    decl.kind = VariableKind::Let;

    // TODO: look for type annotation for this specific decl, and only then fall back to evaluation

    typecheck_top_level_decl(ctx, scope.module.value(), decl.node);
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
