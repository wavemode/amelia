#pragma once

namespace amelia {

struct LoaderSettings;
struct ModuleName;
struct LoaderResult;
struct IFileLoader;

void import_module(
    LoaderResult &result,
    IFileLoader &file_loader,
    const ModuleName &module_name,
    const LoaderSettings &settings
);

} // namespace amelia
