#pragma once

namespace amelia {

struct AbstractString;
struct FilePath;

struct IFileWriter {
  virtual void write_file(const FilePath &file_path, const AbstractString &contents) = 0;
  virtual void append_file(const FilePath &file_path, const AbstractString &contents) = 0;

  virtual ~IFileWriter() = default;
};

} // namespace amelia
