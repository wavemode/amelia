#pragma once

#include "util/data/serialize.hpp"
#include "util/data/string.hpp"
#include "util/data/text_utils.hpp"

namespace amelia {

template <HasToString T> String stringify(T value) {
  String result;
  value.to_string(result);
  return result;
}

template <HasSerialize T> String stringify(T value) {
  String result;
  value.serialize().to_string(result);
  return result;
}

template <typename T> String stringify(T value) {
  String result;
  TextUtils::to_string(result, value);
  return result;
}

} // namespace amelia
