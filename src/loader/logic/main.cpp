#include "main.hpp"

#include "decl/data/global_var_decl.hpp"
#include "decl/data/module_analysis_context.hpp"
#include "lexer/data/lexer.hpp"
#include "loader/data/loader_error.hpp"
#include "loader/data/loader_settings.hpp"
#include "loader/data/module_file_cache.hpp"
#include "loader/data/module_file_contents.hpp"
#include "loader/data/node_ref.hpp"
#include "loader/logic/util.hpp"
#include "module/data/global_var_item.hpp"
#include "parser/data/parser.hpp"
#include "parser/logic/ast.hpp"
#include "sema/data/sema_context.hpp"
#include "source/data/module_name.hpp"
#include "util/interface/file_loader.hpp"

namespace amelia {

namespace {

bool is_submodule_node_with_name(
    const ModuleFileContents &file_contents, NodeId node_id, Text name
) {
  const auto &node = file_contents.ast.get_node(node_id);
  if (node.type() != NodeType::ModuleNode) {
    return false;
  }
  String module_name;
  get_identifier_text(
      module_name, file_contents.tokens, file_contents.ast, node.as_ModuleNode().name.value()
  );
  return module_name.text() == name;
}

bool is_submodule_in_file(
    const ModuleFileContents &file_contents,
    NodeId root_node_id,
    ConstSlice<String> module_name_parts
) {
  if (module_name_parts.size() == 0) {
    return true;
  }
  const auto &module_node = file_contents.ast.get_node(root_node_id).as_ModuleNode();
  for (NodeId decl_node_id : module_node.decls.value()) {
    decl_node_id = unwrap_decl(file_contents, decl_node_id);
    if (is_submodule_node_with_name(file_contents, decl_node_id, module_name_parts[0])) {
      const auto remaining_parts =
          ConstSlice(module_name_parts.ptr() + 1, module_name_parts.size() - 1);
      return is_submodule_in_file(file_contents, decl_node_id, remaining_parts);
    }
  }
  return false;
}

bool is_submodule_in_file(
    const ModuleFileContents &file_contents, ConstSlice<String> module_name_parts
) {
  return is_submodule_in_file(
      file_contents, file_contents.ast.get_root_node_id(), module_name_parts
  );
}

Option<Box<ModuleFileContents>> try_load_file(
    IFileLoader &file_loader, const FilePath &path, const ModuleName &module_name
) {
  String file_contents;
  if (auto err = file_loader.try_load_file(file_contents, path); err.has_value()) {
    return {};
  }
  auto result = Box<ModuleFileContents>::emplace();
  result->module_name = module_name;
  result->text_contents = move(file_contents);
  result->tokens.set_filename(FilePath(path));
  Lexer::tokenize(result->tokens, result->text_contents);
  Parser::parse_module(result->ast, result->tokens);
  return result;
}

Option<ConstRef<ModuleFileContents>> try_load_module(
    ModuleFileCache &cache,
    IFileLoader &file_loader,
    const FilePath &path,
    const ModuleName &module_name
) {
  Option<ConstRef<ModuleFileContents>> result;
  if (auto existing_file = cache.files.find(path); existing_file.has_value()) {
    result = **existing_file.value();
  } else if (
      auto file_contents = try_load_file(file_loader, path, module_name); file_contents.has_value()
  ) {
    result = *file_contents.value();
    cache.files.set(path, move(file_contents.value()));
  }
  return result;
}

void try_load_in_path(
    Option<ConstRef<ModuleFileContents>> &result,
    ModuleFileCache &cache,
    IFileLoader &file_loader,
    const FilePath &search_path,
    const ModuleName &module_name
) {
  FilePath working_file_path = search_path;
  for (const auto &submodule_name_part : module_name.parts()) {
    working_file_path.add_part(submodule_name_part);
  }
  working_file_path.set_extension(".am");

  ModuleName working_module_name = module_name;
  ConstSlice<String> working_submodule_name_parts(module_name.parts().end().ptr(), 0);

  while (working_module_name.num_parts() > 0) {
    auto module_file = try_load_module(cache, file_loader, working_file_path, working_module_name);

    if (module_file.has_value()) {
      const auto &module_file_ref = *module_file.value();
      if (is_submodule_in_file(module_file_ref, working_submodule_name_parts)) {
        if (result.has_value() && result.value()->text_contents != module_file_ref.text_contents) {
          // TODO: error message about multiple files containing modules of the same name
          throw_not_implemented();
        }
        result = module_file;
      }
    }

    working_file_path.pop_part();
    working_module_name.pop_part();
    working_submodule_name_parts =
        ConstSlice(working_submodule_name_parts.ptr() - 1, working_submodule_name_parts.size() + 1);
  }
}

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
    ModuleAnalysisContext &ctx,
    ModuleType &module,
    const NodeRef &decl_node,
    const NodeRef &var_node,
    VariableKind kind,
    const Option<NodeRef> &type_specifier_node = {}
) {
  auto global_var_item = Box<GlobalVarItem>::emplace();
  global_var_item->kind = kind;

  auto global_var_decl = Box<GlobalVarDecl>::emplace();
  global_var_decl->name = String(var_node);
  global_var_decl->node = decl_node;
  global_var_decl->var = *global_var_item;
  global_var_decl->ctx = ctx;
  global_var_decl->type = global_var_item->type;
  global_var_decl->type_specifier = type_specifier_node;

  module.items.set(global_var_decl->name, move(global_var_item));
  const auto &decl_name = global_var_decl->name;
  ctx.root_scope.decls.set(decl_name, move(global_var_decl));
}

void populate_global_var_decls(
    ModuleAnalysisContext &ctx,
    ModuleType &module,
    VariableKind kind,
    const NodeRef &decl_node,
    const NodeRef &node
) {
  switch (node.type()) {
  case NodeType::LetDeclNode:
    for (NodeId init_node_id : node.as<LetDeclNode>().inits) {
      populate_global_var_decls(ctx, module, kind, decl_node, node.get(init_node_id));
    }
    break;
  case NodeType::ConstDeclNode:
    for (NodeId init_node_id : node.as<ConstDeclNode>().inits) {
      populate_global_var_decls(ctx, module, kind, decl_node, node.get(init_node_id));
    }
    break;
  case NodeType::ConstexprDeclNode:
    for (NodeId init_node_id : node.as<ConstexprDeclNode>().inits) {
      populate_global_var_decls(ctx, module, kind, decl_node, node.get(init_node_id));
    }
    break;
  case NodeType::InitializerNode:
    populate_global_var_decls(
        ctx, module, kind, decl_node, node.get(node.as<InitializerNode>().pattern)
    );
    break;
  case NodeType::UnderscorePatternNode:
    break;
  case NodeType::IdentifierPatternNode: {
    const auto &identifier_pattern_node = node.as<IdentifierPatternNode>();
    add_global_var_decl(
        ctx,
        module,
        decl_node,
        node.get(identifier_pattern_node.identifier),
        kind,
        identifier_pattern_node.type_annotation.has_value()
            ? node.get(identifier_pattern_node.type_annotation.value())
            : Option<NodeRef>()
    );
    break;
  }
  case NodeType::ArrayPatternNode:
    for (NodeId pattern_node_id : node.as<ArrayPatternNode>().elements) {
      populate_global_var_decls(ctx, module, kind, decl_node, node.get(pattern_node_id));
    }
    break;
  case NodeType::TuplePatternNode:
    for (NodeId pattern_node_id : node.as<TuplePatternNode>().elements) {
      populate_global_var_decls(ctx, module, kind, decl_node, node.get(pattern_node_id));
    }
    break;
  case NodeType::StructPatternNode:
    for (NodeId pattern_node_id : node.as<StructPatternNode>().elements) {
      populate_global_var_decls(ctx, module, kind, decl_node, node.get(pattern_node_id));
    }
    break;
  case NodeType::StructFieldPatternNode: {
    const auto &field_pattern_node = node.as<StructFieldPatternNode>();
    if (field_pattern_node.pattern.has_value()) {
      populate_global_var_decls(
          ctx, module, kind, decl_node, node.get(field_pattern_node.pattern.value())
      );
    } else {
      populate_global_var_decls(ctx, module, kind, decl_node, node.get(field_pattern_node.field));
    }
    break;
  }
  default:
    throw_unreachable();
  }
}

void populate_module_items(ModuleAnalysisContext &ctx, ModuleType &module, const NodeRef &node) {
  const auto unwrapped_node = unwrap_decl(node);
  switch (unwrapped_node.type()) {
  case NodeType::LetDeclNode:
    populate_global_var_decls(ctx, module, VariableKind::Let, node, unwrapped_node);
    break;
  case NodeType::ConstDeclNode:
    populate_global_var_decls(ctx, module, VariableKind::Const, node, unwrapped_node);
    break;
  case NodeType::ConstexprDeclNode:
    populate_global_var_decls(ctx, module, VariableKind::Constexpr, node, unwrapped_node);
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

ConstRef<ModuleFileContents> resolve_module(
    ModuleFileCache &cache,
    IFileLoader &file_loader,
    const LoaderSettings &settings,
    const ModuleName &module_name
) {
  Option<ConstRef<ModuleFileContents>> result;
  for (const auto &search_path : settings.search_path) {
    try_load_in_path(result, cache, file_loader, search_path, module_name);
  }
  if (!result.has_value()) {
    String error_message("No module '");
    module_name.to_string(error_message);
    error_message.append("' found in path");
    throw RuntimeError(move(error_message));
  }
  return result.value();
}

} // namespace amelia
