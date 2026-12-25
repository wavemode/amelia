#pragma once

namespace amelia {

template <typename T> class Flex;
template <typename T> class Option;
struct Expression;
struct Type;

bool unify_builtin_types(const Type &from, const Type &to);

Option<Flex<Expression>> try_coerce_builtin(Flex<Expression> expr, const Type &from, Flex<Type> to);

} // namespace amelia
