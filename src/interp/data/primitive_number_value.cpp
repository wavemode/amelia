#include "primitive_number_value.hpp"

#include "util/data/integer.hpp"
#include "util/data/serialize.hpp"

namespace amelia {

Serialize PrimitiveNumberValue::serialize() const {
  switch (kind) {
  case PrimitiveNumberValueKind::Byte:
    return Serialize::of(Integer(value.as_byte));
  case PrimitiveNumberValueKind::UByte:
    return Serialize::of(Integer(value.as_ubyte));
  case PrimitiveNumberValueKind::Short:
    return Serialize::of(Integer(value.as_short));
  case PrimitiveNumberValueKind::UShort:
    return Serialize::of(Integer(value.as_ushort));
  case PrimitiveNumberValueKind::Int:
    return Serialize::of(Integer(value.as_int));
  case PrimitiveNumberValueKind::UInt:
    return Serialize::of(Integer(value.as_uint));
  case PrimitiveNumberValueKind::Long:
    return Serialize::of(Integer(value.as_long));
  case PrimitiveNumberValueKind::ULong:
    return Serialize::of(Integer(value.as_ulong));
  case PrimitiveNumberValueKind::USize:
    return Serialize::of(Integer(value.as_usize));
  case PrimitiveNumberValueKind::Float:
    return Serialize::of(value.as_float);
  case PrimitiveNumberValueKind::Double:
    return Serialize::of(value.as_double);
  case PrimitiveNumberValueKind::Char: {
    String val;
    val.append(value.as_char);
    return Serialize::literal(move(val));
  }
  }
}

} // namespace amelia
