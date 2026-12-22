#pragma once

#include "interp/data/value.hpp"
#include "type/data/type.hpp"
#include "util/data/flex.hpp"

namespace amelia {

struct ConstantType : Type {
  Flex<Type> type = Flex<Type>::invalid();
  Flex<Value> value = Flex<Value>::invalid();

  Serialize serialize() const override;
};

Flex<ConstantType> make_constant_type(Flex<Type> type, Flex<Value> value);

} // namespace amelia
