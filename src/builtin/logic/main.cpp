#include "main.hpp"

#include "builtin/data/builtin_coerce_expr.hpp"
#include "builtin/data/builtin_type.hpp"
#include "expr/data/expression.hpp"
#include "util/data/flex.hpp"
#include "util/data/option.hpp"

namespace amelia {

namespace {

Flex<Expression> make_builtin_coerce_expr(Flex<Expression> expr, Flex<Type> target) {
  auto result = emplace_flex<BuiltinCoerceExpr>();
  result->type = move(target);
  result->expr = move(expr);
  return result;
}

} // namespace

Option<Flex<Expression>> try_coerce_builtin(Flex<Expression> expr, Flex<Type> target) {
  if (expr->type->is<BuiltinType>()) {
    switch (expr->type->as<BuiltinType>().kind) {
    case BuiltinKind::Byte:
      break;
    case BuiltinKind::UByte:
      break;
    case BuiltinKind::Short:
      break;
    case BuiltinKind::UShort:
      break;
    case BuiltinKind::Int:
      break;
    case BuiltinKind::UInt:
      break;
    case BuiltinKind::Long:
      break;
    case BuiltinKind::ULong:
      break;
    case BuiltinKind::USize:
      break;
    case BuiltinKind::Float:
      break;
    case BuiltinKind::Double:
      break;
    case BuiltinKind::Bool:
      break;
    case BuiltinKind::Char:
      break;
    case BuiltinKind::Str:
      break;
    case BuiltinKind::Null:
      break;
    case BuiltinKind::Never:
      break;
    case BuiltinKind::Unknown:
      break;
    case BuiltinKind::BitintCtor:
      break;
    case BuiltinKind::UBitintCtor:
      break;
    case BuiltinKind::ConstCtor:
      break;
    }
  }
  throw_not_implemented();
}

} // namespace amelia
