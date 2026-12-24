#include "main.hpp"
#include "decl/logic/main.hpp"
#include "type/logic/main.hpp"

#include "builtin/data/builtin_type.hpp"
#include "const/data/constant_type.hpp"
#include "decl/data/declaration.hpp"
#include "expr/data/identifier_expr.hpp"
#include "interp/data/type_value.hpp"
#include "literal/logic/build.hpp"
#include "loader/data/node_ref.hpp"
#include "parser/data/node_type.hpp"
#include "type/data/builtin_type_expr.hpp"
#include "type/data/type_type.hpp"
#include "util/data/flex.hpp"
#include "util/data/utility.hpp"

namespace amelia {

namespace {

Flex<Expression> build_builtin_type_expression(SemaContext &ctx, Scope &scope, NodeRef node) {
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
  case BuiltinKind::StaticTypeCtor:
    type = make_statictypector_type();
    break;
  default:
    throw_unreachable();
  }

  auto result = emplace_flex<BuiltinTypeExpr>();
  result->type = make_type_type(move(type));
  result->node_id = node.id.value();
  return result;
}

Flex<Expression> build_identifier_expression(SemaContext &ctx, Scope &scope, NodeRef node) {
  String name(node);
  auto &decl = lookup_decl(ctx, scope, name, node.id.value());
  auto result = emplace_flex<IdentifierExpr>();
  result->type = decl.type.value()->value().weak();
  result->name = move(name);
  return result;
}

} // namespace

Option<Flex<Expression>> try_coerce(Flex<Expression> expr, Flex<Type> target) {
  if (unify_types(expr->type, target)) {
    return expr;
  }

  throw_not_implemented();
}

Flex<Expression> require_coerce(Flex<Expression> expr, Flex<Type> target) {
  auto result = try_coerce(move(expr), move(target));
  if (result.has_value()) {
    return move(result.value());
  }
  throw_not_implemented();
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
    return build_builtin_type_expression(ctx, scope, node);
  default:
    throw_not_implemented();
  }
}

Flex<Expression> build_type_expression(SemaContext &ctx, Scope &scope, NodeRef node) {
  switch (node.type()) {
  case NodeType::IdentifierNode:
    return build_identifier_expression(ctx, scope, node);
  case NodeType::BuiltinTypeNode:
    return build_builtin_type_expression(ctx, scope, node);
  default:
    throw_not_implemented();
  }
}

void build_expression_for_decl(SemaContext &ctx, Declaration &decl, NodeRef expr_node) {
  throw_not_implemented();
}

} // namespace amelia
