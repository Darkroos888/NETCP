/**
 * @file file.h
 * @author your name (you@domain.com)
 * @brief  Declaration of the File class for handling file I/O operations.
 * @version 0.1
 * @date 2023-12-06
 *
 * @copyright Copyright (c) 2023
 *
 */

#include "tools.h"

class File {
 public:
  File(const char*, int = O_RDONLY);
  File() = default;

  size_t getSize() const { return file_size_; }
  int getFD() const { return file_fd_; }

  std::vector<uint8_t> read(std::vector<uint8_t>&);

  std::error_code write(const std::vector<uint8_t>& buffer);

  std::error_code read_file(std::vector<uint8_t>& buffer);

 private:
  int file_fd_;  // Descriptor de archivo
  size_t file_size_;
};