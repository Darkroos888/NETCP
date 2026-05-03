/**
 * @file file.cc
 * @author Lucciano Sile (alu0101501253@ull.edu.es)
 * @brief Implementation of the File class for handling file I/O operations.
 * @version 0.1
 * @date 2023-12-06
 *
 * @copyright Copyright (c) 2023
 */

#include "file.h"

/**
 * @brief Constructor for the File class.
 * @param filename The name of the file.
 * @param flags File flags for open() function.
 */
File::File(const std::string& filename, int flag) {
  file_fd_ = open(filename.c_str(), flag, 0666);
  if (file_fd_ < 0) {
    throw std::system_error(errno, std::system_category(),
                            "Error al abrir el archivo.");
    close(file_fd_);
  }
  struct stat st {};
  fstat(file_fd_, &st);
  file_size_ = st.st_size;

  // lockf(file_fd_, F_LOCK, 0);
}

/**
 * @brief Overloaded constructor for the File class.
 * @param filename The name of the file.
 * @param flags File flags for open() function.
 * @param size Size of the file.
 */
// File::File(const std::string& filename, int flags ,size_t size) {
//   file_fd_ = open(filename.c_str(), flags);
//   if (file_fd_ < 0) {
//     throw std::system_error(errno, std::system_category(),
//                             "Error al abrir/crear el archivo.");
//     close(file_fd_);
//   }
//   file_size_ = size;

//   // lockf(file_fd_, F_LOCK, 0);
// }

/**
 * @brief Reads data from the file into the provided buffer.
 * @param buffer The buffer to store the read data.
 * @return std::error_code An error code indicating success or failure.
 */
std::error_code File::read_file(std::vector<uint8_t>& buffer) {
  ssize_t bytes_read = read(file_fd_, buffer.data(), buffer.size());
  if (bytes_read < 0) {
    return std::error_code(errno, std::system_category());
  }
  buffer.resize(bytes_read);
  return std::error_code(0, std::system_category());
}

/**
 * @brief Writes data from the buffer to the file.
 * @param buffer The buffer containing data to be written.
 * @return std::error_code An error code indicating success or failure.
 */
std::error_code File::write_file(std::vector<uint8_t>& buffer) {
  ssize_t bytes_written = write(file_fd_, buffer.data(), buffer.size());

  if (bytes_written < 0) {
    // Error while writing
    return std::error_code(errno, std::system_category());
  }
  buffer.resize(bytes_written);
  // Éxito
  return std::error_code(0, std::system_category());
}