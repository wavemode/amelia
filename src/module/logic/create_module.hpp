#pragma once

namespace amelia {

struct ModuleFileContents;
struct ModuleName;
struct SemaResult;

void create_module(SemaResult &result, const ModuleFileContents &contents);

} // namespace amelia
