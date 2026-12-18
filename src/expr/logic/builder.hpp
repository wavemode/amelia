#pragma once

namespace amelia {

template <typename T> class Flex;
struct SemaContext;
struct Expression;
struct Scope;
struct NodeRef;

Flex<Expression> build_expression(SemaContext &ctx, Scope &scope, NodeRef node);

} // namespace amelia
