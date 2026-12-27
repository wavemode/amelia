#include "main.hpp"

#include "builtin/data/builtin_type.hpp"
#include "builtin/logic/main.hpp"
#include "const/data/const_coerce_expr.hpp"
#include "const/data/constant_type.hpp"
#include "decl/data/declaration.hpp"
#include "expr/logic/main.hpp"
#include "interp/data/integer_value.hpp"
#include "interp/logic/eval.hpp"
#include "type/logic/main.hpp"
#include "util/data/char_iterator.hpp"
#include "util/data/flex.hpp"

namespace amelia {

Flex<Type> remove_const_type(const ConstantType &type) { return type.type; }

void remove_const_type_from_decl(Declaration &decl) {
  Option<Flex<Type>> &type_opt = decl.type.value();
  if (!type_opt.has_value()) {
    return;
  }

  Flex<Type> &type = type_opt.value();
  if (!type->is<ConstantType>()) {
    return;
  }

  type = remove_const_type(type->as<ConstantType>());
}

bool unify_const_type(Type &from, Type &to) {
  auto &from_const_type = from.as<ConstantType>();
  if (to.is<ConstantType>()) {
    return values_equal(from_const_type.value, to.as<ConstantType>().value);
  }
  auto result = unify_types(from_const_type.type, to);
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

  return try_coerce(move(expr), from.type, move(to));
}

} // namespace amelia
