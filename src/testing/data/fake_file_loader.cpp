#include "fake_file_loader.hpp"

#include "util/data/file_path.hpp"
#include "util/data/runtime_error.hpp"

namespace amelia {

void FakeFileLoader::add_file(const FilePath &file_path, String &&content) {
  m_files.set(file_path, move(content));
}

void FakeFileLoader::load_file(AbstractString &output, const AbstractString &file_path) {
  auto result = try_load_file(output, file_path);
  if (result.has_value()) {
    throw RuntimeError(result.value());
  }
}

Option<RuntimeError> FakeFileLoader::try_load_file(
    AbstractString &output, const AbstractString &file_path
) {
  auto result = m_files.find(FilePath(file_path.text()));
  if (result.has_value()) {
    output.append(result.value()->text());
    return {};
  }
  String error_message("File not found: ");
  error_message.append(file_path.text());
  return RuntimeError(move(error_message));
}

} // namespace amelia
