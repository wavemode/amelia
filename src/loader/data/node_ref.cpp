#include "node_ref.hpp"

#include "loader/data/module_file_contents.hpp"
#include "parser/logic/ast.hpp"

namespace amelia {

NodeRef NodeRef::get(NodeId node_id) const {
  return {file, file.value()->ast.get_node(node_id), node_id};
}

const Node &NodeRef::operator*() const { return *node; }

const Node *NodeRef::operator->() const { return &*node.value(); }

const Location &NodeRef::location() const { return start_token().location; }

const Token &NodeRef::start_token() const {
  return file.value()->tokens.get_token(start_token_id());
}

TokenId NodeRef::start_token_id() const { return node.value()->start_token(); }

const Token &NodeRef::end_token() const { return file.value()->tokens.get_token(end_token_id()); }

TokenId NodeRef::end_token_id() const { return node.value()->end_token(); }

void NodeRef::to_string(String &output) const {
  get_identifier_text(output, file.value()->tokens, file.value()->ast, id.value());
}

NodeType NodeRef::type() const { return node.value()->type(); }

} // namespace amelia
