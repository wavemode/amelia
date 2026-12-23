#include "scopes.hpp"

#include "expr/data/expression.hpp"
#include "sema/data/scope.hpp"
#include "sema/logic/main.hpp"
#include "util/data/flex.hpp"

namespace amelia {

namespace {

Option<Ref<Declaration>> find_decl(Scope &scope, const String &name) {
  Option<Ref<Scope>> current_scope = scope;
  while (current_scope.has_value()) {
    auto found_decl = current_scope.value()->decls.find(name);
    if (found_decl.has_value()) {
      return **found_decl.value();
    }
    current_scope = current_scope.value()->parent;
  }

  // decl not found
  throw_not_implemented();
}

} // namespace

Declaration &lookup_decl(SemaContext &ctx, Scope &scope, const String &name) {
  auto found_decl = find_decl(scope, name);

  if (found_decl.has_value()) {
    auto &decl = *found_decl.value();
    infer_decl_type(ctx, decl);
    return decl;
  }

  // decl not found
  throw_not_implemented();
}

} // namespace amelia
