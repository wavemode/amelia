#pragma once

#include "util/data/utility.hpp"

namespace amelia {

template <typename T> class Flex;

struct Value : Dynamic {};

Flex<Value> make_unknown_value();
bool is_unknown_value(const Value &value);

} // namespace amelia
