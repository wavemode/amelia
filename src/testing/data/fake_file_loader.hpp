#pragma once

#include "util/data/map.hpp"
#include "util/data/string.hpp"
#include "util/interface/file_loader.hpp"

namespace amelia {

class FakeFileLoader : public IFileLoader {
public:
  void add_file(const FilePath &file_path, String &&content);

  void load_file(AbstractString &output, const AbstractString &file_path) override;

  Option<RuntimeError> try_load_file(
      AbstractString &output, const AbstractString &file_path
  ) override;

private:
  Map<FilePath, String> m_files;
};

} // namespace amelia
