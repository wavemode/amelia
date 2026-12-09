#include "module_files.hpp"

#include "lexer/data/lexer.hpp"
#include "loader/data/import_decl_details.hpp"
#include "loader/data/loaded_import_decl.hpp"
#include "loader/data/loaded_item_decl.hpp"
#include "loader/data/loaded_module_import_decl.hpp"
#include "loader/data/loaded_named_import_decl.hpp"
#include "loader/data/loaded_submodule_decl.hpp"
#include "loader/data/loaded_variable_decl.hpp"
#include "loader/data/loaded_wildcard_import_decl.hpp"
#include "loader/data/loader_settings.hpp"
#include "loader/data/module_file_details.hpp"
#include "loader/logic/util.hpp"
#include "parser/data/parser.hpp"
#include "parser/logic/ast.hpp"
#include "util/data/runtime_error.hpp"
#include "util/data/set.hpp"
#include "util/interface/file_loader.hpp"

namespace amelia {

namespace {

const Location &get_identifier_text(
    String &output, const ModuleFileContents &file_contents, NodeId node_id
) {
  get_identifier_text(output, file_contents.tokens, file_contents.ast, node_id);
  return node_location(file_contents.tokens, file_contents.ast, node_id);
}

Option<Box<ModuleFileContents>> read_module_file(IFileLoader &file_loader, const FilePath &path) {
  auto result = Box<ModuleFileContents>::emplace(String(), LexerResult(), ParserResult());

  auto err = file_loader.try_load_file(result->text_contents, path);
  if (err.has_value()) {
    return {};
  }

  result->tokens.set_filename(FilePath(path));
  Lexer::tokenize(result->tokens, result->text_contents);
  Parser::parse_module(result->ast, result->tokens);

  return result;
}

void add_to_module_body(
    const ModuleFileContents &module_file_contents,
    List<Box<LoadedImportDecl>> &import_decls,
    List<Box<LoadedTopLevelDecl>> &top_level_decls,
    Box<LoadedTopLevelDecl> &&decl,
    NodeId decl_node_id
) {
  if (decl->is<LoadedImportDecl>()) {
    if (top_level_decls.size() > 0) {
      throw_error_at_node_id(
          module_file_contents, decl_node_id, "Imports must appear before any declarations"
      );
    }

    import_decls.push_back(Box<LoadedImportDecl>::downcast(move(decl)));
  } else {
    top_level_decls.push_back(move(decl));
  }
}

NodeId extract_visibility(
    LoadedDeclarationVisibility &output,
    const ModuleFileContents &module_file_contents,
    NodeId node_id
) {
  auto node = module_file_contents.ast.get_node(node_id);
  if (node.type() == NodeType::VisibilityNode) {
    const auto &visibility_node = node.as_VisibilityNode();
    if (visibility_node.visibility != DeclarationVisibility::Default &&
        visibility_node.visibility != DeclarationVisibility::Local &&
        visibility_node.visibility != DeclarationVisibility::Public) {
      throw_error_at_node_id(
          module_file_contents, node_id, "Invalid top-level visibility modifier"
      );
    }

    output.visibility = visibility_node.visibility;

    if (visibility_node.scope.has_value()) {
      if (visibility_node.visibility != DeclarationVisibility::Local) {
        throw_error_at_node_id(
            module_file_contents,
            node_id,
            "Visibility scope is only allowed with 'local' visibility"
        );
      }

      String scope;
      get_identifier_text(scope, module_file_contents, visibility_node.scope.value());
      output.scope = ModuleName(scope);
    }

    node_id = visibility_node.decl;
  }

  return node_id;
}

NodeId extract_annotations(
    List<NodeId> &output, const ModuleFileContents &module_file_contents, NodeId node_id
) {
  const auto *node = &module_file_contents.ast.get_node(node_id);
  while (node->type() == NodeType::AnnotationNode) {
    const auto &annotation_node = node->as_AnnotationNode();
    output.push_back(node_id);
    node_id = annotation_node.stmt;
    node = &module_file_contents.ast.get_node(node_id);
  }
  return node_id;
}

void get_init_pattern_names(
    List<String> &output, const ModuleFileContents &module_file_contents, NodeId node_id
) {
  const auto &node = module_file_contents.ast.get_node(node_id);
  switch (node.type()) {
  case NodeType::UnderscorePatternNode:
    break;
  case NodeType::IdentifierPatternNode:
    get_identifier_text(
        output.emplace_back(), module_file_contents, node.as_IdentifierPatternNode().identifier
    );
    break;
  case NodeType::ArrayPatternNode:
    for (const auto &element_node_id : node.as_ArrayPatternNode().elements) {
      get_init_pattern_names(output, module_file_contents, element_node_id);
    }
    break;
  case NodeType::TuplePatternNode:
    for (const auto &element_node_id : node.as_TuplePatternNode().elements) {
      get_init_pattern_names(output, module_file_contents, element_node_id);
    }
    break;
  case NodeType::StructFieldPatternNode:
    if (node.as_StructFieldPatternNode().pattern.has_value()) {
      get_init_pattern_names(
          output, module_file_contents, node.as_StructFieldPatternNode().pattern.value()
      );
    } else {
      get_init_pattern_names(output, module_file_contents, node.as_StructFieldPatternNode().field);
    }
    break;
  case NodeType::StructPatternNode:
    for (const auto &element_node_id : node.as_StructPatternNode().elements) {
      get_init_pattern_names(output, module_file_contents, element_node_id);
    }
    break;
  default:
    throw_not_implemented();
  }
}

Box<LoadedTopLevelDecl> build_variable_decl(
    List<NodeId> &&annotations,
    LoadedDeclarationVisibility &&visibility,
    NodeId node_id,
    const ModuleFileContents &module_file_contents
) {
  const auto &node = module_file_contents.ast.get_node(node_id);
  const List<NodeId> &inits = node.type() == NodeType::LetDeclNode ? node.as_LetDeclNode().inits
                                                                   : node.as_ConstDeclNode().inits;

  List<String> names;
  for (NodeId init_node_id : inits) {
    const auto &init_node = module_file_contents.ast.get_node(init_node_id);
    get_init_pattern_names(names, module_file_contents, init_node.as_InitializerNode().pattern);
  }

  return Box<LoadedVariableDecl>::emplace(
      LoadedTopLevelDecl(move(annotations), move(visibility), node_id), move(names)
  );
}

void extract_item_name(
    String &output, const ModuleFileContents &module_file_contents, NodeId node_id
) {
  const auto &node = module_file_contents.ast.get_node(node_id);
  switch (node.type()) {
  case NodeType::ClassDeclNode:
    get_identifier_text(output, module_file_contents, node.as_ClassDeclNode().name);
    break;
  case NodeType::OpenDeclNode:
    extract_item_name(output, module_file_contents, node.as_OpenDeclNode().decl);
    break;
  case NodeType::AbstractDeclNode:
    extract_item_name(output, module_file_contents, node.as_AbstractDeclNode().decl);
    break;
  case NodeType::RecordDeclNode:
    extract_item_name(output, module_file_contents, node.as_RecordDeclNode().decl);
    break;
  case NodeType::ConceptDeclNode:
    get_identifier_text(output, module_file_contents, node.as_ConceptDeclNode().name);
    break;
  case NodeType::EnumDeclNode:
    get_identifier_text(output, module_file_contents, node.as_EnumDeclNode().name);
    break;
  case NodeType::FunctionDeclNode:
    get_identifier_text(output, module_file_contents, node.as_FunctionDeclNode().name);
    break;
  case NodeType::AsyncDeclNode:
    extract_item_name(output, module_file_contents, node.as_AsyncDeclNode().decl);
    break;
  case NodeType::ImplicitDeclNode:
    get_identifier_text(output, module_file_contents, node.as_ImplicitDeclNode().name);
    break;
  case NodeType::TypeDeclNode:
    get_identifier_text(output, module_file_contents, node.as_TypeDeclNode().name);
    break;
  case NodeType::UnionDeclNode:
    get_identifier_text(output, module_file_contents, node.as_UnionDeclNode().name);
    break;
  default:
    throw_not_implemented();
  }
}

Box<LoadedTopLevelDecl> build_item_declaration(
    List<NodeId> &&annotations,
    LoadedDeclarationVisibility &&visibility,
    NodeId node_id,
    const ModuleFileContents &module_file_contents
) {
  String name;
  extract_item_name(name, module_file_contents, node_id);

  return Box<LoadedItemDecl>::emplace(
      LoadedTopLevelDecl(move(annotations), move(visibility), node_id), move(name)
  );
}

Box<LoadedModuleImportDecl> build_module_import_decl(
    List<NodeId> &&annotations,
    LoadedDeclarationVisibility &&visibility,
    ModuleName &&module_name,
    NodeId node_id,
    const ModuleFileContents &module_file_contents
) {
  const auto &node = module_file_contents.ast.get_node(node_id).as_ImportDeclNode();

  if (node.hiding_clause.has_value()) {
    throw_error_at_node_id(
        module_file_contents, node_id, "Hiding clause is not allowed in non-wildcard import"
    );
  }

  Option<String> alias;
  if (node.alias.has_value()) {
    get_identifier_text(alias.emplace(), module_file_contents, node.alias.value());
  }
  return Box<LoadedModuleImportDecl>::emplace(
      LoadedImportDecl{
          LoadedTopLevelDecl{move(annotations), move(visibility), node_id}, move(module_name)
      },
      move(alias)
  );
}

Box<LoadedNamedImportDecl> build_named_import_decl(
    List<NodeId> &&annotations,
    LoadedDeclarationVisibility &&visibility,
    ModuleName &&module_name,
    NodeId node_id,
    const ModuleFileContents &module_file_contents
) {
  const auto &node = module_file_contents.ast.get_node(node_id).as_ImportDeclNode();

  if (node.hiding_clause.has_value()) {
    throw_error_at_node_id(
        module_file_contents, node_id, "Hiding clause is not allowed in non-wildcard import"
    );
  }

  if (node.alias.has_value()) {
    throw_error_at_node_id(
        module_file_contents, node_id, "Module alias not allowed in import with named items"
    );
  }

  List<LoadedNamedImportItem> items;
  for (NodeId item_node_id : node.items.value()) {
    const auto &item_node = module_file_contents.ast.get_node(item_node_id);
    if (item_node.type() == NodeType::ImportItemWildcardNode) {
      throw_error_at_node_id(
          module_file_contents,
          item_node_id,
          "Wildcard import not allowed in import with named items"
      );
    }

    const auto &named_item_node = item_node.as_ImportItemNode();
    auto &item = items.emplace_back();
    get_identifier_text(item.name, module_file_contents, named_item_node.name);
    if (named_item_node.alias.has_value()) {
      get_identifier_text(
          item.alias.emplace(), module_file_contents, named_item_node.alias.value()
      );
    }
  }

  return Box<LoadedNamedImportDecl>::emplace(
      LoadedImportDecl{
          LoadedTopLevelDecl{move(annotations), move(visibility), node_id}, move(module_name)
      },
      move(items)
  );
}

Box<LoadedWildcardImportDecl> build_wildcard_import_decl(
    List<NodeId> &&annotations,
    LoadedDeclarationVisibility &&visibility,
    ModuleName &&module_name,
    NodeId node_id,
    const ModuleFileContents &module_file_contents
) {
  Set<String> hidden_items;
  const auto &node = module_file_contents.ast.get_node(node_id).as_ImportDeclNode();

  if (node.hiding_clause.has_value()) {
    const auto &hiding_clause_node =
        module_file_contents.ast.get_node(node.hiding_clause.value()).as_ImportHidingClauseNode();
    for (NodeId hidden_item_node_id : hiding_clause_node.hidden_items) {
      String hidden_name;
      get_identifier_text(hidden_name, module_file_contents, hidden_item_node_id);
      hidden_items.add(move(hidden_name));
    }
  }

  return Box<LoadedWildcardImportDecl>::emplace(
      LoadedImportDecl{
          LoadedTopLevelDecl{move(annotations), move(visibility), node_id}, move(module_name)
      },
      move(hidden_items)
  );
}

Box<LoadedImportDecl> build_import_decl(
    List<NodeId> &&annotations,
    LoadedDeclarationVisibility &&visibility,
    NodeId node_id,
    const ModuleFileContents &module_file_contents
) {
  const auto &node = module_file_contents.ast.get_node(node_id).as_ImportDeclNode();

  String module_name_text;
  get_identifier_text(module_name_text, module_file_contents, node.module);
  ModuleName module_name(module_name_text);

  if (node.items.has_value()) {
    const auto &items = node.items.value();
    if (items.size() == 1 &&
        module_file_contents.ast.get_node(items[0]).type() == NodeType::ImportItemWildcardNode) {
      return build_wildcard_import_decl(
          move(annotations), move(visibility), move(module_name), node_id, module_file_contents
      );
    }

    return build_named_import_decl(
        move(annotations), move(visibility), move(module_name), node_id, module_file_contents
    );
  }

  return build_module_import_decl(
      move(annotations), move(visibility), move(module_name), node_id, module_file_contents
  );
}

Box<LoadedTopLevelDecl> build_module_decl(
    List<NodeId> &&annotations,
    LoadedDeclarationVisibility &&visibility,
    NodeId node_id,
    const ModuleName &parent_module_name,
    const ModuleFileContents &module_file_contents
);

Box<LoadedTopLevelDecl> build_top_level_declaration(
    const ModuleFileContents &module_file_contents, const ModuleName &module_name, NodeId node_id
) {

  List<NodeId> annotations;
  node_id = extract_annotations(annotations, module_file_contents, node_id);
  LoadedDeclarationVisibility visibility;
  NodeId visibility_node_id = node_id;
  node_id = extract_visibility(visibility, module_file_contents, node_id);

  if (visibility.scope.has_value() &&
      !is_module_within_scope(module_name, visibility.scope.value())) {
    throw_error_at_node_id(
        module_file_contents,
        visibility_node_id,
        "Current module is not within declared visibility scope"
    );
  }

  auto node = module_file_contents.ast.get_node(node_id);

  switch (node.type()) {
  case NodeType::ImportDeclNode:
    return build_import_decl(move(annotations), move(visibility), node_id, module_file_contents);
  case NodeType::ModuleNode:
    return build_module_decl(
        move(annotations), move(visibility), node_id, module_name, module_file_contents
    );
  case NodeType::LetDeclNode:
  case NodeType::ConstDeclNode:
    return build_variable_decl(move(annotations), move(visibility), node_id, module_file_contents);
  case NodeType::ClassDeclNode:
  case NodeType::OpenDeclNode:
  case NodeType::AbstractDeclNode:
  case NodeType::RecordDeclNode:
  case NodeType::ConceptDeclNode:
  case NodeType::EnumDeclNode:
  case NodeType::FunctionDeclNode:
  case NodeType::AsyncDeclNode:
  case NodeType::ImplicitDeclNode:
  case NodeType::TypeDeclNode:
  case NodeType::UnionDeclNode:
    return build_item_declaration(
        move(annotations), move(visibility), node_id, module_file_contents
    );
  default:
    throw_error_at_node_id(module_file_contents, node_id, "Invalid top-level declaration");
  }
}

Box<LoadedSubmoduleBody> build_submodule_body(
    const ModuleName &module_name,
    const ModuleFileContents &module_file_contents,
    LoadedDeclarationVisibility &&declaration_visibility,
    NodeId root_node_id
) {
  List<Box<LoadedImportDecl>> import_decls;
  List<Box<LoadedTopLevelDecl>> top_level_decls;

  auto module_node = module_file_contents.ast.get_node(root_node_id);
  for (NodeId decl_node_id : module_node.as_ModuleNode().decls.value()) {
    auto decl = build_top_level_declaration(module_file_contents, module_name, decl_node_id);
    if (decl->is<LoadedModuleNameDecl>()) {
      throw_error_at_node_id(
          module_file_contents, decl_node_id, "Module name declaration is not allowed in submodule"
      );
    }
    add_to_module_body(
        module_file_contents, import_decls, top_level_decls, move(decl), decl_node_id
    );
  }

  return Box<LoadedSubmoduleBody>::emplace(
      LoadedModuleBody{ModuleName(module_name), move(import_decls), move(top_level_decls)},
      move(declaration_visibility)
  );
}

Box<LoadedTopLevelDecl> build_module_decl(
    List<NodeId> &&annotations,
    LoadedDeclarationVisibility &&visibility,
    NodeId node_id,
    const ModuleName &parent_module_name,
    const ModuleFileContents &module_file_contents
) {
  const auto &node = module_file_contents.ast.get_node(node_id).as_ModuleNode();

  String module_name_text;
  get_identifier_text(module_name_text, module_file_contents, node.name.value());

  if (node.decls.has_value()) {
    // this is a submodule declaration
    ModuleName submodule_name = parent_module_name;
    submodule_name.add_part(module_name_text);
    auto body = build_submodule_body(
        submodule_name, module_file_contents, LoadedDeclarationVisibility(visibility), node_id
    );
    return Box<LoadedSubmoduleDecl>::emplace(
        LoadedTopLevelDecl(move(annotations), move(visibility), node_id), move(body)
    );
  }

  // this is just a module name declaration
  return Box<LoadedModuleNameDecl>::emplace(
      LoadedTopLevelDecl(move(annotations), move(visibility), node_id), move(module_name_text)
  );
}

Box<LoadedTopLevelModuleBody> build_top_level_module_body(
    const ModuleName &module_name, const ModuleFileContents &module_file_contents
) {
  Option<Box<LoadedModuleNameDecl>> name_decl;
  List<Box<LoadedImportDecl>> import_decls;
  List<Box<LoadedTopLevelDecl>> top_level_decls;

  auto module_node = module_file_contents.ast.get_node(module_file_contents.ast.get_root_node_id());
  for (NodeId decl_node_id : module_node.as_ModuleNode().decls.value()) {
    auto decl = build_top_level_declaration(module_file_contents, module_name, decl_node_id);
    if (decl->is<LoadedModuleNameDecl>()) {
      if (decl->as<LoadedModuleNameDecl>().name != module_name.short_name()) {
        throw_error_at_node_id(
            module_file_contents, decl_node_id, "Module name declaration does not match file name"
        );
      }

      if (import_decls.size() > 0 || top_level_decls.size() > 0) {
        throw_error_at_node_id(
            module_file_contents,
            decl_node_id,
            "Module name declaration must appear before any declarations or imports"
        );
      }

      if (name_decl.has_value()) {
        throw_error_at_node_id(
            module_file_contents, decl_node_id, "Duplicate module name declaration"
        );
      }

      name_decl = Box<LoadedModuleNameDecl>::downcast(move(decl));
    } else {
      add_to_module_body(
          module_file_contents, import_decls, top_level_decls, move(decl), decl_node_id
      );
    }
  }

  return Box<LoadedTopLevelModuleBody>::emplace(
      LoadedModuleBody{ModuleName(module_name), move(import_decls), move(top_level_decls)},
      move(name_decl)
  );
}

void gather_imports(
    List<ImportDeclDetails> &output,
    const ModuleFileContents &module_file,
    const LoadedModuleBody &module
) {
  for (const auto &import_decl : module.import_decls) {
    output.push_back(ImportDeclDetails{module_file, *import_decl});
  }
}

void gather_all_imports_in_file(
    List<ImportDeclDetails> &output,
    const ModuleFileContents &file_contents,
    const LoadedModuleBody &module
) {
  gather_imports(output, file_contents, module);
  for (const auto &item : module.top_level_decls) {
    if (item->is<LoadedSubmoduleDecl>()) {
      gather_all_imports_in_file(output, file_contents, *item->as<LoadedSubmoduleDecl>().body);
    }
  }
}

} // namespace

void load_module_files(
    IFileLoader &file_loader,
    Set<ModuleName> &seen_module_names,
    Map<FilePath, Box<ModuleFileDetails>> &loaded_files,
    const LoaderSettings &settings,
    const ModuleName &module_name
) {
  if (seen_module_names.has(module_name)) {
    return;
  }

  for (const auto &search_path : settings.search_path) {
    auto working_file_path = search_path;
    working_file_path.set_extension(".am");

    for (const auto &part : module_name.parts()) {
      working_file_path.add_part(part);
    }

    auto working_module_name = module_name;
    while (working_module_name.num_parts() > 0) {
      if (!loaded_files.has(working_file_path)) {
        auto file_contents = read_module_file(file_loader, working_file_path);
        if (file_contents.has_value()) {
          auto body = build_top_level_module_body(working_module_name, **file_contents);
          auto file_details =
              Box<ModuleFileDetails>::emplace(move(file_contents.value()), move(body));
          auto &file_details_ref = *file_details;
          loaded_files.set(working_file_path, move(file_details));

          List<ImportDeclDetails> imports;
          gather_all_imports_in_file(imports, *file_details_ref.contents, *file_details_ref.body);
          for (const auto &import : imports) {
            load_module_files(
                file_loader, seen_module_names, loaded_files, settings, import.decl->module_name
            );
          }
        }
      }
      working_module_name.pop_part();
      working_file_path.pop_part();
    }
  }

  seen_module_names.add(module_name);
}

} // namespace amelia
