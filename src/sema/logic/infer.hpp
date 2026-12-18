#pragma once

namespace amelia {

struct Declaration;
struct Scope;
struct SemaContext;

void infer_declaration(SemaContext &ctx, Scope &scope, Declaration &decl);

} // namespace amelia
