#pragma once

#include "interp/data/value.hpp"
#include "type/data/type.hpp"
#include "util/data/flex.hpp"

namespace amelia {

struct TypeValue : Value {
  Flex<Type> type = Flex<Type>::invalid();

  Serialize serialize() const override;
};

} // namespace amelia
