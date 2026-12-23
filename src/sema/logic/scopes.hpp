#pragma once

namespace amelia {

struct Declaration;
struct SemaContext;
struct Scope;
class String;

// TODO: node id for error message
Declaration &lookup_decl(SemaContext &ctx, Scope &scope, const String &name);

} // namespace amelia
