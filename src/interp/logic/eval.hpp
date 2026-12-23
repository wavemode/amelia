#pragma once

namespace amelia {

struct TypeValue;
struct SemaContext;
struct Expression;
struct Scope;
struct Value;
struct Declaration;
template <typename T> class Flex;

Flex<Value> evaluate_expression(SemaContext &ctx, Scope &scope, const Expression &expr);

Flex<TypeValue> evaluate_type_expression(SemaContext &ctx, Scope &scope, const Expression &expr);

void evaluate_expr_for_decl(SemaContext &ctx, Declaration &decl);

} // namespace amelia
