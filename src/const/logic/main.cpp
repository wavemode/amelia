#include "main.hpp"

#include "builtin/logic/main.hpp"
#include "const/data/const_coerce_expr.hpp"
#include "const/data/constant_type.hpp"
#include "decl/data/declaration.hpp"
#include "expr/logic/main.hpp"
#include "expr/logic/operators.hpp"
#include "interp/data/integer_value.hpp"
#include "interp/logic/eval.hpp"
#include "interp/logic/operators.hpp"
#include "type/logic/main.hpp"

#include "interp/logic/util.hpp"
#include "util/data/flex.hpp"

namespace amelia {

Flex<Type> remove_const_type(Flex<Type> type) {
  if (type->is<ConstantType>()) {
    return type->as<ConstantType>().value->type;
  }
  return type;
}

bool unify_const_type(Type &from, Type &to) {
  auto &from_const_type = from.as<ConstantType>();
  if (to.is<ConstantType>()) {
    return values_equal(from_const_type.value, to.as<ConstantType>().value);
  }
  auto result = unify_types(from_const_type.value->type, to);
  return result;
}

Flex<Expression> make_const_coerce_expr(Flex<Expression> expr, Flex<Type> to) {
  auto result = emplace_flex<ConstCoerceExpr>();
  result->expr = move(expr);
  result->type = move(to);
  return result;
}

Option<Flex<Expression>> try_coerce_const_type(
    Flex<Expression> expr, ConstantType &from, Flex<Type> to
) {
  if (from.value->is<IntegerValue>()) {

    const auto &from_value = from.value->as<IntegerValue>().num;

    if (is_fixed_range_integral_type(to) && from_value >= min_value_of_type(to) &&
        from_value <= max_value_of_type(to)) {
      return make_const_coerce_expr(move(expr), to);
    }
  }

  return try_coerce(move(expr), from.value->type, move(to));
}

Option<Flex<Type>> apply_unary_op_to_const(Flex<Type> type, UnaryOperatorKind op_kind) {
  const auto &const_type = type->as<ConstantType>();
  auto result_type = apply_unary_op(const_type.value->type, op_kind);
  if (!result_type.has_value()) {
    return {};
  }
  return make_constant_type(
      value_with_type(apply_unary_op_to_value(const_type.value, op_kind), move(result_type.value()))
  );
}

} // namespace amelia
