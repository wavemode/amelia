#pragma once

#include "loader/data/node_ref.hpp"
#include "type/data/type.hpp"
#include "util/data/flex.hpp"

namespace amelia {

struct Expression : Dynamic {
  Flex<Type> type = Flex<Type>::invalid();
  NodeRef node;

  virtual Serialize serialize() const = 0;
};

} // namespace amelia
