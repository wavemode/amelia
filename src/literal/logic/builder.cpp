#include "builder.hpp"

#include <climits>

#include "bitint/data/bitint_type.hpp"
#include "builtin/data/builtin_type.hpp"
#include "const/data/constant_type.hpp"
#include "interp/data/bitint_value.hpp"
#include "interp/data/primitive_number_value.hpp"
#include "interp/data/primitive_number_value_kind.hpp"
#include "literal/data/literal_expr.hpp"
#include "loader/data/node_ref.hpp"
#include "util/data/flex.hpp"
#include "util/data/integer.hpp"

namespace amelia {

namespace {

Flex<Type> make_const_type(Flex<Type> const_type_type, Flex<Value> const_type_value) {
  auto const_type = emplace_flex<ConstantType>();
  const_type->type = move(const_type_type);
  const_type->value = move(const_type_value);
  return const_type;
}

Flex<Type> make_primitive_int_const_type(PrimitiveNumberValueKind kind, const Integer &value) {
  auto const_type_type = emplace_flex<BuiltinType>();
  auto const_type_value = emplace_flex<PrimitiveNumberValue>();

  switch (kind) {
  case PrimitiveNumberValueKind::Byte:
    const_type_type->kind = BuiltinKind::Byte;
    const_type_value->value.as_byte = value.to_int8();
    break;
  case PrimitiveNumberValueKind::UByte:
    const_type_type->kind = BuiltinKind::UByte;
    const_type_value->value.as_ubyte = value.to_uint8();
    break;
  case PrimitiveNumberValueKind::Short:
    const_type_type->kind = BuiltinKind::Short;
    const_type_value->value.as_short = value.to_int16();
    break;
  case PrimitiveNumberValueKind::UShort:
    const_type_type->kind = BuiltinKind::UShort;
    const_type_value->value.as_ushort = value.to_uint16();
    break;
  case PrimitiveNumberValueKind::Int:
    const_type_type->kind = BuiltinKind::Int;
    const_type_value->value.as_int = value.to_int32();
    break;
  case PrimitiveNumberValueKind::UInt:
    const_type_type->kind = BuiltinKind::UInt;
    const_type_value->value.as_uint = value.to_uint32();
    break;
  case PrimitiveNumberValueKind::Long:
    const_type_type->kind = BuiltinKind::Long;
    const_type_value->value.as_long = value.to_int64();
    break;
  case PrimitiveNumberValueKind::ULong:
    const_type_type->kind = BuiltinKind::ULong;
    const_type_value->value.as_ulong = value.to_uint64();
    break;
  default:
    throw_runtime_error("make_primitive_const_type: not implemented");
  }

  return make_const_type(move(const_type_type), move(const_type_value));
}

Flex<Type> make_bitint_const_type(const Integer &value) {
  Integer working_value = value.abs();
  uint32_t bits_needed = 0;
  while (working_value != 0) {
    working_value >>= 1;
    bits_needed++;
  }

  uint32_t power_of_2_bits_needed = 1;
  while (power_of_2_bits_needed < bits_needed) {
    power_of_2_bits_needed *= 2;
  }

  auto const_type_type = emplace_flex<BitintType>();
  const_type_type->bits = power_of_2_bits_needed;
  const_type_type->is_signed = true;

  auto const_type_value = emplace_flex<BitintValue>();
  const_type_value->value = value;

  return make_const_type(move(const_type_type), move(const_type_value));
}

Flex<Type> make_const_type_for_int_literal(const Integer &value) {
  if (value >= INT8_MIN && value <= INT8_MAX) {
    return make_primitive_int_const_type(PrimitiveNumberValueKind::Byte, value);
  } else if (value >= 0 && value <= UINT8_MAX) {
    return make_primitive_int_const_type(PrimitiveNumberValueKind::UByte, value);
  } else if (value >= INT16_MIN && value <= INT16_MAX) {
    return make_primitive_int_const_type(PrimitiveNumberValueKind::Short, value);
  } else if (value >= 0 && value <= UINT16_MAX) {
    return make_primitive_int_const_type(PrimitiveNumberValueKind::UShort, value);
  } else if (value >= INT32_MIN && value <= INT32_MAX) {
    return make_primitive_int_const_type(PrimitiveNumberValueKind::Int, value);
  } else if (value >= 0 && value <= UINT32_MAX) {
    return make_primitive_int_const_type(PrimitiveNumberValueKind::UInt, value);
  } else if (value >= INT64_MIN && value <= INT64_MAX) {
    return make_primitive_int_const_type(PrimitiveNumberValueKind::Long, value);
  } else if (value >= 0 && value <= UINT64_MAX) {
    return make_primitive_int_const_type(PrimitiveNumberValueKind::ULong, value);
  } else {
    return make_bitint_const_type(value);
  }
}

} // namespace

Flex<Expression> build_literal_expr(NodeRef node) {
  auto result = emplace_flex<LiteralExpr>();

  switch (node.type()) {
  case NodeType::StringLiteralNode:
    throw_not_implemented();
  case NodeType::NumberLiteralNode:
    result->type = make_const_type_for_int_literal(Integer(node->as_NumberLiteralNode().contents));
    break;
  case NodeType::CharLiteralNode:
    throw_not_implemented();
  case NodeType::BooleanLiteralNode:
    throw_not_implemented();
  default:
    throw_runtime_error("build_literal_expr: not implemented");
  }

  result->node_id = node.id.value();
  return result;
}

} // namespace amelia
