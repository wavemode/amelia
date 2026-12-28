#include "file_path.hpp"

#include "util/data/char_iterator.hpp"
#include "util/data/text_utils.hpp"

namespace amelia {

namespace {

bool has_extension(ConstSlice<String> parts) {
  return parts.size() > 0 && TextUtils::contains(parts[parts.size() - 1], ".");
}

void extract_extension(String &ext, Slice<String> parts) {
  List<Text> split;
  TextUtils::split(split, parts[parts.size() - 1], ".", 1);
  ext.append('.');
  ext.append(split[1]);
  parts[parts.size() - 1].assign(split[0]);
}

} // namespace

FilePath::FilePath() noexcept : m_absolute(true) {}

FilePath::FilePath(Text path) : m_absolute(false) {
  if (path.size() == 0) {
    return;
  }

  if (path.data()[0] == '/') {
    m_absolute = true;
  }

  path = TextUtils::trim(path, "/");
  List<Text> split_parts;
  TextUtils::split(m_parts, path, "/");
  for (const auto &part : split_parts) {
    if (part.size() > 0) {
      m_parts.emplace_back(part);
    }
  }

  if (has_extension(m_parts.data())) {
    extract_extension(m_extension, m_parts.data());
  }
}

bool FilePath::is_absolute() const noexcept { return m_absolute; }

void FilePath::set_absolute(bool absolute) noexcept { m_absolute = absolute; }

bool FilePath::is_root() const noexcept { return m_parts.size() == 0 && m_absolute; }

void FilePath::add_part(Text part) { m_parts.emplace_back(part); }

void FilePath::pop_part() noexcept {
  if (m_parts.size() > 0) {
    m_parts.pop_back();
  }
}

Slice<String> FilePath::parts() noexcept { return m_parts.data(); }

ConstSlice<String> FilePath::parts() const noexcept { return m_parts.data(); }

size_t FilePath::num_parts() const noexcept { return m_parts.size(); }

Text FilePath::extension() const noexcept { return m_extension.text(); }

void FilePath::set_extension(Text extension) { m_extension.assign(extension); }

void FilePath::clear() noexcept { m_parts.clear(); }

void FilePath::to_string(AbstractString &output) const {
  if (m_absolute) {
    output.append('/');
  }
  for (size_t i = 0; i < m_parts.size(); ++i) {
    output.append(m_parts[i]);
    if (i < m_parts.size() - 1) {
      output.append('/');
    }
  }
  if (m_extension.size() > 0) {
    output.append(m_extension);
  }
}

uint64_t FilePath::hash_code() const {
  String out;
  to_string(out);
  return out.hash_code();
}

bool FilePath::operator==(const FilePath &other) const {
  return m_absolute == other.m_absolute && m_parts == other.m_parts;
}

bool FilePath::operator!=(const FilePath &other) const { return !(*this == other); }

bool FilePath::operator<(const FilePath &other) const { return (String(*this) < String(other)); }

bool FilePath::operator<=(const FilePath &other) const { return (String(*this) <= String(other)); }

bool FilePath::operator>(const FilePath &other) const { return (String(*this) > String(other)); }

bool FilePath::operator>=(const FilePath &other) const { return (String(*this) >= String(other)); }

} // namespace amelia
