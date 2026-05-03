/**
 * @file netcp.cc
 * @author Lucciano Sileo (alu0101501253)
 * @brief
 * @version 0.1
 * @date 02/12/23
 *
 * @copyright Copyright (c) 2023
 */

#include "file.h"

#include "k_const_msg.h"

/**
 * @brief Construct a new File:: File object
 *
 * @param pathname
 * @param flags
 */
File::File(std::string pathname, int flags) {
  file_fd_ = open(pathname.c_str(), flags);
  if (file_fd_ < 0) {
    throw std::system_error(errno, std::system_category(), k_ERROR_FILE);
  }
  struct stat buf {};
  fstat(file_fd_, &buf);
  size_ = buf.st_size;
  //  mem_ = static_cast<uint8_t*>( mmap(nullptr, size_ * sizeof(uint8_t),
  //  PROT_READ,MAP_SHARED, file_fd_, 0));

  lockf(file_fd_, F_LOCK, 0);
}

/**
 * @brief A method to read in
 * 
 * @param buffer 
 * @return std::error_code 
 */
std::error_code File::read_file(std::vector<uint8_t>& buffer, size_t size) {
  if (size > k_MAX_BYTE) {
    throw std::system_error(errno, std::system_category(), k_ERROR_MAX);
    return std::error_code(errno, std::system_category());
  }


  return std::error_code(0, std::system_category());
}