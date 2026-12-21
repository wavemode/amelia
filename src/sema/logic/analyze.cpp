#include "analyze.hpp"

#include "loader/logic/module_resolution.hpp"
#include "module/logic/create.hpp"
#include "sema/data/sema_context.hpp"
#include "sema/logic/infer.hpp"
#include "sema/logic/typecheck.hpp"
#include "source/data/module_name.hpp"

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

} // namespace

void analyze_module(SemaContext &ctx, const ModuleName &module_name) {
  auto &module_ctx = require_module(ctx, module_name);
  for (auto &decl : module_ctx.root_scope.decls.values()) {
    typecheck_top_level_decl(ctx, module_ctx, decl->node);
  }
}

void analyze_module_item(SemaContext &ctx, const ModuleName &module_name, const String &item_name) {
  auto &module_ctx = require_module(ctx, module_name);
  auto found_decl = module_ctx.root_scope.decls.find(item_name);
  if (!found_decl.has_value()) {
    // TODO: error message
    throw_not_implemented();
  }
  typecheck_top_level_decl(ctx, module_ctx, (*found_decl.value())->node);
}

} // namespace amelia
