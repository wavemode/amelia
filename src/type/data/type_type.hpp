#pragma once

#include "type/data/type.hpp"
#include "util/data/flex.hpp"

namespace amelia {

struct TypeType : Type {
  Flex<Type> type = Flex<Type>::invalid();

  Serialize serialize() const override;
};

Flex<Type> make_type_type(Flex<Type> type);

} // namespace amelia
