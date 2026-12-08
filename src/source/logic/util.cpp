#include "util.hpp"

#include "source/data/location.hpp"
#include "util/data/text_utils.hpp"

namespace amelia {

void location_to_string(AbstractString &output, const Location &location) {
  location.filename->to_string(output);
  output.append(':');
  TextUtils::to_string(output, location.line);
  output.append(':');
  TextUtils::to_string(output, location.column);
}

} // namespace amelia
