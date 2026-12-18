#include "analysis.hpp"

#include "decl/data/global_var_decl.hpp"
#include "loader/data/node_ref.hpp"
#include "sema/data/sema_context.hpp"

namespace amelia {

void analyze_top_level_variable_decl(SemaContext &ctx, ModuleType &module, NodeRef node) {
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
  }

  throw_not_implemented();
}

} // namespace amelia
