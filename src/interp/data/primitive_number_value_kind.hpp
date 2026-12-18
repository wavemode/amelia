#pragma once

#include <cstdint>

namespace amelia {

enum class PrimitiveNumberValueKind : uint8_t {
  Byte,
  UByte,
  Short,
  UShort,
  Int,
  UInt,
  Long,
  ULong,
  USize,
  Float,
  Double,
  Char,
};

} // namespace amelia
