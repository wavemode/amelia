#pragma once

#include "type/data/type.hpp"

namespace amelia {

template <typename T> class Flex;

struct TypeType : Type {
  Serialize serialize() const override;
};

Flex<Type> make_type_type();

} // namespace amelia
