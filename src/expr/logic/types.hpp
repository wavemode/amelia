#pragma once

namespace amelia {

template <typename T> class Flex;
struct Expression;
struct NodeRef;

Flex<Expression> build_builtin_type_expression(NodeRef node);

} // namespace amelia
