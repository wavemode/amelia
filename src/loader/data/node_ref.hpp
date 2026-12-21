#pragma once

#include "parser/data/node.hpp"
#include "util/data/ref.hpp"

namespace amelia {

struct Token;
struct Location;
class String;
struct ModuleFileContents;

using NodeId = int32_t;
using TokenId = int32_t;

struct NodeRef {
  Option<ConstRef<ModuleFileContents>> file;
  Option<ConstRef<Node>> node;
  Option<NodeId> id;

  NodeRef get(NodeId nid) const;

  const Node &operator*() const;
  const Node *operator->() const;

  template <typename T> bool is() const { return false; }
  template <typename T> const T &as() const { throw_runtime_error("Node type mismatch"); }

  const Location &location() const;

  const Token &start_token() const;
  TokenId start_token_id() const;
  const Token &end_token() const;
  TokenId end_token_id() const;

  void to_string(String &output) const;

  NodeType type() const;
};

#define X(NODE_TYPE)                                                                               \
  template <> inline bool NodeRef::is<NODE_TYPE>() const {                                         \
    return node.value()->type() == NodeType::NODE_TYPE;                                            \
  }
NODE_TYPE_LIST
#undef X

#define X(NODE_TYPE)                                                                               \
  template <> inline const NODE_TYPE &NodeRef::as<NODE_TYPE>() const {                             \
    return node.value()->as_##NODE_TYPE();                                                         \
  }                                                                                                \
  NODE_TYPE_LIST
#undef X

} // namespace amelia
