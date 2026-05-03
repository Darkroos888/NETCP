/**
 * @file netcp.cc
 * @author Lucciano Sileo (alu0101501253)
 * @brief
 * @version 0.1
 * @date 02/12/23
 *
 * @copyright Copyright (c) 2023
 */

#pragma FILE_H

#include "k_const_msg.h"

class File {
 public:
  File(std::string, int = O_RDONLY);
  std::error_code read_file(std::vector<uint8_t>&, size_t);

 private:
  int file_fd_;
  size_t size_;
  // uint8_t* mem_;
};