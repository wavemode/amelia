#pragma once

namespace amelia {

struct SemaContext;
struct Scope;
struct Type;
struct NodeRef;
class String;
struct ModuleName;
struct Declaration;

bool is_decl_typechecked(const Declaration &decl);

bool is_decl_type_inferred(const Declaration &decl);

void assign_unknown_type_to_decl(Declaration &decl);

void error_if_unknown_type_assigned(Declaration &decl);

bool try_infer_decl_type_from_specifier(SemaContext &ctx, Declaration &decl);

void infer_decl_type(SemaContext &ctx, Declaration &decl);

void typecheck_decl(SemaContext &ctx, Declaration &decl);

void analyze_module(SemaContext &ctx, const ModuleName &module_name);

void analyze_module_item(SemaContext &ctx, const ModuleName &module_name, const String &item_name);

} // namespace amelia
