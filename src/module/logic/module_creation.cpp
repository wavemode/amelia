#include "module_creation.hpp"

#include "decl/data/global_var_decl.hpp"
#include "loader/data/module_file_contents.hpp"
#include "loader/logic/module_resolution.hpp"
#include "loader/logic/util.hpp"
#include "parser/logic/ast.hpp"
#include "sema/data/sema_result.hpp"

namespace amelia {

namespace {

bool module_exists(SemaResult &result, const ModuleFileContents &new_contents) {
  auto found_module = result.modules.find(new_contents.module_name);
  if (!found_module.has_value()) {
    return false;
  }

  const auto &existing_module_contents = *(*found_module.value())->file_contents.value();
  if (existing_module_contents.tokens.filename() == new_contents.tokens.filename()) {
    return true;
  }

  if (existing_module_contents.text_contents == new_contents.text_contents) {
    return true;
  }

  String error_message("Duplicate module '");
  new_contents.module_name.to_string(error_message);
  error_message.append("' in search path (already loaded from ");
  existing_module_contents.tokens.filename().to_string(error_message);
  error_message.append(')');

  throw_loader_error_at_node_id(
      new_contents, new_contents.ast.get_root_node_id(), move(error_message)
  );
}

void add_variable_decl(
    ModuleType &module, const ModuleFileContents &contents, NodeId decl_node_id, NodeId identifier
) {
  String name;
  get_identifier_text(name, contents.tokens, contents.ast, identifier);

  if (module.scope.decls.has(name)) {
    String error_message("Top-level variable '");
    error_message.append(name);
    error_message.append("' already exists");
    throw_loader_error_at_node_id(contents, identifier, move(error_message));
  }

  auto &result = module.scope.decls.set(name, Box<GlobalVarDecl>::emplace());
  result->as<GlobalVarDecl>().node = {contents, contents.ast.get_node(decl_node_id), decl_node_id};
}

void populate_variable_decls(
    ModuleType &module, const ModuleFileContents &contents, NodeId decl_node_id, NodeId node_id
) {
  const auto &node = contents.ast.get_node(node_id);
  switch (node.type()) {
  case NodeType::LetDeclNode:
    for (NodeId init_node_id : node.as_LetDeclNode().inits) {
      populate_variable_decls(module, contents, decl_node_id, init_node_id);
    }
    break;
  case NodeType::ConstDeclNode:
    for (NodeId init_node_id : node.as_ConstDeclNode().inits) {
      populate_variable_decls(module, contents, decl_node_id, init_node_id);
    }
    break;
  case NodeType::ConstexprDeclNode:
    for (NodeId init_node_id : node.as_ConstexprDeclNode().inits) {
      populate_variable_decls(module, contents, decl_node_id, init_node_id);
    }
    break;
  case NodeType::InitializerNode:
    populate_variable_decls(module, contents, decl_node_id, node.as_InitializerNode().pattern);
    break;
  case NodeType::UnderscorePatternNode:
    break;
  case NodeType::IdentifierPatternNode:
    add_variable_decl(module, contents, decl_node_id, node.as_IdentifierPatternNode().identifier);
    break;
  case NodeType::ArrayPatternNode:
    for (NodeId pattern_node_id : node.as_ArrayPatternNode().elements) {
      populate_variable_decls(module, contents, decl_node_id, pattern_node_id);
    }
    break;
  case NodeType::TuplePatternNode:
    for (NodeId pattern_node_id : node.as_TuplePatternNode().elements) {
      populate_variable_decls(module, contents, decl_node_id, pattern_node_id);
    }
    break;
  case NodeType::StructPatternNode:
    for (NodeId pattern_node_id : node.as_StructPatternNode().elements) {
      populate_variable_decls(module, contents, decl_node_id, pattern_node_id);
    }
    break;
  case NodeType::StructFieldPatternNode: {
    const auto &field_pattern_node = node.as_StructFieldPatternNode();
    if (field_pattern_node.pattern.has_value()) {
      populate_variable_decls(module, contents, decl_node_id, field_pattern_node.pattern.value());
    } else {
      populate_variable_decls(module, contents, decl_node_id, field_pattern_node.field);
    }
    break;
  }
  default:
    throw_runtime_error("populate_variable_decls: unknown node type");
  }
}

void populate_module_items(
    SemaResult &sema_result, ModuleType &module, const ModuleFileContents &contents, NodeId node_id
) {
  const auto &node = contents.ast.get_node(unwrap_decl(contents, node_id));
  switch (node.type()) {
  case NodeType::LetDeclNode:
  case NodeType::ConstDeclNode:
  case NodeType::ConstexprDeclNode:
    populate_variable_decls(module, contents, node_id, node_id);
    break;
  default:
    throw_not_implemented();
  }
}

} // namespace

void create_module(SemaResult &result, const ModuleFileContents &contents) {
  if (module_exists(result, contents)) {
    return;
  }

  auto &module = *result.modules.set(contents.module_name, Box<ModuleType>::emplace());
  module.file_contents = contents;

  NodeId root_node_id = contents.ast.get_root_node_id();
  const auto &module_node = contents.ast.get_node(root_node_id).as_ModuleNode();
  for (NodeId decl_node_id : module_node.decls.value()) {
    populate_module_items(result, module, contents, decl_node_id);
  }
}

} // namespace amelia
