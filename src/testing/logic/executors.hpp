#pragma once

namespace amelia {

struct AbstractString;
struct CompilerTestCase;

void run_lexer_test_case(AbstractString &output, const CompilerTestCase &test_case);
void run_parser_test_case(AbstractString &output, const CompilerTestCase &test_case);
void run_sema_test_case(AbstractString &output, const CompilerTestCase &test_case);

} // namespace amelia
