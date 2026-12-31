#include "build.hpp"

#include <climits>

#include "bitint/data/bitint_type.hpp"
#include "builtin/data/builtin_type.hpp"
#include "const/data/constant_type.hpp"
#include "interp/data/integer_value.hpp"
#include "interp/logic/util.hpp"
#include "literal/data/literal_expr.hpp"
#include "loader/data/node_ref.hpp"
#include "util/data/flex.hpp"
#include "util/data/integer.hpp"

namespace amelia {

namespace {

Flex<Type> make_bitint_type(const Integer &value) {
  Integer working_value = value.abs() - (value < 0 ? 1 : 0);
  uint32_t bits_needed = 1;
  while (working_value != 0) {
    working_value >>= 1;
    bits_needed++;
  }

  uint32_t power_of_2_bits_needed = 1;
  while (power_of_2_bits_needed < bits_needed) {
    power_of_2_bits_needed *= 2;
  }

  auto type = emplace_flex<BitintType>();
  type->bits = power_of_2_bits_needed;
  type->is_signed = true;
  return type;
}

Flex<Type> make_type_for_int_literal(const Integer &value) {
  if (value >= INT32_MIN && value <= INT32_MAX) {
    return make_int_type();
  }
  if (value >= INT64_MIN && value <= INT64_MAX) {
    return make_long_type();
  } else {
    return make_bitint_type(value);
  }
}

} // namespace

Flex<Expression> build_literal_expr(NodeRef node) {
  auto result = emplace_flex<LiteralExpr>();
  result->node = node;

  switch (node.type()) {
  case NodeType::StringLiteralNode:
    throw_not_implemented();
  case NodeType::NumberLiteralNode: {
    auto int_value = Integer(node.as<NumberLiteralNode>().contents);
    auto int_type = make_type_for_int_literal(int_value);
    result->type = make_constant_type(
        value_with_type(emplace_flex<IntegerValue>(move(int_value)), move(int_type))
    );
    break;
  }
  case NodeType::CharLiteralNode:
    throw_not_implemented();
  case NodeType::BooleanLiteralNode:
    throw_not_implemented();
  default:
    throw_unreachable();
  }

  return result;
}

} // namespace amelia
