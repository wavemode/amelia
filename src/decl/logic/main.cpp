#include "main.hpp"

#include "const/logic/main.hpp"
#include "decl/data/global_var_decl.hpp"
#include "expr/logic/main.hpp"

#include "builtin/data/builtin_type.hpp"
#include "decl/data/module_analysis_context.hpp"
#include "decl/data/scope.hpp"
#include "interp/logic/eval.hpp"
#include "loader/logic/util.hpp"
#include "module/data/global_var_item.hpp"
#include "parser/data/node_type_list.hpp"
#include "type/data/type_type.hpp"

namespace amelia {

namespace {

void typecheck_top_level_decl(SemaContext &ctx, GlobalVarDecl &decl) {
  auto node = unwrap_decl(decl.node);

  if (node.is<LetDeclNode>()) {
    const auto &let_decl_node = node.as<LetDeclNode>();
    if (let_decl_node.inits.size() != 1) {
      throw_not_implemented();
    }

    const auto init = node.get(let_decl_node.inits[0]);
    build_expression_for_decl(ctx, decl, node.get(init.as<InitializerNode>().expr.value()));
    remove_const_type_from_decl(decl);
    evaluate_expr_for_decl(ctx, decl);
  } else {
    throw_not_implemented();
  }
}

Option<Ref<Declaration>> find_decl(Scope &scope, const String &name) {
  Option<Ref<Scope>> current_scope = scope;
  while (current_scope.has_value()) {
    auto found_decl = current_scope.value()->decls.find(name);
    if (found_decl.has_value()) {
      return **found_decl.value();
    }
    current_scope = current_scope.value()->parent;
  }

  // decl not found
  throw_not_implemented();
}

bool try_infer_global_var_decl_type_from_specifier(SemaContext &ctx, GlobalVarDecl &decl) {
  if (!decl.type_specifier.has_value()) {
    return false;
  }

  auto type_expr =
      build_type_expression(ctx, decl.ctx.value()->root_scope, decl.type_specifier.value());
  decl.var.value()->type = type_expr->type->as<TypeType>().type;
  return true;
}

} // namespace

Declaration &lookup_decl(
    SemaContext &ctx, Scope &scope, const String &name, NodeId identifier_node_id
) {
  auto found_decl = find_decl(scope, name);

  if (found_decl.has_value()) {
    auto &decl = *found_decl.value();
    infer_decl_type(ctx, decl);
    return decl;
  }

  // decl not found
  throw_not_implemented();
}

bool is_decl_typechecked(const Declaration &decl) {
  if (decl.is<GlobalVarDecl>()) {
    return decl.as<GlobalVarDecl>().var.value()->value.has_value();
  }

  throw_not_implemented();
}

bool is_decl_type_inferred(const Declaration &decl) {
  return decl.type.value()->has_value() && !is_unknown_type(decl.type.value()->value());
}

void assign_unknown_type_to_decl(Declaration &decl) { *decl.type.value() = make_unknown_type(); }

void error_if_unknown_type_assigned(Declaration &decl) {
  if (decl.type.value()->has_value() && is_unknown_type(decl.type.value()->value())) {
    // TODO: proper error message
    throw_not_implemented();
  }
}

bool try_infer_decl_type_from_specifier(SemaContext &ctx, Declaration &decl) {
  if (is_decl_type_inferred(decl)) {
    return true;
  }

  if (decl.is<GlobalVarDecl>()) {
    return try_infer_global_var_decl_type_from_specifier(ctx, decl.as<GlobalVarDecl>());
  }

  throw_not_implemented();
}

void infer_decl_type(SemaContext &ctx, Declaration &decl) {
  if (is_decl_type_inferred(decl)) {
    return;
  }

  error_if_unknown_type_assigned(decl);
  assign_unknown_type_to_decl(decl);

  if (!try_infer_decl_type_from_specifier(ctx, decl)) {
    typecheck_decl(ctx, decl);
  }
}

void typecheck_decl(SemaContext &ctx, Declaration &decl) {
  if (is_decl_typechecked(decl)) {
    return;
  }

  assign_unknown_type_to_decl(decl);
  try_infer_decl_type_from_specifier(ctx, decl);

  if (decl.is<GlobalVarDecl>()) {
    typecheck_top_level_decl(ctx, decl.as<GlobalVarDecl>());
  } else {
    throw_not_implemented();
  }
}

} // namespace amelia
