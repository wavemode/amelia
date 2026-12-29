#pragma once

namespace amelia {

template <typename> class Option;
template <typename> class Ref;
class String;
struct SemaContext;
struct Declaration;
struct Scope;

bool is_decl_typechecked(const Declaration &decl);

bool is_decl_type_inferred(const Declaration &decl);

void assign_unknown_type_to_decl(Declaration &decl);

void error_if_unknown_type_assigned(Declaration &decl);

bool try_infer_decl_type_from_specifier(SemaContext &ctx, Declaration &decl);

void infer_decl_type(SemaContext &ctx, Declaration &decl);

void typecheck_decl(SemaContext &ctx, Declaration &decl);

Option<Ref<Declaration>> lookup_decl(SemaContext &ctx, Scope &scope, const String &name);

} // namespace amelia
