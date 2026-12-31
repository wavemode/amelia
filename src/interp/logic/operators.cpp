#include "operators.hpp"

#include "interp/data/integer_value.hpp"
#include "util/data/flex.hpp"

namespace amelia {

namespace {

Flex<IntegerValue> apply_unary_op_to_integer_value(
    const IntegerValue &value, UnaryOperatorKind kind
) {
  Flex<IntegerValue> result = Flex<IntegerValue>::invalid();

  switch (kind) {
  case UnaryOperatorKind::Negate:
    result = emplace_flex<IntegerValue>(-value.num);
  default:
    throw_unreachable();
  }

  return result;
}

} // namespace

Flex<Value> apply_unary_op_to_value(const Value &value, UnaryOperatorKind kind) {
  switch (kind) {
  case UnaryOperatorKind::Negate:
    return apply_unary_op_to_integer_value(value.as<IntegerValue>(), kind);
  }
}

} // namespace amelia
