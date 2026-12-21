#pragma once

#include "loader/data/node_ref.hpp"
#include "util/data/box.hpp"

namespace amelia {

template <typename T> class Flex;
struct Type;

struct Declaration : Dynamic {
  String name;
  NodeRef node;
  Option<Ref<Option<Flex<Type>>>> type;
  Option<Box<Declaration>> shadowed_decl;
};

} // namespace amelia
