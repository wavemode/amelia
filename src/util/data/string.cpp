#include "string.hpp"

#include <cstdint>

#include "util/data/char_iterator.hpp"

namespace amelia {

String::String() noexcept = default;

String::String(ConstSlice<char> str) {
  if (str.size() > 0) {
    CharIterator::validate(str);
    m_str.assign(str);
    m_str.push_back('\0');
  }
}

String::String(Text text) {
  if (text.size() > 0) {
    m_str.assign(text.data());
    m_str.push_back('\0');
  }
}

String::String(const String &other) : m_str(other.m_str) {}

String::String(String &&other) noexcept : m_str(move(other.m_str)) {}

String &String::operator=(const String &other) {
  if (this != &other) {
    m_str = other.m_str;
  }
  return *this;
}

String &String::operator=(String &&other) noexcept {
  if (this != &other) {
    m_str = move(other.m_str);
  }
  return *this;
}

String::~String() = default;

const char *String::c_str() const noexcept {
  if (size() == 0) {
    return "";
  }
  return m_str.data().ptr();
}

Slice<char> String::data() noexcept {
  if (size() == 0) {
    return {};
  }
  return {m_str.data().ptr(), m_str.size() - 1};
}

ConstSlice<char> String::data() const noexcept {
  if (size() == 0) {
    return {};
  }
  return {m_str.data().ptr(), m_str.size() - 1};
}

size_t String::size() const noexcept {
  if (m_str.size() == 0) {
    return 0;
  }
  return m_str.size() - 1;
}

void String::reserve(size_t new_capacity) { m_str.reserve(new_capacity + 1); }

void String::append(ConstSlice<char> str) {
  if (str.size() > 0) {
    CharIterator::validate(str);
  }

  if (size() == 0) {
    m_str.assign(str);
    m_str.push_back('\0');
  } else {
    m_str.pop_back();
    m_str.append(str);
    m_str.push_back('\0');
  }
}

void String::append(Text other) {
  if (size() == 0) {
    m_str.assign(other.data());
    m_str.push_back('\0');
  } else {
    m_str.pop_back();
    m_str.append(other.data());
    m_str.push_back('\0');
  }
}

void String::append(uint32_t code_point) {
  if (size() == 0) {
    m_str.clear();
    CharIterator::append(m_str, code_point);
    m_str.push_back('\0');
  } else {
    m_str.pop_back();
    CharIterator::append(m_str, code_point);
    m_str.push_back('\0');
  }
}

void String::assign(Text text) {
  m_str.assign(text.data());
  m_str.push_back('\0');
}

void String::clear() noexcept { m_str.clear(); }

Text String::text() const noexcept {
  Text result;
  if (size() == 0) {
    return result;
  }

  result.m_slice = ConstSlice(m_str.data().ptr(), m_str.size() - 1);
  return result;
}

uint64_t String::hash_code() const noexcept { return amelia::hash(text()); }

CharIterator String::begin() const { return CharIterator(data()); }

CharIterator String::end() const { return begin().end(); }

String String::operator+(const String &other) const {
  String result(*this);
  result.append(other);
  return result;
}

String &String::operator+=(const String &other) {
  append(other);
  return *this;
}

String String::operator+(Text other) const {
  String result(*this);
  result.append(other);
  return result;
}

String &String::operator+=(Text other) {
  append(other);
  return *this;
}

bool String::operator==(const String &other) const {
  return CharIterator::compare(data(), other.data()) == 0;
}

bool String::operator!=(const String &other) const { return !(*this == other); }

bool String::operator<(const String &other) const {
  return CharIterator::compare(data(), other.data()) < 0;
}

bool String::operator<=(const String &other) const {
  return CharIterator::compare(data(), other.data()) <= 0;
}

bool String::operator>(const String &other) const { return !(*this <= other); }

bool String::operator>=(const String &other) const { return !(*this < other); }

String::operator Text() const noexcept { return text(); }

String String::from(const char *c_str) { return String(Text::from(c_str)); }

String String::from_owned(char *c_str) {
  Text text = Text::from(c_str);
  String result;
  result.m_str = List<char>::from_owned(c_str, text.size());
  return result;
}

String String::from(List<char> str) {
  CharIterator::validate(str.data());
  str.push_back('\0');
  String result;
  result.m_str = move(str);
  return result;
}

} // namespace amelia
