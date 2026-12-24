#include "builtin_type.hpp"

#include "util/data/flex.hpp"
#include "util/data/serialize.hpp"

namespace amelia {

namespace {

auto byte_type = BuiltinType(BuiltinKind::Byte);
auto ubyte_type = BuiltinType(BuiltinKind::UByte);
auto short_type = BuiltinType(BuiltinKind::Short);
auto ushort_type = BuiltinType(BuiltinKind::UShort);
auto int_type = BuiltinType(BuiltinKind::Int);
auto uint_type = BuiltinType(BuiltinKind::UInt);
auto long_type = BuiltinType(BuiltinKind::Long);
auto ulong_type = BuiltinType(BuiltinKind::ULong);
auto usize_type = BuiltinType(BuiltinKind::USize);
auto float_type = BuiltinType(BuiltinKind::Float);
auto double_type = BuiltinType(BuiltinKind::Double);
auto bool_type = BuiltinType(BuiltinKind::Bool);
auto char_type = BuiltinType(BuiltinKind::Char);
auto str_type = BuiltinType(BuiltinKind::Str);
auto null_type = BuiltinType(BuiltinKind::Null);
auto never_type = BuiltinType(BuiltinKind::Never);
auto unknown_type = BuiltinType(BuiltinKind::Unknown);
auto bitintctor_type = BuiltinType(BuiltinKind::BitintCtor);
auto ubitintctor_type = BuiltinType(BuiltinKind::UBitintCtor);
auto constctor_type = BuiltinType(BuiltinKind::ConstCtor);
auto statictypector_type = BuiltinType(BuiltinKind::StaticTypeCtor);
auto dynamictype_type = BuiltinType(BuiltinKind::DynamicType);

} // namespace

Serialize BuiltinType::serialize() const { return serialize_builtin_kind(kind); }

Flex<BuiltinType> make_byte_type() { return Flex<BuiltinType>::of_global(byte_type); }
Flex<BuiltinType> make_ubyte_type() { return Flex<BuiltinType>::of_global(ubyte_type); }
Flex<BuiltinType> make_short_type() { return Flex<BuiltinType>::of_global(short_type); }
Flex<BuiltinType> make_ushort_type() { return Flex<BuiltinType>::of_global(ushort_type); }
Flex<BuiltinType> make_int_type() { return Flex<BuiltinType>::of_global(int_type); }
Flex<BuiltinType> make_uint_type() { return Flex<BuiltinType>::of_global(uint_type); }
Flex<BuiltinType> make_long_type() { return Flex<BuiltinType>::of_global(long_type); }
Flex<BuiltinType> make_ulong_type() { return Flex<BuiltinType>::of_global(ulong_type); }
Flex<BuiltinType> make_usize_type() { return Flex<BuiltinType>::of_global(usize_type); }
Flex<BuiltinType> make_float_type() { return Flex<BuiltinType>::of_global(float_type); }
Flex<BuiltinType> make_double_type() { return Flex<BuiltinType>::of_global(double_type); }
Flex<BuiltinType> make_bool_type() { return Flex<BuiltinType>::of_global(bool_type); }
Flex<BuiltinType> make_char_type() { return Flex<BuiltinType>::of_global(char_type); }
Flex<BuiltinType> make_str_type() { return Flex<BuiltinType>::of_global(str_type); }
Flex<BuiltinType> make_null_type() { return Flex<BuiltinType>::of_global(null_type); }
Flex<BuiltinType> make_never_type() { return Flex<BuiltinType>::of_global(never_type); }
Flex<BuiltinType> make_unknown_type() { return Flex<BuiltinType>::of_global(unknown_type); }
Flex<BuiltinType> make_bitintctor_type() { return Flex<BuiltinType>::of_global(bitintctor_type); }
Flex<BuiltinType> make_ubitintctor_type() { return Flex<BuiltinType>::of_global(ubitintctor_type); }
Flex<BuiltinType> make_constctor_type() { return Flex<BuiltinType>::of_global(constctor_type); }
Flex<BuiltinType> make_statictypector_type() {
  return Flex<BuiltinType>::of_global(statictypector_type);
}
Flex<BuiltinType> make_dynamictype_type() { return Flex<BuiltinType>::of_global(dynamictype_type); }

bool is_byte_type(const Type &type) { return &type == &byte_type; }
bool is_ubyte_type(const Type &type) { return &type == &ubyte_type; }
bool is_short_type(const Type &type) { return &type == &short_type; }
bool is_ushort_type(const Type &type) { return &type == &ushort_type; }
bool is_int_type(const Type &type) { return &type == &int_type; }
bool is_uint_type(const Type &type) { return &type == &uint_type; }
bool is_long_type(const Type &type) { return &type == &long_type; }
bool is_ulong_type(const Type &type) { return &type == &ulong_type; }
bool is_usize_type(const Type &type) { return &type == &usize_type; }
bool is_float_type(const Type &type) { return &type == &float_type; }
bool is_double_type(const Type &type) { return &type == &double_type; }
bool is_bool_type(const Type &type) { return &type == &bool_type; }
bool is_char_type(const Type &type) { return &type == &char_type; }
bool is_str_type(const Type &type) { return &type == &str_type; }
bool is_null_type(const Type &type) { return &type == &null_type; }
bool is_never_type(const Type &type) { return &type == &never_type; }
bool is_unknown_type(const Type &type) { return &type == &unknown_type; }
bool is_bitintctor_type(const Type &type) { return &type == &bitintctor_type; }
bool is_ubitintctor_type(const Type &type) { return &type == &ubitintctor_type; }
bool is_constctor_type(const Type &type) { return &type == &constctor_type; }
bool is_statictypector_type(const Type &type) { return &type == &statictypector_type; }
bool is_dynamictype_type(const Type &type) { return &type == &dynamictype_type; }

} // namespace amelia
