#include "sema/logic/infer.hpp"

#include "builtin/data/builtin_type.hpp"
#include "sema/data/global_var_decl.hpp"
#include "sema/data/module_analysis_context.hpp"
#include "sema/data/scope.hpp"
#include "sema/logic/typecheck.hpp"
#include "util/data/flex.hpp"

namespace amelia {

namespace {

bool is_type_assigned_to_decl(Declaration &decl) { return decl.type.value()->has_value(); }

Flex<Type> get_type_of_decl(Declaration &decl) { return decl.type.value()->value(); }

void assign_type_to_decl(Declaration &decl, Flex<Type> type) { *decl.type.value() = type; }

Option<Flex<Type>> get_type_annotation(NodeRef node, const String &var_name) {
  // TODO: implement
  return {};
}

void infer_global_var_decl(SemaContext &ctx, GlobalVarDecl &decl) {
  // TODO: visibility, annotations

  auto declared_type = get_type_annotation(decl.node, decl.name);
  if (declared_type.has_value()) {
    assign_type_to_decl(decl, declared_type.value());
    return;
  }

  typecheck_top_level_decl(ctx, decl.ctx.value(), decl.node);
}

} // namespace

void infer_type_of_decl(SemaContext &ctx, Declaration &decl) {
  if (is_type_assigned_to_decl(decl)) {
    if (is_unknown_type(get_type_of_decl(decl))) {
      // could not infer type. come up with an error message here
      throw_not_implemented();
    }
    return;
  }

  assign_type_to_decl(decl, make_unknown_type());

  if (decl.is<GlobalVarDecl>()) {
    infer_global_var_decl(ctx, decl.as<GlobalVarDecl>());
  } else {
    throw_not_implemented();
  }
}

} // namespace amelia
