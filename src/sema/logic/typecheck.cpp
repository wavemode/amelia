#include "typecheck.hpp"

#include "const/data/constant_type.hpp"
#include "expr/data/expression.hpp"
#include "expr/logic/build.hpp"
#include "interp/logic/eval.hpp"
#include "loader/data/node_ref.hpp"
#include "loader/logic/util.hpp"
#include "module/data/global_var_item.hpp"
#include "sema/data/global_var_decl.hpp"
#include "sema/data/module_analysis_context.hpp"
#include "sema/data/sema_context.hpp"

namespace amelia {

void typecheck_top_level_decl(SemaContext &ctx, ModuleAnalysisContext &module_ctx, NodeRef node) {
  node = unwrap_decl(node);

  if (node.is<LetDeclNode>()) {
    const auto &let_decl_node = node.as<LetDeclNode>();
    if (let_decl_node.inits.size() != 1) {
      throw_not_implemented();
    }

    const auto init = node.get(let_decl_node.inits[0]);
    if (!init.as<InitializerNode>().expr.has_value()) {
      // top-level variables are always supposed to have an initializer
      // TODO: good error message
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
    auto &var_decl = module_ctx.root_scope.decls
                         .get(String(node.get(pattern.as<IdentifierPatternNode>().identifier)))
                         ->as<GlobalVarDecl>();

    if (var_decl.var.value()->value.has_value()) {
      if (is_unknown_value(var_decl.var.value()->value.value())) {
        // this indicates that we can't evaluate this item.
        // TODO: come up with a good error message.
        throw_not_implemented();
      }

      // TODO: this should be a continue rather than a return, once we support multiple initializers
      return;
    }

    var_decl.var.value()->value = make_unknown_value();

    auto initializer = build_expression(
        ctx, module_ctx.root_scope, node.get(init.as<InitializerNode>().expr.value())
    );

    var_decl.var.value()->type = initializer->type;
    var_decl.var.value()->value = evaluate_expression(ctx, module_ctx.root_scope, initializer);

    return;
  }

  throw_not_implemented();
}
} // namespace amelia
