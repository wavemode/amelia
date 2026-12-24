#pragma once

#include "builtin/data/builtin_kind.hpp"
#include "type/data/type.hpp"

namespace amelia {

template <typename T> class Flex;

struct BuiltinType : Type {
  BuiltinType(BuiltinKind kind) : kind(kind) {}
  const BuiltinKind kind;

  Serialize serialize() const override;
};

Flex<BuiltinType> make_byte_type();
bool is_byte_type(const Type &type);

Flex<BuiltinType> make_ubyte_type();
bool is_ubyte_type(const Type &type);

Flex<BuiltinType> make_short_type();
bool is_short_type(const Type &type);

Flex<BuiltinType> make_ushort_type();
bool is_ushort_type(const Type &type);

Flex<BuiltinType> make_int_type();
bool is_int_type(const Type &type);

Flex<BuiltinType> make_uint_type();
bool is_uint_type(const Type &type);

Flex<BuiltinType> make_long_type();
bool is_long_type(const Type &type);

Flex<BuiltinType> make_ulong_type();
bool is_ulong_type(const Type &type);

Flex<BuiltinType> make_usize_type();
bool is_usize_type(const Type &type);

Flex<BuiltinType> make_float_type();
bool is_float_type(const Type &type);

Flex<BuiltinType> make_double_type();
bool is_double_type(const Type &type);

Flex<BuiltinType> make_bool_type();
bool is_bool_type(const Type &type);

Flex<BuiltinType> make_char_type();
bool is_char_type(const Type &type);

Flex<BuiltinType> make_str_type();
bool is_str_type(const Type &type);

Flex<BuiltinType> make_null_type();
bool is_null_type(const Type &type);

Flex<BuiltinType> make_never_type();
bool is_never_type(const Type &type);

Flex<BuiltinType> make_unknown_type();
bool is_unknown_type(const Type &type);

Flex<BuiltinType> make_bitintctor_type();
bool is_bitintctor_type(const Type &type);

Flex<BuiltinType> make_ubitintctor_type();
bool is_ubitintctor_type(const Type &type);

Flex<BuiltinType> make_constctor_type();
bool is_constctor_type(const Type &type);

Flex<BuiltinType> make_statictypector_type();
bool is_statictypector_type(const Type &type);

Flex<BuiltinType> make_dynamictype_type();
bool is_dynamictype_type(const Type &type);

} // namespace amelia
