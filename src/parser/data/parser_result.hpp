#pragma once

#include "parser/data/node.hpp"
#include "parser/interfaces/abstract_node_repository.hpp"

namespace amelia {

class ParserResult : public AbstractNodeRepository {
public:
  const Node &get_node(NodeId id) const override {
    if (static_cast<size_t>(id) >= m_nodes.size()) {
      throw_runtime_error("Invalid node ID");
    }
    return m_nodes[static_cast<size_t>(id)];
  }

  template <typename NT> NodeId add_node(TokenId start, TokenId end, NT node) {
    const auto id = static_cast<NodeId>(m_nodes.size());
    m_nodes.emplace_back(start, end, move(node));
    return id;
  }

  Slice<Node> nodes() noexcept { return m_nodes.data(); }

  ConstSlice<Node> nodes() const noexcept { return m_nodes.data(); }

  void set_root_node_id(NodeId id) { m_root_node_id = id; }

  NodeId get_root_node_id() const {
    if (!m_root_node_id.has_value()) {
      throw_runtime_error("Root node ID has not been set");
    }
    return m_root_node_id.value();
  }

private:
  List<Node> m_nodes;
  Option<NodeId> m_root_node_id;
};

} // namespace amelia
