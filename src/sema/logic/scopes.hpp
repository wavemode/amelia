#pragma once

namespace amelia {

struct Declaration;
struct SemaContext;
struct Scope;
class String;

Declaration &lookup_decl(SemaContext &ctx, Scope &scope, const String &name);

} // namespace amelia
