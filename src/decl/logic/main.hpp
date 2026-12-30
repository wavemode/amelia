#pragma once

namespace amelia {

template <typename> class Option;
template <typename> class Flex;
template <typename> class Ref;
class String;
struct SemaContext;
struct Declaration;
struct Scope;
struct NodeRef;
struct Type;
struct Value;

bool is_decl_type_inferred(Declaration &decl);
Option<Flex<Type>> get_inferred_decl_type(Declaration &decl);
void set_inferred_decl_type(Declaration &decl, Flex<Type> type);

void remove_const_type_from_decl(Declaration &decl);

bool try_infer_decl_type_from_specifier(SemaContext &ctx, Declaration &decl);
void infer_decl_type(SemaContext &ctx, Declaration &decl);

void typecheck_decl(SemaContext &ctx, Declaration &decl);
bool is_decl_typechecked(const Declaration &decl);

Option<Flex<Value>> get_decl_value(Declaration &decl);
bool decl_has_value(Declaration &decl);
void set_decl_value(Declaration &decl, Flex<Value> value);

Option<Ref<Declaration>> lookup_decl(SemaContext &ctx, Scope &scope, const String &name);

} // namespace amelia
