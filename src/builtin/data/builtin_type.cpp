#include "builtin_type.hpp"

#include "util/data/text.hpp"

namespace amelia {

namespace {

auto byte_name = Text::from("byte");
auto ubyte_name = Text::from("ubyte");
auto short_name = Text::from("short");
auto ushort_name = Text::from("ushort");
auto int_name = Text::from("int");
auto uint_name = Text::from("uint");
auto long_name = Text::from("long");
auto ulong_name = Text::from("ulong");
auto usize_name = Text::from("usize");
auto float_name = Text::from("float");
auto double_name = Text::from("double");
auto bool_name = Text::from("bool");
auto char_name = Text::from("char");
auto str_name = Text::from("str");
auto null_name = Text::from("null");
auto never_name = Text::from("never");
auto unknown_name = Text::from("unknown");
auto bitint_name = Text::from("bitint");
auto ubitint_name = Text::from("ubitint");
auto const_name = Text::from("Const");

} // namespace

BuiltinType::BuiltinType(BuiltinKind kind) : kind(kind) {}

bool BuiltinType::unify(const Type &other) const {
  if (kind == BuiltinKind::Never) {
    return true;
  }

  // TODO: assignment to bitint

  if (other.is<BuiltinType>()) {
    const auto &other_builtin = other.as<BuiltinType>();

    if (kind == BuiltinKind::Char) {
      return other_builtin.kind == BuiltinKind::Char || other_builtin.kind == BuiltinKind::UInt;
    }

    return other_builtin.kind == kind;
  }

  return false;
}

Text BuiltinType::name() const {
  switch (kind) {
  case BuiltinKind::Byte:
    return byte_name;
  case BuiltinKind::UByte:
    return ubyte_name;
  case BuiltinKind::Short:
    return short_name;
  case BuiltinKind::UShort:
    return ushort_name;
  case BuiltinKind::Int:
    return int_name;
  case BuiltinKind::UInt:
    return uint_name;
  case BuiltinKind::Long:
    return long_name;
  case BuiltinKind::ULong:
    return ulong_name;
  case BuiltinKind::USize:
    return usize_name;
  case BuiltinKind::Float:
    return float_name;
  case BuiltinKind::Double:
    return double_name;
  case BuiltinKind::Bool:
    return bool_name;
  case BuiltinKind::Char:
    return char_name;
  case BuiltinKind::Str:
    return str_name;
  case BuiltinKind::Null:
    return null_name;
  case BuiltinKind::Never:
    return never_name;
  case BuiltinKind::Unknown:
    return unknown_name;
  case BuiltinKind::BitintCtor:
    return bitint_name;
  case BuiltinKind::UBitintCtor:
    return ubitint_name;
  case BuiltinKind::ConstCtor:
    return const_name;
  }
}

} // namespace amelia
