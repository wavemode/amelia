#pragma once

#include "interp/data/value.hpp"
#include "util/data/integer.hpp"

namespace amelia {

struct BitintValue : Value {
  Integer value;

  Serialize serialize() const override;
};

} // namespace amelia
