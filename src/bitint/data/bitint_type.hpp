#pragma once
#include "type/data/type.hpp"

namespace amelia {

struct BitintType : Type {
  uint32_t bits = 0;
  bool is_signed = false;

  Serialize serialize() const override;
};

} // namespace amelia
