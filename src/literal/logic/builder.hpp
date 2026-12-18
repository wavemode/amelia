#pragma once

namespace amelia {

template <typename T> class Flex;
struct Expression;
struct NodeRef;

Flex<Expression> build_literal_expr(NodeRef node);

} // namespace amelia
