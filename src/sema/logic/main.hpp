#pragma once

namespace amelia {

class String;
struct SemaContext;
struct ModuleName;

void analyze_module(SemaContext &ctx, const ModuleName &module_name);

void analyze_module_item(SemaContext &ctx, const ModuleName &module_name, const String &item_name);

} // namespace amelia
