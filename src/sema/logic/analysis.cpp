#include "analysis.hpp"

#include "decl/logic/typechecker.hpp"
#include "sema/data/sema_context.hpp"
#include "source/data/module_name.hpp"

namespace amelia {

ModuleType &require_module(SemaContext &ctx, const ModuleName &module_name) {
  throw_not_implemented();
}

void analyze_module(SemaContext &ctx, const ModuleName &module_name) { throw_not_implemented(); }

void analyze_module_item(SemaContext &ctx, const ModuleName &module_name, const String &item_name) {
  throw_not_implemented();
}

Declaration &lookup_decl(SemaContext &ctx, Scope &scope, const String &name) {
  Option<Ref<Scope>> scope_ref = scope;

  while (scope_ref.has_value()) {
    auto found_decl = scope.decls.find(name);
    if (found_decl.has_value()) {
      auto &decl = **found_decl.value();
      typecheck_declaration(ctx, scope, decl);
      return decl;
    }
    scope_ref = scope_ref.value()->parent;
  }

  // decl not found
  throw_not_implemented();
}

} // namespace amelia
