/**
 * @file netcp.cc
 * @author Lucciano Sileo (alu0101501253)
 * @brief
 * @version 0.1
 * @date 02/12/23
 *
 * @copyright Copyright (c) 2023
 */

#include "socket.h"

Socket::Socket(sockaddr_in address) {
  fd_ = socket(AF_INET, SOCK_DGRAM, 0);
  if (fd_ < 0) {
    throw std::system_error(errno, std::system_category(), k_ERROR_MAX);
  }
}

std::optional<sockaddr_in> make_ip_address(
    const std::optional<std::string> ip_address, uint16_t port) {}