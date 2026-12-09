#include "location.hpp"

#include "util/data/text_utils.hpp"

namespace amelia {

void Location::to_string(AbstractString &output) const {
  filename->to_string(output);
  output.append(':');
  TextUtils::to_string(output, line);
  output.append(':');
  TextUtils::to_string(output, column);
}

} // namespace amelia
