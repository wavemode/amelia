#pragma once

namespace amelia {

struct Location;
struct AbstractString;

void location_to_string(AbstractString &output, const Location &location);

} // namespace amelia
