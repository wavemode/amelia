#pragma once

#include "expr/data/unary_op_kind.hpp"

namespace amelia {

template <typename T> class Flex;
template <typename T> class Option;
struct Scope;
struct Expression;
struct NodeRef;
struct Type;
struct SemaContext;

Flex<Expression> build_unary_op_expression(SemaContext &ctx, Scope &scope, NodeRef node);

Option<Flex<Type>> apply_unary_op(Flex<Type> type, UnaryOperatorKind op_kind);

} // namespace amelia
