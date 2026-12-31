#include "main.hpp"

#include "builtin/data/builtin_type.hpp"
#include "const/data/constant_type.hpp"
#include "const/logic/main.hpp"
#include "decl/data/global_var_decl.hpp"
#include "decl/data/module_analysis_context.hpp"
#include "decl/data/scope.hpp"
#include "expr/logic/main.hpp"
#include "interp/logic/eval.hpp"
#include "interp/logic/util.hpp"
#include "loader/logic/util.hpp"
#include "module/data/global_var_item.hpp"
#include "parser/data/node_type_list.hpp"
#include "type/data/type_type.hpp"

namespace amelia {

namespace {

bool try_infer_global_var_decl_type_from_specifier(SemaContext &ctx, GlobalVarDecl &decl) {
  if (!decl.type_specifier.has_value()) {
    return false;
  }

  auto type_expr =
      build_type_expression(ctx, decl.ctx.value()->root_scope, decl.type_specifier.value());
  decl.var.value()->type = type_expr->type->as<TypeType>().type;
  return true;
}

void error_if_unknown_type_assigned(Declaration &decl) {
  if (decl.type.value()->has_value() && is_unknown_type(decl.type.value()->value())) {
    // TODO: proper error message
    throw_unreachable();
  }
}

void assign_unknown_type_to_decl(Declaration &decl) {
  set_inferred_decl_type(decl, make_unknown_type());
}

void assign_unknown_value(Declaration &decl) { set_decl_value(decl, make_unknown_value()); }

Flex<Expression> build_expr_for_decl(
    SemaContext &ctx, Scope &scope, Declaration &decl, NodeRef expr_node
) {
  auto expr = build_expression(ctx, scope, expr_node);
  if (is_decl_type_inferred(decl)) {
    expr = require_coerce(move(expr), get_inferred_decl_type(decl).value());
  }
  return expr;
}

void evaluate_expr_for_decl(
    SemaContext &ctx, Scope &scope, Declaration &decl, Flex<Expression> expr
) {
  assign_unknown_value(decl);
  set_decl_value(decl, evaluate_expression(ctx, scope, move(expr)));
}

void typecheck_top_level_decl(SemaContext &ctx, GlobalVarDecl &decl) {
  auto node = unwrap_decl(decl.node);
  auto &scope = decl.ctx.value()->root_scope;

  if (node.is<LetDeclNode>()) {
    const auto &let_decl_node = node.as<LetDeclNode>();
    if (let_decl_node.inits.size() != 1) {
      throw_not_implemented();
    }

    const auto init = node.get(let_decl_node.inits[0]);

    // TODO: other kinds of initializers
    auto init_expr_node = init.get(init.as<InitializerNode>().expr.value());

    auto expr = build_expr_for_decl(ctx, scope, decl, init_expr_node);
    set_inferred_decl_type(decl, remove_const_type(expr->type));
    evaluate_expr_for_decl(ctx, scope, decl, move(expr));
  } else if (node.is<ConstDeclNode>()) {
    const auto &const_decl_node = node.as<ConstDeclNode>();
    if (const_decl_node.inits.size() != 1) {
      throw_not_implemented();
    }

    const auto init = node.get(const_decl_node.inits[0]);

    // TODO: other kinds of initializers
    auto init_expr_node = init.get(init.as<InitializerNode>().expr.value());

    auto expr = build_expr_for_decl(ctx, scope, decl, init_expr_node);
    set_inferred_decl_type(decl, remove_const_type(expr->type));
    evaluate_expr_for_decl(ctx, scope, decl, move(expr));
  } else if (node.is<ConstexprDeclNode>()) {
    const auto &constexpr_decl_node = node.as<ConstexprDeclNode>();
    if (constexpr_decl_node.inits.size() != 1) {
      throw_not_implemented();
    }

    const auto init = node.get(constexpr_decl_node.inits[0]);

    // TODO: other kinds of initializers
    auto init_expr_node = init.get(init.as<InitializerNode>().expr.value());

    auto expr = build_expr_for_decl(ctx, scope, decl, init_expr_node);
    evaluate_expr_for_decl(ctx, scope, decl, expr);
    set_inferred_decl_type(decl, make_constant_type(get_decl_value(decl).value()));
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

void typecheck_constexpr_decl(SemaContext &ctx, Declaration &decl) {
  if (is_decl_typechecked(decl)) {
    return;
  }

  error_if_unknown_type_assigned(decl);
  assign_unknown_type_to_decl(decl);

  if (decl.is<GlobalVarDecl>()) {
    typecheck_top_level_decl(ctx, decl.as<GlobalVarDecl>());
  } else {
    throw_not_implemented();
  }
}

} // namespace

bool is_constexpr_decl(const Declaration &decl) {
  if (decl.is<GlobalVarDecl>()) {
    return decl.as<GlobalVarDecl>().var.value()->kind == VariableKind::Constexpr;
  }

  throw_not_implemented();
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

void set_inferred_decl_type(Declaration &decl, Flex<Type> type) {
  if (decl.is<GlobalVarDecl>()) {
    auto &global_var_decl = decl.as<GlobalVarDecl>();
    *global_var_decl.type.value() = type;
  } else {
    throw_not_implemented();
  }
}

Option<Ref<Declaration>> lookup_decl(SemaContext &ctx, Scope &scope, const String &name) {
  auto found_decl = find_decl(scope, name);

  if (found_decl.has_value()) {
    auto &decl = *found_decl.value();
    infer_decl_type(ctx, decl);
    return decl;
  }

  return {};
}

bool is_decl_typechecked(const Declaration &decl) {
  if (decl.is<GlobalVarDecl>()) {
    return decl.as<GlobalVarDecl>().var.value()->value.has_value();
  }

  throw_not_implemented();
}

Option<Flex<Type>> get_inferred_decl_type(Declaration &decl) { return *decl.type.value(); }

bool is_decl_type_inferred(Declaration &decl) {
  auto inferred_type = get_inferred_decl_type(decl);
  return inferred_type.has_value() && !is_unknown_type(inferred_type.value());
}

void infer_decl_type(SemaContext &ctx, Declaration &decl) {
  if (is_decl_type_inferred(decl)) {
    return;
  }

  if (is_constexpr_decl(decl)) {
    typecheck_constexpr_decl(ctx, decl);
    return;
  }

  error_if_unknown_type_assigned(decl);
  assign_unknown_type_to_decl(decl);

  if (!try_infer_decl_type_from_specifier(ctx, decl) || is_constexpr_decl(decl)) {
    typecheck_decl(ctx, decl);
  }
}

void typecheck_decl(SemaContext &ctx, Declaration &decl) {
  if (is_decl_typechecked(decl)) {
    return;
  }

  if (is_constexpr_decl(decl)) {
    typecheck_constexpr_decl(ctx, decl);
    return;
  }

  if (!is_decl_type_inferred(decl)) {
    assign_unknown_type_to_decl(decl);
    try_infer_decl_type_from_specifier(ctx, decl);
  }

  if (decl.is<GlobalVarDecl>()) {
    typecheck_top_level_decl(ctx, decl.as<GlobalVarDecl>());
  } else {
    throw_not_implemented();
  }
}

Option<Flex<Value>> get_decl_value(Declaration &decl) {
  if (decl.is<GlobalVarDecl>()) {
    auto &val = decl.as<GlobalVarDecl>().var.value()->value;
    if (val.has_value()) {
      return val.value();
    }
    return {};
  }

  throw_not_implemented();
}

bool decl_has_value(Declaration &decl) { return get_decl_value(decl).has_value(); }

void set_decl_value(Declaration &decl, Flex<Value> value) {
  if (decl.is<GlobalVarDecl>()) {
    decl.as<GlobalVarDecl>().var.value()->value = move(value);
  } else {
    throw_not_implemented();
  }
}

} // namespace amelia
