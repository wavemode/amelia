#pragma once

namespace amelia {

struct SemaContext;
struct Expression;
struct Scope;
struct Value;
template <typename T> class Flex;

Flex<Value> evaluate_expression(SemaContext &ctx, Scope &module, const Expression &expr);

} // namespace amelia
