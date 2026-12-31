#pragma once

#include "type/data/type.hpp"
#include "util/data/flex.hpp"

namespace amelia {

template <typename T> class Flex;
class Serialize;

struct Value : Dynamic {
  Flex<Type> type = Flex<Type>::invalid();

  virtual Serialize serialize() const = 0;
};

} // namespace amelia
