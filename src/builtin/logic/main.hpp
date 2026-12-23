#pragma once

namespace amelia {

template <typename T> class Flex;
template <typename T> class Option;
struct Expression;
struct Type;

Option<Flex<Expression>> try_coerce_builtin(Flex<Expression> expr, Flex<Type> target);

} // namespace amelia
