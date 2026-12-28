#include "executors.hpp"

#include "lexer/data/lexer.hpp"
#include "lexer/data/lexer_context.hpp"
#include "lexer/data/lexer_result.hpp"
#include "parser/data/node_formatter.hpp"
#include "parser/data/parser.hpp"
#include "parser/data/parser_result.hpp"
#include "sema/data/sema_context.hpp"
#include "sema/data/sema_result.hpp"
#include "sema/logic/main.hpp"
#include "testing/data/compiler_test_case.hpp"
#include "testing/data/fake_file_loader.hpp"
#include "util/data/abstract_string.hpp"
#include "util/data/runtime_error.hpp"
#include "util/data/serialize.hpp"

namespace amelia {

namespace {

const CompilerTestCaseDirective &get_file_directive(const CompilerTestCase &test_case) {
  for (const auto &directive : test_case.directives) {
    if (directive.kind == CompilerTestCaseDirectiveKind::FILE) {
      return directive;
    }
  }

  String error_message("Test case '");
  error_message.append(test_case.name);
  error_message.append("' missing a @file directive");
  throw RuntimeError(move(error_message));
}

const CompilerTestCaseDirective &get_main_module_directive(const CompilerTestCase &test_case) {
  for (const auto &directive : test_case.directives) {
    if (directive.kind == CompilerTestCaseDirectiveKind::MAIN) {
      return directive;
    }
  }

  String error_message("Test case '");
  error_message.append(test_case.name);
  error_message.append("' missing a @main directive");
  throw RuntimeError(move(error_message));
}

void prepare_loader_search_path(
    LoaderSettings &settings, ConstSlice<CompilerTestCaseDirective> directives
) {
  for (const auto &directive : directives) {
    if (directive.kind == CompilerTestCaseDirectiveKind::PATH) {
      settings.search_path.add(FilePath(directive.header));
    }
  }
}

void prepare_fake_file_loader(
    FakeFileLoader &fake_file_loader, ConstSlice<CompilerTestCaseDirective> directives
) {
  for (const auto &directive : directives) {
    if (directive.kind == CompilerTestCaseDirectiveKind::FILE) {
      fake_file_loader.add_file(FilePath(directive.header), String(directive.body));
    }
  }
}

} // namespace

void run_lexer_test_case(AbstractString &output, const CompilerTestCase &test_case) {
  const auto &file = get_file_directive(test_case);
  LexerResult result(LexerContext{FilePath(file.header)});
  Lexer::tokenize(result, file.body);
  const auto tokens = result.tokens();
  for (const auto &token : tokens) {
    token_type_to_string(output, token.type);
    output.append("(");
    output.append(token.contents);
    output.append(")\n");
  }
}

void run_parser_test_case(AbstractString &output, const CompilerTestCase &test_case) {
  const auto &file = get_file_directive(test_case);
  LexerResult lexer_result(LexerContext{FilePath(file.header)});
  Lexer::tokenize(lexer_result, file.body);
  ParserResult parser_result;
  Parser::parse_module(parser_result, lexer_result);
  NodeFormatter node_formatter(parser_result);
  node_formatter.format_node(output, parser_result.get_root_node_id());
  output.append("\n");
}

void run_sema_test_case(AbstractString &output, const CompilerTestCase &test_case) {
  SemaResult result;
  SemaContext ctx;
  ctx.result = result;

  prepare_loader_search_path(ctx.loader_settings, test_case.directives.data());

  FakeFileLoader file_loader;
  prepare_fake_file_loader(file_loader, test_case.directives.data());
  ctx.file_loader = file_loader;

  analyze_module(ctx, ModuleName(get_main_module_directive(test_case).header));

  result.serialize().to_string(output);
  output.append('\n');
}

} // namespace amelia
