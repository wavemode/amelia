#include "sema/data/sema_context.hpp"
#include "sema/logic/analyze.hpp"
#include "testing/data/fake_file_loader.hpp"
#include "util/data/serialize.hpp"
#include "util/effect/console_printer.hpp"

using namespace amelia;

int main() {
  FakeFileLoader file_loader;
  file_loader.add_file("a/b/c.am", "let x = 5");

  SemaResult result;
  SemaContext ctx;
  ctx.result = result;
  ctx.file_loader = file_loader;
  ctx.loader_settings.search_path.add(FilePath("a"));

  analyze_module(ctx, ModuleName("b::c"));
  ConsolePrinter().println(String(result.serialize()));
}
