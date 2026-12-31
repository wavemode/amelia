#pragma once

#include "expr/data/unary_op_kind.hpp"

namespace amelia {

template <typename T> class Flex;
template <typename T> class Option;
class Integer;
struct Expression;
struct Type;

bool is_fixed_range_integral_type(const Type &type);

Integer max_value_of_type(const Type &type);
Integer min_value_of_type(const Type &type);

bool unify_builtin_types(const Type &from, const Type &to);

Flex<Expression> make_builtin_coerce_expr(Flex<Expression> expr, Flex<Type> to);

Option<Flex<Expression>> try_coerce_builtin(Flex<Expression> expr, const Type &from, Flex<Type> to);

bool can_apply_unary_op_to_builtin(const Type &operand, UnaryOperatorKind op_kind);

} // namespace amelia
