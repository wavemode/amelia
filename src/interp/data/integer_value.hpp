#pragma once

#include "util/data/integer.hpp"
#include "value.hpp"

namespace amelia {

struct IntegerValue : Value {
  IntegerValue() = default;
  IntegerValue(const Integer &val) : num(val) {}
  IntegerValue(Integer &&val) : num(move(val)) {}

  Integer num;

  Serialize serialize() const override;
};

} // namespace amelia
