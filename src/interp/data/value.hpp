#pragma once

#include "util/data/utility.hpp"

namespace amelia {

template <typename T> class Flex;
class Serialize;

struct Value : Dynamic {
  virtual Serialize serialize() const = 0;
};

Flex<Value> make_unknown_value();
bool is_unknown_value(const Value &value);

} // namespace amelia
