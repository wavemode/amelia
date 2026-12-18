#pragma once

namespace amelia {

template <typename T> class Flex;
struct Value;
struct LiteralExpr;

Flex<Value> eval_literal_expression(const LiteralExpr &expr);

} // namespace amelia
