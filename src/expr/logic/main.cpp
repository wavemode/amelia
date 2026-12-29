#include "main.hpp"

#include "bitint/data/bitint_type.hpp"
#include "builtin/data/builtin_type.hpp"
#include "builtin/logic/main.hpp"
#include "const/data/constant_type.hpp"
#include "const/logic/main.hpp"
#include "decl/data/declaration.hpp"
#include "decl/data/global_var_decl.hpp"
#include "decl/data/module_analysis_context.hpp"
#include "decl/logic/main.hpp"
#include "expr/data/identifier_expr.hpp"
#include "literal/logic/build.hpp"
#include "loader/data/node_ref.hpp"
#include "module/data/global_var_item.hpp"
#include "parser/data/node_type.hpp"
#include "sema/data/type_error.hpp"
#include "type/data/builtin_type_expr.hpp"
#include "type/data/type_type.hpp"
#include "type/logic/main.hpp"
#include "util/data/flex.hpp"
#include "util/data/serialize.hpp"
#include "util/data/utility.hpp"

namespace amelia {

namespace {

Flex<Expression> build_builtin_type_expression(NodeRef node) {
  Flex<Type> type = Flex<Type>::invalid();
  switch (node.as<BuiltinTypeNode>().kind) {
  case BuiltinKind::Byte:
    type = make_byte_type();
    break;
  case BuiltinKind::UByte:
    type = make_ubyte_type();
    break;
  case BuiltinKind::Short:
    type = make_short_type();
    break;
  case BuiltinKind::UShort:
    type = make_ushort_type();
    break;
  case BuiltinKind::Int:
    type = make_int_type();
    break;
  case BuiltinKind::UInt:
    type = make_uint_type();
    break;
  case BuiltinKind::Long:
    type = make_long_type();
    break;
  case BuiltinKind::ULong:
    type = make_ulong_type();
    break;
  case BuiltinKind::USize:
    type = make_usize_type();
    break;
  case BuiltinKind::Float:
    type = make_float_type();
    break;
  case BuiltinKind::Double:
    type = make_double_type();
    break;
  case BuiltinKind::Bool:
    type = make_bool_type();
    break;
  case BuiltinKind::Char:
    type = make_char_type();
    break;
  case BuiltinKind::Str:
    type = make_str_type();
    break;
  case BuiltinKind::Null:
    type = make_null_type();
    break;
  case BuiltinKind::Never:
    type = make_never_type();
    break;
  case BuiltinKind::Unknown:
    type = make_unknown_type();
    break;
  case BuiltinKind::BitintCtor:
    type = make_bitintctor_type();
    break;
  case BuiltinKind::UBitintCtor:
    type = make_ubitintctor_type();
    break;
  case BuiltinKind::ConstCtor:
    type = make_constctor_type();
    break;
  case BuiltinKind::TypeCtor:
    type = make_typector_type();
    break;
  default:
    throw_unreachable();
  }

  auto result = emplace_flex<BuiltinTypeExpr>();
  result->type = make_type_type(move(type));
  result->node = node;
  return result;
}

Flex<Expression> build_identifier_expression(SemaContext &ctx, Scope &scope, NodeRef node) {
  String name(node);
  auto found_decl = lookup_decl(ctx, scope, name);
  if (!found_decl.has_value()) {
    // TODO: error message
    throw_unreachable();
  }
  auto &decl = *found_decl.value();
  auto result = emplace_flex<IdentifierExpr>();
  result->type = decl.type.value()->value().weak();
  result->name = move(name);
  result->node = node;
  return result;
}

} // namespace

Option<Flex<Expression>> try_coerce(Flex<Expression> expr, Type &from, Flex<Type> to) {
  if (unify_types(from, to)) {
    return expr;
  }

  if (from.is<ConstantType>()) {
    return try_coerce_const_type(move(expr), from.as<ConstantType>(), move(to));
  }

  if (from.is<BuiltinType>() || from.is<BitintType>()) {
    return try_coerce_builtin(move(expr), from, move(to));
  }

  throw_not_implemented();
}

Option<Flex<Expression>> try_coerce(Flex<Expression> expr, Flex<Type> to) {
  auto &expr_type = expr->type;
  return try_coerce(move(expr), expr_type, move(to));
}

Flex<Expression> require_coerce(
    Flex<Expression> expr, Flex<Type> target, const Location &error_location
) {
  auto result = try_coerce(expr, target);
  if (result.has_value()) {
    return move(result.value());
  }

  String error_message("Could not coerce expression of type '");
  expr->type->serialize().to_string(error_message);
  error_message.append("' to expected type '");
  target->serialize().to_string(error_message);
  error_message.append('\'');
  throw TypeError(error_location, move(error_message));
}

Flex<Expression> build_expression(SemaContext &ctx, Scope &scope, NodeRef node) {
  switch (node.type()) {
  case NodeType::StringLiteralNode:
  case NodeType::NumberLiteralNode:
  case NodeType::CharLiteralNode:
  case NodeType::BooleanLiteralNode:
    return build_literal_expr(node);
  case NodeType::IdentifierNode:
    return build_identifier_expression(ctx, scope, node);
  case NodeType::BuiltinTypeNode:
    return build_builtin_type_expression(node);
  default:
    throw_not_implemented();
  }
}

Flex<Expression> build_type_expression(SemaContext &ctx, Scope &scope, NodeRef node) {
  auto result = build_expression(ctx, scope, node);
  if (!result->type->is<TypeType>()) {
    // TODO: error message
    throw_unreachable();
  }
  return result;
}

bool decl_has_expression(Declaration &decl) {
  if (decl.is<GlobalVarDecl>()) {
    return decl.as<GlobalVarDecl>().expr.has_value();
  }

  throw_not_implemented();
}

void build_expression_for_decl(SemaContext &ctx, Declaration &decl, NodeRef expr_node) {
  if (decl_has_expression(decl)) {
    return;
  }

  if (decl.is<GlobalVarDecl>()) {
    auto &global_var_decl = decl.as<GlobalVarDecl>();
    if (global_var_decl.expr.has_value()) {
      return;
    }
    auto result = build_expression(ctx, global_var_decl.ctx.value()->root_scope, expr_node);
    if (global_var_decl.var.value()->type.has_value()) {
      result = require_coerce(
          move(result), global_var_decl.var.value()->type.value(), expr_node.location()
      );
    }
    global_var_decl.expr = move(result);
  } else {
    throw_not_implemented();
  }
}

} // namespace amelia