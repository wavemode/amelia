#pragma once

#include "type/data/type.hpp"
#include "util/data/flex.hpp"
#include "util/data/utility.hpp"

namespace amelia {

using NodeId = int32_t;

struct Expression : Dynamic {
  Flex<Type> type = Flex<Type>::invalid();
  NodeId node_id = -1;
};

} // namespace amelia
