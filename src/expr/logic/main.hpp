#pragma once

namespace amelia {

template <typename T> class Flex;
template <typename T> class Option;
struct Location;
struct Scope;
struct Expression;
struct NodeRef;
struct Type;
struct Declaration;
struct SemaContext;

bool decl_has_expression(Declaration &decl);

void build_expression_for_decl(SemaContext &ctx, Declaration &decl, NodeRef expr_node);

Flex<Expression> build_expression(SemaContext &ctx, Scope &scope, NodeRef node);

Flex<Expression> build_type_expression(SemaContext &ctx, Scope &scope, NodeRef node);

Option<Flex<Expression>> try_coerce(Flex<Expression> expr, Flex<Type> to);
Option<Flex<Expression>> try_coerce(Flex<Expression> expr, Type &from, Flex<Type> to);

Flex<Expression> require_coerce(
    Flex<Expression> expr, Flex<Type> target, const Location &error_location
);

} // namespace amelia
