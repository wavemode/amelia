#pragma once

namespace amelia {

struct Declaration;
struct Scope;
struct SemaContext;

void typecheck_declaration(SemaContext &ctx, Scope &scope, Declaration &decl);

} // namespace amelia
