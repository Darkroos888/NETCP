/**
 * @file file.h
 * @author Lucciano Sile (alu0101501253@ull.edu.es)
 * @brief  Declaration of the File class for handling file I/O operations.
 * @version 0.1
 * @date 2023-12-06
 *
 * @copyright Copyright (c) 2023
 */

#include "tools.h"

class File {
 public:
  File() = default;

  /**
   * @brief Constructor for the File class.
   * @param filename The name of the file.
   * @param flags File flags for open() function.
   */
  File(const std::string&, int = O_RDONLY);

  /**
   * @brief Overloaded constructor for the File class.
   * @param filename The name of the file.
   * @param flags File flags for open() function.
   * @param size Size of the file.
   */
  // File(const std::string&, int = O_RDONLY , size_t );

  /**
   * @brief Gets the size of the file.
   * @return size_t The size of the file.
   */
  size_t getSize() const { return file_size_; }

  /**
   * @brief Gets the file descriptor of the file.
   * @return int The file descriptor of the file.
   */
  int getFD() const { return file_fd_; }
  void setFd(int fd) { file_fd_ = fd; }
  void setFile(const std::string&, int);

  /**
   * @brief Reads data from the file into the provided buffer.
   * @param buffer The buffer to store the read data.
   * @return std::error_code An error code indicating success or failure.
   */
  std::error_code read_file(std::vector<uint8_t>&);

  /**
   * @brief Writes data from the buffer to the file.
   * @param buffer The buffer containing data to be written.
   * @return std::error_code An error code indicating success or failure.
   */
  std::error_code write_file(std::vector<uint8_t>&);

 private:
  int file_fd_;  // File descriptor
  size_t file_size_;
};
