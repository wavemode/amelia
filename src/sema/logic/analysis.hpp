#pragma once

namespace amelia {
struct Scope;
struct Declaration;

class String;
struct ModuleName;
struct SemaContext;
struct ModuleType;

ModuleType &require_module(SemaContext &ctx, const ModuleName &module_name);

void analyze_module(SemaContext &ctx, const ModuleName &module_name);
void analyze_module_item(SemaContext &ctx, const ModuleName &module_name, const String &item_name);

Declaration &lookup_decl(SemaContext &ctx, Scope &scope, const String &name);

} // namespace amelia
