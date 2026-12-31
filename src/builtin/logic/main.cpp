#include "main.hpp"

#include "bitint/data/bitint_type.hpp"
#include "builtin/data/builtin_coerce_expr.hpp"
#include "builtin/data/builtin_type.hpp"
#include "expr/data/expression.hpp"
#include "util/data/flex.hpp"
#include "util/data/integer.hpp"
#include "util/data/option.hpp"

namespace amelia {

namespace {

Integer get_max_value_of_ubitint_type(uint32_t bits) {
  Integer result = 1;
  while (bits > 0) {
    result *= 2;
    --bits;
  }
  --result;
  return result;
}

Integer get_max_value_of_bitint_type(uint32_t bits) {
  Integer result = 1;
  while (bits > 1) {
    result *= 2;
    --bits;
  }
  --result;
  return result;
}

Integer get_min_value_of_bitint_type(uint32_t bits) {
  Integer result = 1;
  while (bits > 1) {
    result *= 2;
    --bits;
  }
  result.negate();
  return result;
}

bool match_bits_and_kind(uint32_t bits, bool is_signed, BuiltinKind kind) {
  switch (bits) {
  case 8:
    if (is_signed) {
      return kind == BuiltinKind::Byte;
    } else {
      return kind == BuiltinKind::UByte;
    }
  case 16:
    if (is_signed) {
      return kind == BuiltinKind::Short;
    } else {
      return kind == BuiltinKind::UShort;
    }
  case 32:
    if (is_signed) {
      return kind == BuiltinKind::Int;
    } else {
      return kind == BuiltinKind::UInt;
    }
  case 64:
    if (is_signed) {
      return kind == BuiltinKind::Long;
    } else {
      return kind == BuiltinKind::ULong;
    }
  default:
    return false;
  }
}

bool unify_builtin(const BuiltinType &from, const Type &to) {
  if (to.is<BitintType>()) {
    const auto &to_bitint_type = to.as<BitintType>();
    return match_bits_and_kind(to_bitint_type.bits, to_bitint_type.is_signed, from.kind);
  }

  if (to.is<BuiltinType>()) {
    return to.as<BuiltinType>().kind == from.kind;
  }

  return false;
}

bool unify_bitint(const BitintType &from, const Type &to) {
  if (to.is<BitintType>()) {
    return from.bits == to.as<BitintType>().bits;
  }

  if (to.is<BuiltinType>()) {
    return match_bits_and_kind(from.bits, from.is_signed, to.as<BuiltinType>().kind);
  }

  return false;
}

bool type_supports_negation(const Type &type) {
  if (type.is<BitintType>()) {
    return type.as<BitintType>().is_signed;
  }

  switch (type.as<BuiltinType>().kind) {
  case BuiltinKind::Byte:
  case BuiltinKind::Short:
  case BuiltinKind::Int:
  case BuiltinKind::Long:
  case BuiltinKind::Float:
  case BuiltinKind::Double:
    return true;
  default:
    return false;
  }
}

} // namespace

Flex<Expression> make_builtin_coerce_expr(Flex<Expression> expr, Flex<Type> to) {
  auto result = emplace_flex<BuiltinCoerceExpr>();
  result->expr = move(expr);
  result->type = move(to);
  return result;
}

bool is_fixed_range_integral_type(const Type &type) {
  if (type.is<BuiltinType>()) {
    switch (type.as<BuiltinType>().kind) {
    case BuiltinKind::Byte:
    case BuiltinKind::UByte:
    case BuiltinKind::Short:
    case BuiltinKind::UShort:
    case BuiltinKind::Int:
    case BuiltinKind::UInt:
    case BuiltinKind::Long:
    case BuiltinKind::ULong:
      return true;
    default:
      return false;
    }
  }

  if (type.is<BitintType>()) {
    return true;
  }

  return false;
}

Integer max_value_of_type(const Type &type) {
  if (type.is<BuiltinType>()) {
    switch (type.as<BuiltinType>().kind) {
    case BuiltinKind::Byte:
      return INT8_MAX;
    case BuiltinKind::UByte:
      return UINT8_MAX;
    case BuiltinKind::Short:
      return INT16_MAX;
    case BuiltinKind::UShort:
      return UINT16_MAX;
    case BuiltinKind::Int:
      return INT32_MAX;
    case BuiltinKind::UInt:
      return UINT32_MAX;
    case BuiltinKind::Long:
      return INT64_MAX;
    case BuiltinKind::ULong:
      return UINT64_MAX;
    default:
      throw_unreachable();
    }
  }

  if (type.is<BitintType>()) {
    const auto &bitint_type = type.as<BitintType>();
    if (bitint_type.is_signed) {
      return get_max_value_of_bitint_type(bitint_type.bits);
    } else {
      return get_max_value_of_ubitint_type(bitint_type.bits);
    }
  }

  throw_unreachable();
}

Integer min_value_of_type(const Type &type) {
  if (type.is<BuiltinType>()) {
    switch (type.as<BuiltinType>().kind) {
    case BuiltinKind::Byte:
      return INT8_MIN;
    case BuiltinKind::UByte:
      return 0;
    case BuiltinKind::Short:
      return INT16_MIN;
    case BuiltinKind::UShort:
      return 0;
    case BuiltinKind::Int:
      return INT32_MIN;
    case BuiltinKind::UInt:
      return 0;
    case BuiltinKind::Long:
      return INT64_MIN;
    case BuiltinKind::ULong:
      return 0;
    default:
      throw_unreachable();
    }
  }

  if (type.is<BitintType>()) {
    const auto &bitint_type = type.as<BitintType>();
    if (bitint_type.is_signed) {
      return get_min_value_of_bitint_type(bitint_type.bits);
    } else {
      return 0;
    }
  }

  throw_unreachable();
}

bool unify_builtin_types(const Type &from, const Type &to) {
  if (from.is<BuiltinType>()) {
    return unify_builtin(from.as<BuiltinType>(), to);
  }

  return unify_bitint(from.as<BitintType>(), to);
}

Option<Flex<Expression>> try_coerce_builtin(
    Flex<Expression> expr, const Type &from, Flex<Type> to
) {
  if (is_float_type(from) && is_double_type(to)) {
    return make_builtin_coerce_expr(move(expr), move(to));
  }

  if (is_fixed_range_integral_type(from)) {
    if (is_fixed_range_integral_type(to) && min_value_of_type(from) >= min_value_of_type(to) &&
        max_value_of_type(from) <= max_value_of_type(to)) {
      return make_builtin_coerce_expr(move(expr), move(to));
    }
  }

  if (is_char_type(from)) {
    if (to->is<BuiltinType>() && to->as<BuiltinType>().kind == BuiltinKind::UInt) {
      return make_builtin_coerce_expr(move(expr), move(to));
    }

    if (to->is<BitintType>()) {
      const auto &to_bitint_type = to->as<BitintType>();
      if (to_bitint_type.bits == 32 && to_bitint_type.is_signed == false) {
        return make_builtin_coerce_expr(move(expr), move(to));
      }
    }
  }

  return {};
}

bool can_apply_unary_op_to_builtin(const Type &operand, UnaryOperatorKind op_kind) {
  switch (op_kind) {
  case UnaryOperatorKind::Negate:
    return type_supports_negation(operand);
  }

  return false;
}

} // namespace amelia
