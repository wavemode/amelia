#include "main.hpp"

#include "bitint/data/bitint_type.hpp"
#include "builtin/data/builtin_coerce_expr.hpp"
#include "builtin/data/builtin_type.hpp"
#include "const/data/constant_type.hpp"
#include "expr/data/expression.hpp"
#include "interp/data/integer_value.hpp"
#include "util/data/flex.hpp"
#include "util/data/integer.hpp"
#include "util/data/option.hpp"
#include "util/data/text.hpp"
#include "util/effect/console_printer.hpp"

namespace amelia {

namespace {

bool is_integral_type(const Type &type) {
  if (type.is<BitintType>()) {
    return true;
  }

  if (type.is<ConstantType>()) {
    return is_integral_type(type.as<ConstantType>().type);
  }

  switch (type.as<BuiltinType>().kind) {
  case BuiltinKind::Byte:
    return true;
  case BuiltinKind::UByte:
    return true;
  case BuiltinKind::Short:
    return true;
  case BuiltinKind::UShort:
    return true;
  case BuiltinKind::Int:
    return true;
  case BuiltinKind::UInt:
    return true;
  case BuiltinKind::Long:
    return true;
  case BuiltinKind::ULong:
    return true;
  case BuiltinKind::USize:
    return true;
  case BuiltinKind::Float:
    return false;
  case BuiltinKind::Double:
    return false;
  case BuiltinKind::Bool:
    return false;
  case BuiltinKind::Char:
    return true;
  case BuiltinKind::Str:
    return false;
  case BuiltinKind::Null:
    return false;
  case BuiltinKind::Never:
    return false;
  case BuiltinKind::Unknown:
    return false;
  case BuiltinKind::BitintCtor:
    return false;
  case BuiltinKind::UBitintCtor:
    return false;
  case BuiltinKind::ConstCtor:
    return false;
  case BuiltinKind::TypeCtor:
    return false;
  case BuiltinKind::AnyType:
    return false;
  }
}

bool type_has_known_integral_value(const Type &type) {
  if (!type.is<ConstantType>()) {
    return false;
  }

  return is_integral_type(type.as<ConstantType>().type);
}

Integer get_known_value(const Type &type) {
  return type.as<ConstantType>().value->as<IntegerValue>().num;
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

Integer get_max_value_of_bitint_type(uint32_t bits) {
  Integer result = 1;
  while (bits > 1) {
    result *= 2;
    --bits;
  }
  --result;
  return result;
}

Integer get_max_value_of_ubitint_type(uint32_t bits) {
  Integer result = 1;
  while (bits > 0) {
    result *= 2;
    --bits;
  }
  --result;
  return result;
}

Integer get_min_value_of_integral_type(const Type &type) {
  if (type_has_known_integral_value(type)) {
    return get_known_value(type);
  }

  if (type.is<BitintType>()) {
    const auto &bitint_type = type.as<BitintType>();
    if (bitint_type.is_signed) {
      return get_min_value_of_bitint_type(bitint_type.bits);
    } else {
      return 0;
    }
  }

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
  case BuiltinKind::Char:
    return 0;
  default:
    throw_unreachable();
  }
}

Integer get_max_value_of_integral_type(const Type &type) {
  if (type_has_known_integral_value(type)) {
    return get_known_value(type);
  }

  if (type.is<BitintType>()) {
    const auto &bitint_type = type.as<BitintType>();
    if (bitint_type.is_signed) {
      return get_max_value_of_bitint_type(bitint_type.bits);
    } else {
      return get_max_value_of_ubitint_type(bitint_type.bits);
    }
  }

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
  case BuiltinKind::Char:
    return 0x10FFFF;
  default:
    throw_unreachable();
  }
}

bool within_guaranteed_valid_char_range(const Integer &value) {
  return value >= 0 && value < 0xD800;
}

Flex<Expression> make_builtin_coerce_expr(Flex<Expression> expr, Flex<Type> target) {
  auto result = emplace_flex<BuiltinCoerceExpr>();
  result->type = move(target);
  result->expr = move(expr);
  return result;
}

Option<BuiltinKind> bitint_repr_kind(const BitintType &type) {
  if (type.bits <= 8) {
    if (type.is_signed) {
      return BuiltinKind::Byte;
    } else {
      return BuiltinKind::UByte;
    }
  }

  return {};
}

bool bitint_unifies(const BitintType &from, const Type &to) {
  if (to.is<BitintType>()) {
    const auto &to_bitint_type = to.as<BitintType>();
    return to_bitint_type.bits == from.bits && to_bitint_type.is_signed == from.is_signed;
  }

  auto repr_kind = bitint_repr_kind(from);
  return repr_kind.has_value() && repr_kind.value() == to.as<BuiltinType>().kind;
}

bool builtin_unifies_with_bitint(const BuiltinType &from, const BitintType &to) {
  auto to_bitint_repr = bitint_repr_kind(to);
  if (!to_bitint_repr.has_value()) {
    return false;
  }

  return from.kind == to_bitint_repr.value();
}

} // namespace

bool unify_builtin_types(const Type &from, const Type &to) {
  if (from.is<BitintType>()) {
    return bitint_unifies(from.as<BitintType>(), to);
  }

  if (to.is<BitintType>()) {
    return builtin_unifies_with_bitint(from.as<BuiltinType>(), to.as<BitintType>());
  }

  const auto &from_builtin_type = from.as<BuiltinType>();
  const auto &to_builtin_type = to.as<BuiltinType>();
  if (from_builtin_type.kind == BuiltinKind::Char) {
    return to_builtin_type.kind == BuiltinKind::Char || to_builtin_type.kind == BuiltinKind::UInt;
  }

  return from_builtin_type.kind == to_builtin_type.kind;
}

Option<Flex<Expression>> try_coerce_builtin(
    Flex<Expression> expr, const Type &from, Flex<Type> to
) {
  if (is_usize_type(from) || is_usize_type(to)) {
    return {};
  }

  if (is_char_type(to)) {
    if (get_min_value_of_integral_type(from) >= 0 &&
        within_guaranteed_valid_char_range(get_max_value_of_integral_type(from))) {
      return make_builtin_coerce_expr(move(expr), move(to));
    }
    return {};
  }

  if (is_float_type(from) && is_double_type(to)) {
    return make_builtin_coerce_expr(move(expr), move(to));
  }

  if (is_integral_type(from) && is_integral_type(to)) {
    if (get_min_value_of_integral_type(from) >= get_min_value_of_integral_type(to) &&
        get_max_value_of_integral_type(from) <= get_max_value_of_integral_type(to)) {
      return make_builtin_coerce_expr(move(expr), move(to));
    }
  }

  return {};
}

} // namespace amelia
