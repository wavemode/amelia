#include "create.hpp"

#include "loader/data/module_file_contents.hpp"
#include "loader/logic/module_resolution.hpp"
#include "loader/logic/util.hpp"
#include "module/data/global_var_item.hpp"
#include "sema/data/global_var_decl.hpp"
#include "sema/data/module_analysis_context.hpp"
#include "sema/data/sema_context.hpp"

namespace amelia {

namespace {
NodeRef get_module_root_node(const ModuleFileContents &contents) {
  NodeId root_node_id = contents.ast.get_root_node_id();
  return NodeRef{
      contents,
      contents.ast.get_node(root_node_id),
      root_node_id,
  };
}

ModuleAnalysisContext &create_module_analysis_context(
    SemaContext &ctx, ModuleType &module, const NodeRef &root_node
) {
  auto module_analysis_context = Box<ModuleAnalysisContext>::emplace(module, root_node);
  auto &ctx_ref = *module_analysis_context;

  ctx.analysis_contexts.set(module, move(module_analysis_context));

  return ctx_ref;
}

ModuleType &create_module_type(SemaContext &ctx, const ModuleFileContents &contents) {
  auto module_type = Box<ModuleType>::emplace();
  auto &module_type_ref = *module_type;

  module_type->name = contents.module_name;
  ctx.result.value()->modules.set(contents.module_name, move(module_type));

  return module_type_ref;
}

Option<Ref<ModuleAnalysisContext>> get_existing_module(
    SemaContext &ctx, const ModuleFileContents &new_contents
) {
  auto existing_module = ctx.result.value()->modules.find(new_contents.module_name);
  if (!existing_module.has_value()) {
    return {};
  }

  auto &existing_module_analysis_context = ctx.analysis_contexts.get(**existing_module.value());

  if (existing_module_analysis_context->root_node.file.value()->text_contents !=
      new_contents.text_contents) {
    // TODO: error message about duplicate module in path
    throw_not_implemented();
  }

  return *existing_module_analysis_context;
}

void add_global_var_decl(
    ModuleAnalysisContext &ctx, ModuleType &module, const NodeRef &decl_node, const NodeRef &node
) {
  auto global_var_item = Box<GlobalVarItem>::emplace();
  auto global_var_decl = Box<GlobalVarDecl>::emplace();

  global_var_decl->name = String(node);
  global_var_decl->node = decl_node;
  global_var_decl->var = *global_var_item;
  global_var_decl->ctx = ctx;
  global_var_decl->type = global_var_item->type;

  module.items.set(global_var_decl->name, move(global_var_item));
  ctx.root_scope.decls.set(global_var_decl->name, move(global_var_decl));
}

void populate_global_var_decls(
    ModuleAnalysisContext &ctx, ModuleType &module, const NodeRef &decl_node, const NodeRef &node
) {
  switch (node.type()) {
  case NodeType::LetDeclNode:
    for (NodeId init_node_id : node.as<LetDeclNode>().inits) {
      populate_global_var_decls(ctx, module, decl_node, node.get(init_node_id));
    }
    break;
  case NodeType::ConstDeclNode:
    for (NodeId init_node_id : node.as<ConstDeclNode>().inits) {
      populate_global_var_decls(ctx, module, decl_node, node.get(init_node_id));
    }
    break;
  case NodeType::ConstexprDeclNode:
    for (NodeId init_node_id : node.as<ConstexprDeclNode>().inits) {
      populate_global_var_decls(ctx, module, decl_node, node.get(init_node_id));
    }
    break;
  case NodeType::InitializerNode:
    populate_global_var_decls(ctx, module, decl_node, node.get(node.as<InitializerNode>().pattern));
    break;
  case NodeType::UnderscorePatternNode:
    break;
  case NodeType::IdentifierPatternNode:
    add_global_var_decl(
        ctx, module, decl_node, node.get(node.as<IdentifierPatternNode>().identifier)
    );
    break;
  case NodeType::ArrayPatternNode:
    for (NodeId pattern_node_id : node.as<ArrayPatternNode>().elements) {
      populate_global_var_decls(ctx, module, decl_node, node.get(pattern_node_id));
    }
    break;
  case NodeType::TuplePatternNode:
    for (NodeId pattern_node_id : node.as<TuplePatternNode>().elements) {
      populate_global_var_decls(ctx, module, decl_node, node.get(pattern_node_id));
    }
    break;
  case NodeType::StructPatternNode:
    for (NodeId pattern_node_id : node.as<StructPatternNode>().elements) {
      populate_global_var_decls(ctx, module, decl_node, node.get(pattern_node_id));
    }
    break;
  case NodeType::StructFieldPatternNode: {
    const auto &field_pattern_node = node.as<StructFieldPatternNode>();
    if (field_pattern_node.pattern.has_value()) {
      populate_global_var_decls(
          ctx, module, decl_node, node.get(field_pattern_node.pattern.value())
      );
    } else {
      populate_global_var_decls(ctx, module, decl_node, node.get(field_pattern_node.field));
    }
    break;
  }
  default:
    throw_runtime_error("populate_global_var_decls: unknown node type");
  }
}

void populate_module_items(ModuleAnalysisContext &ctx, ModuleType &module, const NodeRef &node) {
  const auto unwrapped_node = unwrap_decl(node);
  switch (unwrapped_node.type()) {
  case NodeType::LetDeclNode:
  case NodeType::ConstDeclNode:
  case NodeType::ConstexprDeclNode:
    populate_global_var_decls(ctx, module, node, unwrapped_node);
    break;
  default:
    throw_not_implemented();
  }
}

} // namespace

ModuleAnalysisContext &create_module(SemaContext &ctx, const ModuleFileContents &contents) {
  if (auto existing_module = get_existing_module(ctx, contents); existing_module.has_value()) {
    return existing_module.value();
  }

  const auto root_node = get_module_root_node(contents);
  auto &module_type = create_module_type(ctx, contents);
  auto &analysis_context = create_module_analysis_context(ctx, module_type, root_node);

  for (NodeId decl_node_id : root_node.as<ModuleNode>().decls.value()) {
    populate_module_items(analysis_context, module_type, root_node.get(decl_node_id));
  }

  return analysis_context;
}

} // namespace amelia
