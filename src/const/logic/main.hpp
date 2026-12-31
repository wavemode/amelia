#pragma once

#include "expr/data/unary_op_kind.hpp"

namespace amelia {

template <typename T> class Option;
template <typename T> class Flex;
struct ConstantType;
struct Expression;
struct Type;
struct Declaration;

Flex<Type> remove_const_type(Flex<Type> type);

bool unify_const_type(Type &from, Type &to);

Flex<Expression> make_const_coerce_expr(Flex<Expression> expr, Flex<Type> to);

Option<Flex<Expression>> try_coerce_const_type(
    Flex<Expression> expr, ConstantType &from, Flex<Type> to
);

Option<Flex<Type>> apply_unary_op_to_const(Flex<Type> type, UnaryOperatorKind op_kind);

} // namespace amelia
