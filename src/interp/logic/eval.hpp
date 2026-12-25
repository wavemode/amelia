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

bool decl_has_value(Declaration &decl);

void evaluate_expr_for_decl(SemaContext &ctx, Declaration &decl);

bool values_equal(const Value &a, const Value &b);

} // namespace amelia
