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

} // namespace amelia
