#pragma once

#include "interp/data/value.hpp"
#include "util/data/flex.hpp"

namespace amelia {

struct ConstantType : Type {
  Flex<Value> value = Flex<Value>::invalid();

  Serialize serialize() const override;
};

Flex<Type> make_constant_type(Flex<Value> value);

} // namespace amelia
