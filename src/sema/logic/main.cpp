#include "main.hpp"
#include "expr/logic/main.hpp"

#include "loader/logic/main.hpp"

#include "interp/logic/eval.hpp"
#include "loader/logic/util.hpp"
#include "sema/data/global_var_decl.hpp"
#include "sema/data/module_analysis_context.hpp"
#include "sema/data/sema_context.hpp"
#include "util/data/option.hpp"
#include "util/data/ref.hpp"

namespace amelia {

namespace {

Option<Ref<ModuleAnalysisContext>> find_module(SemaContext &ctx, const ModuleName &module_name) {
  auto found_module_type = ctx.result.value()->modules.find(module_name);
  if (!found_module_type.has_value()) {
    return {};
  }
  return *ctx.analysis_contexts.get(**found_module_type.value());
}

ModuleAnalysisContext &load_module(SemaContext &ctx, const ModuleName &module_name) {
  auto module_contents =
      resolve_module(ctx.file_cache, ctx.file_loader.value(), ctx.loader_settings, module_name);
  create_module(ctx, module_contents);
  auto &module_type = *ctx.result.value()->modules.get(module_name);
  return *ctx.analysis_contexts.get(module_type);
}

ModuleAnalysisContext &require_module(SemaContext &ctx, const ModuleName &module_name) {
  auto found_module = find_module(ctx, module_name);
  if (found_module.has_value()) {
    return found_module.value();
  }

  return load_module(ctx, module_name);
}

void typecheck_top_level_decl(SemaContext &ctx, GlobalVarDecl &decl) {
  auto &module_ctx = *decl.ctx.value();
  auto node = unwrap_decl(decl.node);

  if (node.is<LetDeclNode>()) {
    const auto &let_decl_node = node.as<LetDeclNode>();
    if (let_decl_node.inits.size() != 1) {
      throw_not_implemented();
    }

    const auto init = node.get(let_decl_node.inits[0]);
    build_expression_for_decl(ctx, decl, node.get(init.as<InitializerNode>().expr.value()));
    evaluate_expr_for_decl(ctx, decl);
    return;
  }

  throw_not_implemented();
}

} // namespace

bool is_decl_typechecked(const Declaration &decl) { throw_not_implemented(); }

bool is_decl_type_inferred(const Declaration &decl) { throw_not_implemented(); }

void assign_unknown_type_to_decl(Declaration &decl) { throw_not_implemented(); }

void error_if_unknown_type_assigned(Declaration &decl) { throw_not_implemented(); }

bool try_infer_decl_type_from_specifier(SemaContext &ctx, Declaration &decl) {
  throw_not_implemented();
}

void infer_decl_type(SemaContext &ctx, Declaration &decl) {
  if (is_decl_type_inferred(decl)) {
    return;
  }

  error_if_unknown_type_assigned(decl);
  assign_unknown_type_to_decl(decl);

  if (!try_infer_decl_type_from_specifier(ctx, decl)) {
    typecheck_decl(ctx, decl);
  }
}

void typecheck_decl(SemaContext &ctx, Declaration &decl) { throw_not_implemented(); }

void analyze_module(SemaContext &ctx, const ModuleName &module_name) {
  auto &module_ctx = require_module(ctx, module_name);
  for (auto &decl : module_ctx.root_scope.decls.values()) {
    typecheck_decl(ctx, *decl);
  }
}

void analyze_module_item(SemaContext &ctx, const ModuleName &module_name, const String &item_name) {
  auto &module_ctx = require_module(ctx, module_name);
  auto found_decl = module_ctx.root_scope.decls.find(item_name);
  if (!found_decl.has_value()) {
    // TODO: error message
    throw_not_implemented();
  }
  typecheck_decl(ctx, **found_decl.value());
}

} // namespace amelia
