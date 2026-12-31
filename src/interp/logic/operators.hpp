#pragma once

#include "expr/data/unary_op_kind.hpp"

namespace amelia {

template <typename T> class Flex;
struct Value;

Flex<Value> apply_unary_op_to_value(const Value &value, UnaryOperatorKind kind);

} // namespace amelia
