#pragma once

#include "interp/data/primitive_number_value_kind.hpp"
#include "interp/data/value.hpp"

namespace amelia {

class Serialize;

struct PrimitiveNumberValue : Value {
  PrimitiveNumberValue() : value({.as_ulong = 0}), kind(PrimitiveNumberValueKind::ULong) {}

  union {
    int8_t as_byte;
    uint8_t as_ubyte;
    int16_t as_short;
    uint16_t as_ushort;
    int32_t as_int;
    uint32_t as_uint;
    int64_t as_long;
    uint64_t as_ulong;
    size_t as_usize;
    float as_float;
    double as_double;
    uint32_t as_char;
  } value;
  PrimitiveNumberValueKind kind;

  Serialize serialize() const override;
};

} // namespace amelia
