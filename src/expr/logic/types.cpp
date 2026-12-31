#include "types.hpp"

#include "builtin/data/builtin_type.hpp"
#include "builtin/data/builtin_type_expr.hpp"
#include "loader/data/node_ref.hpp"
#include "type/data/type_type.hpp"
#include "util/data/flex.hpp"

namespace amelia {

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

} // namespace amelia
