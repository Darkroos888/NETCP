/**
 * @file file.cc
 * @author your name (you@domain.com)
 * @brief Implementation of the File class for handling file I/O operations.
 * @version 0.1
 * @date 2023-12-06
 *
 * @copyright Copyright (c) 2023
 *
 */

#include "file.h"

File::File(const char* filename, int flags) {
  file_fd_ = open(filename, flags);
  if (file_fd_ < 0) {
    throw std::system_error(errno, std::system_category(),
                            "Error al abrir el archivo.");
    close(file_fd_);
  }
  struct stat st {};
  fstat(file_fd_, &st);
  file_size_ = st.st_size;

  lockf(file_fd_, F_LOCK, 0);
}

// std::vector<uint8_t> File::read(std::size_t size) {
//     if (file_fd_ < 0) {
//         throw std::system_error(errno, std::generic_category(), "Error al
//         abrir el archivo");
//     }

//     std::vector<uint8_t> buffer(size);
//     ssize_t bytesRead = ::read(file_fd_, buffer.data(), size);

//     if (bytesRead < 0) {
//         throw std::system_error(errno, std::generic_category(), "Error al
//         leer el archivo");
//     } else if (bytesRead == 0) {
//         // Se alcanzó el final del archivo
//         return buffer;
//     } else {
//         // Lectura exitosa
//         buffer.resize(bytesRead);
//         return buffer;
//     }
// }

std::error_code File::read_file(std::vector<uint8_t>& buffer) {
  ssize_t bytes_read = ::read(file_fd_, buffer.data(), buffer.size());
  if (bytes_read < 0) {
    return std::error_code(errno, std::system_category());
  }
  // buffer.resize(bytes_read);
  std::cout << "El descriptor de fichero de file: " << file_fd_ << std::endl
            << "El tamaño del buffer: " << buffer.size() << std::endl
            << "La info del buffer es: " << buffer.data() << std::endl;

  return std::error_code(0, std::system_category());
}
