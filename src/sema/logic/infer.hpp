#pragma once

namespace amelia {

template <typename T> class Flex;
struct Type;
struct Declaration;
struct SemaContext;

void infer_type_of_decl(SemaContext &ctx, Declaration &decl);

} // namespace amelia
