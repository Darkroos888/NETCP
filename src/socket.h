/**
 * @file netcp.cc
 * @author Lucciano Sileo (alu0101501253)
 * @brief
 * @version 0.1
 * @date 02/12/23
 *
 * @copyright Copyright (c) 2023
 */

#pragma SOCKET_H

#include "k_const_msg.h"

class Socket {
 public:
  Socket(sockaddr_in);
  std::optional<sockaddr_in> make_ip_address(const std::optional<std::string>,
                                             uint16_t = 0);
  // int bind(Socket, const sockaddr*, );

 private:
  int fd_;
};