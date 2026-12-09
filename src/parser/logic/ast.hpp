#pragma once

#include <cstdint>

namespace amelia {

struct AbstractString;
struct LexerResult;
class ParserResult;
using NodeId = int32_t;
struct Location;

const Location &node_location(const LexerResult &tokens, const ParserResult &ast, NodeId node_id);
void get_identifier_text(
    AbstractString &output, const LexerResult &tokens, const ParserResult &ast, NodeId node_id
);

} // namespace amelia
