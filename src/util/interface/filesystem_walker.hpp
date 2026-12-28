#pragma once

namespace amelia {

struct FilePath;
class Text;
template <typename T> class List;

struct IFilesystemWalker {
  virtual void walk(
      List<FilePath> &output, Text root, bool regular_files_only = true, bool ignore_errors = true
  ) = 0;

  virtual ~IFilesystemWalker() = default;
};

} // namespace amelia
