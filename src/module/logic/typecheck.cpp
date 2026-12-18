#include "typecheck.hpp"

#include "const/data/constant_type.hpp"
#include "expr/logic/build.hpp"
#include "interp/logic/eval.hpp"
#include "loader/data/node_ref.hpp"
#include "sema/data/global_var_decl.hpp"
#include "sema/data/sema_context.hpp"

namespace amelia {

void typecheck_top_level_variable_decl(SemaContext &ctx, ModuleType &module, NodeRef node) {
  if (node.is<LetDeclNode>()) {
    const auto &let_decl_node = node.as<LetDeclNode>();
    if (let_decl_node.inits.size() != 1) {
      throw_not_implemented();
    }

    const auto init = node.get(let_decl_node.inits[0]);
    if (!init.as<InitializerNode>().expr.has_value()) {
      // top-level variables are supposed to always have an initializer
      throw_not_implemented();
    }

    const auto pattern = init.get(init.as<InitializerNode>().pattern);
    if (!pattern.is<IdentifierPatternNode>()) {
      throw_not_implemented();
    }

    if (pattern.as<IdentifierPatternNode>().type_annotation.has_value()) {
      throw_not_implemented();
    }

    // TODO: parent module
    auto &var_decl =
        module.scope.decls.get(String(node.get(pattern.as<IdentifierPatternNode>().identifier)))
            ->as<GlobalVarDecl>();

    if (var_decl.value.has_value()) {
      if (is_unknown_value(var_decl.value.value())) {
        // this indicates that we can't evaluate this item.
        // TODO: come up with a good error message.
        throw_not_implemented();
      }

      // TODO: this should be a continue rather than a return, once we support multiple initializers
      return;
    }

    var_decl.kind = VariableKind::Let; // TODO: determine actual kind

    var_decl.initializer =
        build_expression(ctx, module.scope, node.get(init.as<InitializerNode>().expr.value()));
    var_decl.type = var_decl.initializer.value()->type->as<ConstantType>().type;
    var_decl.value = evaluate_expression(ctx, module.scope, var_decl.initializer.value());

    return;
  }

  throw_not_implemented();
}

} // namespace amelia
